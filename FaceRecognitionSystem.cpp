#include "FaceRecognitionSystem.h"

// ============================================================================
// Constructor
// ============================================================================
FaceRecognitionSystem::FaceRecognitionSystem(const std::string& encodings_file,
                                             const std::string& config_file)
    : encodings_file_(encodings_file),
    config_file_(config_file),
    is_trained_(false)
{
    // Load Haar cascade classifier
    std::string cascade_path = "../data/haarcascade_frontalface_default.xml";

    if (!std::filesystem::exists(cascade_path)) {
        std::cerr << "WARNING: Cascade file not found: " << cascade_path << std::endl;
        std::cerr << "Trying alternative path..." << std::endl;

        // Try different paths
        std::vector<std::string> paths = {
            "data/haarcascade_frontalface_default.xml",
            "../data/haarcascade_frontalface_default.xml",
            "haarcascade_frontalface_default.xml",
            "C:/opencv_build/install/etc/haarcascades/haarcascade_frontalface_default.xml"
        };

        bool found = false;
        for (const auto& path : paths) {
            if (std::filesystem::exists(path)) {
                cascade_path = path;
                found = true;
                break;
            }
        }

        if (!found) {
            throw std::runtime_error("Cascade file not found in any location");
        }
    }

    if (!face_cascade_.load(cascade_path)) {
        throw std::runtime_error("Failed to load cascade file");
    }

    // Create LBPH face recognizer
    face_recognizer_ = cv::face::LBPHFaceRecognizer::create();

    // Load existing data and configuration
    load_config();
    load_face_data();
}

// ============================================================================
// Configuration
// ============================================================================
void FaceRecognitionSystem::load_config() {
    json default_config = {
        {"scale_factor", 1.1},
        {"min_neighbors", 5},
        {"min_size", {30, 30}},
        {"confidence_threshold", 100}
    };

    if (fs::exists(config_file_)) {
        try {
            std::ifstream f(config_file_);
            f >> config_;
        } catch (...) {
            config_ = default_config;
        }
    } else {
        config_ = default_config;
        save_config();
    }
}

void FaceRecognitionSystem::save_config() {
    try {
        std::ofstream f(config_file_);
        f << config_.dump(4);
    } catch (...) {}
}

// ============================================================================
// Face Data
// ============================================================================
void FaceRecognitionSystem::load_face_data() {
    if (fs::exists(encodings_file_)) {
        try {
            std::ifstream f(encodings_file_, std::ios::binary);
            cereal::BinaryInputArchive archive(f);

            size_t num_people;
            archive(num_people);

            known_faces_.clear();
            known_names_.clear();

            for (size_t i = 0; i < num_people; i++) {
                std::string name;
                archive(name);
                known_names_.push_back(name);

                size_t num_faces;
                archive(num_faces);

                List<cv::Mat> faces;
                for (size_t j = 0; j < num_faces; j++) {
                    int rows, cols, type;
                    archive(rows, cols, type);

                    cv::Mat face(rows, cols, type);
                    size_t data_size = face.total() * face.elemSize();
                    archive(cereal::binary_data(face.data, data_size));

                    faces.push_back(face);
                }
                known_faces_.push_back(faces);
            }

            train_recognizer();
        } catch (...) {
            known_faces_.clear();
            known_names_.clear();
            is_trained_ = false;
        }
    }
}

void FaceRecognitionSystem::save_face_data() {
    try {
        std::ofstream f(encodings_file_, std::ios::binary);
        cereal::BinaryOutputArchive archive(f);

        size_t num_people = known_names_.size();
        archive(num_people);

        for (size_t i = 0; i < num_people; i++) {
            archive(known_names_[i]);

            size_t num_faces = known_faces_[i].size();
            archive(num_faces);

            for (const auto& face : known_faces_[i]) {
                archive(face.rows, face.cols, face.type());
                size_t data_size = face.total() * face.elemSize();
                archive(cereal::binary_data(face.data, data_size));
            }
        }

        train_recognizer();
    } catch (...) {}
}

// ============================================================================
// Training
// ============================================================================
void FaceRecognitionSystem::train_recognizer() {
    if (known_faces_.empty()) {
        is_trained_ = false;
        return;
    }

    List<cv::Mat> faces;
    List<int> labels;

    for (size_t i = 0; i < known_faces_.size(); i++) {
        for (const auto& face : known_faces_[i]) {
            faces.push_back(face);
            labels.push_back(static_cast<int>(i));
        }
    }

    if (!faces.empty()) {
        face_recognizer_->train(faces, labels);
        is_trained_ = true;
    }
}

// ============================================================================
// Face Detection
// ============================================================================
Tuple<List<cv::Rect>, cv::Mat> FaceRecognitionSystem::detect_faces(const cv::Mat& image) {
    cv::Mat gray;
    if (image.channels() == 3) cv::cvtColor(image, gray, cv::COLOR_BGR2GRAY);
    else gray = image.clone();

    List<cv::Rect> faces;
    double scale_factor = config_["scale_factor"];
    int min_neighbors = config_["min_neighbors"];
    List<int> min_size_list = config_["min_size"];
    cv::Size min_size(min_size_list[0], min_size_list[1]);

    face_cascade_.detectMultiScale(gray, faces, scale_factor, min_neighbors, 0 | cv::CASCADE_SCALE_IMAGE, min_size);

    return std::make_tuple(faces, gray);
}

// ============================================================================
// Add Faces
// ============================================================================
 bool FaceRecognitionSystem::add_face_from_image(const std::string& image_path, const std::string& person_name, cv::Mat* output_face) {
     cv::Mat image = cv::imread(image_path);
    if (image.empty()) return false;

    auto [faces, gray] = detect_faces(image);
    if (faces.empty()) return false;

    auto face = *std::max_element(faces.begin(), faces.end(), [](const cv::Rect& a, const cv::Rect& b) {
        return a.width * a.height < b.width * b.height;
    });

    cv::Mat face_img = gray(face);
    cv::resize(face_img, face_img, cv::Size(100, 100));

    // If output parameter provided, return the face image
    if (output_face) {
        *output_face = face_img.clone();
    }

    auto it = std::find(known_names_.begin(), known_names_.end(), person_name);
    if (it != known_names_.end()) {
        size_t index = std::distance(known_names_.begin(), it);
        known_faces_[index].push_back(face_img);
    } else {
        known_faces_.push_back({face_img});
        known_names_.push_back(person_name);
    }

    save_face_data();
    return true;
}

// Webcam version
bool FaceRecognitionSystem::add_face_from_webcam(const std::string& person_name) {
    cv::VideoCapture video_capture(0);
    if (!video_capture.isOpened()) return false;

    while (true) {
        cv::Mat frame;
        video_capture.read(frame);
        auto [faces, gray] = detect_faces(frame);
        if (!faces.empty()) {
            cv::Mat face_img = gray(faces[0]);
            cv::resize(face_img, face_img, cv::Size(100, 100));

            auto it = std::find(known_names_.begin(), known_names_.end(), person_name);
            if (it != known_names_.end()) {
                size_t index = std::distance(known_names_.begin(), it);
                known_faces_[index].push_back(face_img);
            } else {
                known_faces_.push_back({face_img});
                known_names_.push_back(person_name);
            }

            save_face_data();
            break;
        }
        if (cv::waitKey(1) == 27) break; // ESC to cancel
    }

    video_capture.release();
    return true;
}

// ============================================================================
// Recognition
// ============================================================================
List<FaceRecognitionSystem::RecognitionResult> FaceRecognitionSystem::recognize_faces_in_image(const std::string& image_path, bool show_image) {
    List<RecognitionResult> results;
    cv::Mat image = cv::imread(image_path);
    if (image.empty()) return results;

    auto [faces, gray] = detect_faces(image);

    for (const auto& face : faces) {
        cv::Mat face_img = gray(face);
        cv::resize(face_img, face_img, cv::Size(100, 100));

        std::string name = "Unknown";
        double confidence = 0.0;

        if (is_trained_) {
            int label = -1;
            double conf = 0.0;
            face_recognizer_->predict(face_img, label, conf);

            int confidence_threshold = config_["confidence_threshold"];
            if (conf < confidence_threshold && label >= 0 && label < static_cast<int>(known_names_.size())) {
                name = known_names_[label];
                confidence = (confidence_threshold - conf) / confidence_threshold;
            }
        }

        results.push_back({name, confidence, face});
    }

    return results;
}

// ============================================================================
// Real-time recognition
// ============================================================================
void FaceRecognitionSystem::real_time_recognition() {
    cv::VideoCapture video_capture(0);
    if (!video_capture.isOpened()) return;

    while (true) {
        cv::Mat frame;
        video_capture.read(frame);

        auto [faces, gray] = detect_faces(frame);

        for (const auto& face : faces) {
            cv::Mat face_img = gray(face);
            cv::resize(face_img, face_img, cv::Size(100, 100));

            std::string name = "Unknown";
            if (is_trained_) {
                int label = -1;
                double conf = 0.0;
                face_recognizer_->predict(face_img, label, conf);

                int confidence_threshold = config_["confidence_threshold"];
                if (conf < confidence_threshold && label >= 0 && label < static_cast<int>(known_names_.size())) {
                    name = known_names_[label];
                }
            }
        }

        if (cv::waitKey(1) == 'q') break;
    }

    video_capture.release();
}

// ============================================================================
// Database Management
// ============================================================================
void FaceRecognitionSystem::list_known_faces() const {
    for (const auto& name : known_names_) {
        std::cout << name << std::endl;
    }
}

bool FaceRecognitionSystem::remove_face(const std::string& name) {
    auto it = std::find(known_names_.begin(), known_names_.end(), name);
    if (it != known_names_.end()) {
        size_t index = std::distance(known_names_.begin(), it);
        known_names_.erase(it);
        known_faces_.erase(known_faces_.begin() + index);
        save_face_data();
        return true;
    }
    return false;
}
