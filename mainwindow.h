#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QTimer>
#include <memory>

// Forward declarations instead of includes
class QLabel;
class QPushButton;
class QVBoxLayout;
class QFileDialog;
class QInputDialog;
class QMessageBox;

namespace cv {
class Mat;
}

// Forward declare your backend class
class FaceRecognitionSystem;

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private slots:
    void onOpenImageAndRecognize();
    void onRealtimeRecognition();
    void onAddFaceFromImage();
    void onAddFaceFromWebcam();
    void onListKnownFaces();
    void onRemoveFace();
    void updateWebcamFrame();

private:
    // UI Components
    QLabel *imageLabel;
    QLabel *statusLabel;
    QPushButton *btnOpenImage;
    QPushButton *btnRealtimeRecognition;
    QPushButton *btnAddFaceImage;
    QPushButton *btnAddFaceWebcam;
    QPushButton *btnListFaces;
    QPushButton *btnRemoveFace;

    // Backend
    std::unique_ptr<FaceRecognitionSystem> faceSystem;

    // Webcam handling
    cv::VideoCapture webcam;
    QTimer *webcamTimer;
    bool isRealtimeMode;

    // Helper methods
    void setupUI();
    void updateStatus();
    QImage cvMatToQImage(const cv::Mat &mat);
    void stopWebcam();
    void displayImage(const cv::Mat& image);
};

#endif // MAINWINDOW_H
