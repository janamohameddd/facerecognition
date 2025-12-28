#ifndef FACERECOGNITIONSYSTEM_H
#define FACERECOGNITIONSYSTEM_H

#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <unordered_map>
#include <map>
#include <memory>
#include <algorithm>
#include <filesystem>
#include <chrono>
#include <thread>
#include <iomanip>
#include <sstream>
#include <stdexcept>
#include <optional>

#include <opencv2/opencv.hpp>
#include <opencv2/face.hpp>
#include <nlohmann/json.hpp>
#include <cereal/archives/binary.hpp>
#include <cereal/types/vector.hpp>
#include <cereal/types/string.hpp>

using json = nlohmann::json;
namespace fs = std::filesystem;
using namespace std::chrono;

template<typename T>
using List = std::vector<T>;

template<typename... Args>
using Tuple = std::tuple<Args...>;

template<typename K, typename V>
using Dict = std::unordered_map<K, V>;

template<typename T>
using Optional = std::optional<T>;

class FaceRecognitionSystem {
public:
    struct RecognitionResult {
        std::string name;
        double confidence;
        cv::Rect location;
    };

    FaceRecognitionSystem(const std::string& encodings_file = "face_data.pkl",
                          const std::string& config_file = "config.json");

    void load_config();
    void save_config();
    void load_face_data();
    void save_face_data();
    void train_recognizer();
    Tuple<List<cv::Rect>, cv::Mat> detect_faces(const cv::Mat& image);bool add_face_from_image(const std::string& image_path, const std::string& person_name, cv::Mat* output_face = nullptr);
    bool add_face_from_webcam(const std::string& person_name);
    List<RecognitionResult> recognize_faces_in_image(const std::string& image_path,
                                                     bool show_image = true);
    void real_time_recognition();
    void list_known_faces() const;
    bool remove_face(const std::string& name);

    size_t get_known_faces_count() const { return known_names_.size(); }
    bool is_trained() const { return is_trained_; }
    const List<std::string>& get_known_names() const { return known_names_; }

private:
    std::string encodings_file_;
    std::string config_file_;
    List<List<cv::Mat>> known_faces_;
    List<std::string> known_names_;
    cv::CascadeClassifier face_cascade_;
    cv::Ptr<cv::face::LBPHFaceRecognizer> face_recognizer_;
    bool is_trained_;
    json config_;
};

#endif // FACERECOGNITIONSYSTEM_H
