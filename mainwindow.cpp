#include "mainwindow.h"
#include "FaceRecognitionSystem.h"
#include <QPixmap>
#include <QImage>
#include <QMessageBox>
#include <QDebug>


MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent), isRealtimeMode(false)
{
    faceSystem = std::make_unique<FaceRecognitionSystem>();
    webcamTimer = new QTimer(this);

    setupUI();

    connect(btnOpenImage, &QPushButton::clicked, this, &MainWindow::onOpenImageAndRecognize);
    connect(btnRealtimeRecognition, &QPushButton::clicked, this, &MainWindow::onRealtimeRecognition);
    connect(btnAddFaceImage, &QPushButton::clicked, this, &MainWindow::onAddFaceFromImage);
    connect(btnAddFaceWebcam, &QPushButton::clicked, this, &MainWindow::onAddFaceFromWebcam);
    connect(btnListFaces, &QPushButton::clicked, this, &MainWindow::onListKnownFaces);
    connect(btnRemoveFace, &QPushButton::clicked, this, &MainWindow::onRemoveFace);
    connect(webcamTimer, &QTimer::timeout, this, &MainWindow::updateWebcamFrame);

    updateStatus();
}

MainWindow::~MainWindow() {
    stopWebcam();
}

// ==================== Helper Methods ====================
void MainWindow::setupUI() {
    QWidget *central = new QWidget(this);
    QVBoxLayout *mainLayout = new QVBoxLayout();

    imageLabel = new QLabel();
    imageLabel->setFixedSize(640, 480);
    imageLabel->setStyleSheet("border: 1px solid black");
    imageLabel->setAlignment(Qt::AlignCenter);

    statusLabel = new QLabel();
    statusLabel->setAlignment(Qt::AlignCenter);

    btnOpenImage = new QPushButton("Open Image and Recognize");
    btnRealtimeRecognition = new QPushButton("Real-time Recognition");
    btnAddFaceImage = new QPushButton("Add Face from Image");
    btnAddFaceWebcam = new QPushButton("Add Face from Webcam");
    btnListFaces = new QPushButton("List Known Faces");
    btnRemoveFace = new QPushButton("Remove Face");

    mainLayout->addWidget(imageLabel);
    mainLayout->addWidget(statusLabel);
    mainLayout->addWidget(btnOpenImage);
    mainLayout->addWidget(btnRealtimeRecognition);
    mainLayout->addWidget(btnAddFaceImage);
    mainLayout->addWidget(btnAddFaceWebcam);
    mainLayout->addWidget(btnListFaces);
    mainLayout->addWidget(btnRemoveFace);

    central->setLayout(mainLayout);
    setCentralWidget(central);
}

void MainWindow::updateStatus() {
    statusLabel->setText(QString("Known faces: %1 | Trained: %2")
                             .arg(faceSystem->get_known_faces_count())
                             .arg(faceSystem->is_trained() ? "Yes" : "No"));
}

QImage MainWindow::cvMatToQImage(const cv::Mat &mat) {
    if(mat.empty()) {
        return QImage();
    }

    switch(mat.type()) {
    case CV_8UC1:  // 8-bit, 1 channel (grayscale)
        return QImage(mat.data, mat.cols, mat.rows, mat.step,
                      QImage::Format_Grayscale8).copy();

    case CV_8UC3:  // 8-bit, 3 channels (BGR)
    {
        cv::Mat rgb;
        cv::cvtColor(mat, rgb, cv::COLOR_BGR2RGB);
        return QImage(rgb.data, rgb.cols, rgb.rows,
                      rgb.step, QImage::Format_RGB888).copy();
    }

    case CV_8UC4:  // 8-bit, 4 channels (BGRA)
        return QImage(mat.data, mat.cols, mat.rows,
                      mat.step, QImage::Format_ARGB32).copy();

    default:
        qWarning() << "Unsupported CV image format:" << mat.type();
        return QImage();
    }
}

void MainWindow::stopWebcam() {
    if (webcam.isOpened()) {
        webcam.release();
    }
    webcamTimer->stop();
    isRealtimeMode = false;
}

// ==================== Slots ====================
void MainWindow::onOpenImageAndRecognize() {
    QString path = QFileDialog::getOpenFileName(this, "Select Image",
                                                "",
                                                "Images (*.png *.jpg *.jpeg *.bmp)");
    if (path.isEmpty()) return;

    // Load and display the image
    cv::Mat image = cv::imread(path.toStdString());
    if (image.empty()) {
        QMessageBox::warning(this, "Error", "Cannot load image!");
        return;
    }

    // Convert and display
    QImage qimg = cvMatToQImage(image);
    if (!qimg.isNull()) {
        QPixmap pixmap = QPixmap::fromImage(qimg);

        // Scale to fit label while maintaining aspect ratio
        pixmap = pixmap.scaled(imageLabel->size(),
                               Qt::KeepAspectRatio,
                               Qt::SmoothTransformation);

        imageLabel->setPixmap(pixmap);
        imageLabel->setAlignment(Qt::AlignCenter);
    }

    // Run recognition
    auto results = faceSystem->recognize_faces_in_image(path.toStdString(), false);

    // Draw rectangles on faces
    if (!image.empty() && !results.empty()) {
        for (const auto& result : results) {
            cv::rectangle(image, result.location, cv::Scalar(0, 255, 0), 2);
            cv::putText(image, result.name,
                        cv::Point(result.location.x, result.location.y - 10),
                        cv::FONT_HERSHEY_SIMPLEX, 0.5, cv::Scalar(0, 255, 0), 2);
        }

        // Update display with faces highlighted
        QImage qimg_with_faces = cvMatToQImage(image);
        if (!qimg_with_faces.isNull()) {
            QPixmap pixmap = QPixmap::fromImage(qimg_with_faces);
            pixmap = pixmap.scaled(imageLabel->size(),
                                   Qt::KeepAspectRatio,
                                   Qt::SmoothTransformation);
            imageLabel->setPixmap(pixmap);
        }
    }

    updateStatus();

    // Show recognition results
    if (!results.empty()) {
        QString message = "Recognized faces:\n";
        for (const auto& result : results) {
            message += QString("%1 (%.1f%% confidence)\n")
            .arg(QString::fromStdString(result.name))
                .arg(result.confidence * 100);
        }
        QMessageBox::information(this, "Recognition Results", message);
    } else {
        QMessageBox::information(this, "Recognition Results", "No faces detected");
    }
}

void MainWindow::displayImage(const cv::Mat& image) {
    if (image.empty()) {
        imageLabel->clear();
        imageLabel->setText("No image to display");
        return;
    }

    QImage qimg = cvMatToQImage(image);
    if (qimg.isNull()) {
        imageLabel->clear();
        imageLabel->setText("Failed to convert image");
        return;
    }

    QPixmap pixmap = QPixmap::fromImage(qimg);

    // Scale to fit while keeping aspect ratio
    pixmap = pixmap.scaled(imageLabel->size() - QSize(10, 10),
                           Qt::KeepAspectRatio,
                           Qt::SmoothTransformation);

    imageLabel->setPixmap(pixmap);
    imageLabel->setAlignment(Qt::AlignCenter);
}
void MainWindow::onRealtimeRecognition() {
    if (isRealtimeMode) {
        stopWebcam();
        return;
    }

    if(!webcam.open(0)){
        QMessageBox::warning(this, "Error", "Cannot open webcam");
        return;
    }

    isRealtimeMode = true;
    webcamTimer->start(30); // ~30 FPS
}

void MainWindow::updateWebcamFrame() {
    cv::Mat frame;
    if (!webcam.read(frame)) return;

    auto [faces, gray] = faceSystem->detect_faces(frame);
    for (const auto &face : faces) {
        cv::rectangle(frame, face, cv::Scalar(0, 255, 0), 2);
    }

    imageLabel->setPixmap(QPixmap::fromImage(cvMatToQImage(frame)));
}

void MainWindow::onAddFaceFromImage() {
    QString path = QFileDialog::getOpenFileName(this, "Select Image");
    if (path.isEmpty()) return;

    bool ok;
    QString name = QInputDialog::getText(this, "Person Name", "Enter name:", QLineEdit::Normal, "", &ok);
    if (!ok || name.isEmpty()) return;

    faceSystem->add_face_from_image(path.toStdString(), name.toStdString());
    updateStatus();
}

void MainWindow::onAddFaceFromWebcam() {
    bool ok;
    QString name = QInputDialog::getText(this, "Person Name", "Enter name:", QLineEdit::Normal, "", &ok);
    if (!ok || name.isEmpty()) return;

    faceSystem->add_face_from_webcam(name.toStdString());
    updateStatus();
}

void MainWindow::onListKnownFaces() {
    QString list;
    for (const auto &name : faceSystem->get_known_names()) {
        list += QString::fromStdString(name) + "\n";
    }
    if(list.isEmpty()) list = "No known faces.";
    QMessageBox::information(this, "Known Faces", list);
}

void MainWindow::onRemoveFace() {
    bool ok;
    QString name = QInputDialog::getText(this, "Remove Face", "Enter name to remove:", QLineEdit::Normal, "", &ok);
    if (!ok || name.isEmpty()) return;

    faceSystem->remove_face(name.toStdString());
    updateStatus();
}
