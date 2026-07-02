// debug_video.cpp
#include <opencv2/opencv.hpp>
#include <opencv2/barcode.hpp>
#include <iostream>

int main() {
    cv::VideoCapture cap(0); // default webcam
    if (!cap.isOpened()) {
        std::cerr << "Failed to open camera\n";
        return 1;
    }

    cv::barcode::BarcodeDetector detector;

    cv::Mat frame, gray, enhanced;
    cv::Ptr<cv::CLAHE> clahe = cv::createCLAHE(2.0, cv::Size(8, 8)); // 8x8 tile grid split, local region contrast enhancement, 2.0 is a good middle value

    while (true) {
        cap >> frame; // grab and decode next frame from capture and write it into frame, overloaded >> internally calls read()
        if (frame.empty()) // if capture failed
            break;

        // Grayscale
        cv::cvtColor(frame, gray, cv::COLOR_BGR2GRAY);

        // Contrast enhancement
        clahe->apply(gray, enhanced);

        // Detect barcodes
        std::vector<std::string> decoded;
        std::vector<cv::barcode::BarcodeType> types;
        std::vector<cv::Point> points;

        bool ok = detector.detectAndDecode(
            enhanced,
            decoded,
            types,
            points
        );

        // Draw detection boxes
        if (ok && points.size() >= 4) { // only run if barcode detected ok and there are enough points to draw a quadrilateral
            for (size_t i = 0; i + 3 < points.size(); i += 4) {
                for (int j = 0; j < 4; ++j) {
                    cv::line(
                        frame,
                        points[i + j],
                        points[i + (j + 1) % 4], // j+1 = next corner, % 4 wraps back to 0 when j==3 for connecting rectangle
                        cv::Scalar(0, 255, 0),
                        2
                    );
                }
            }
        }

        // Draw decoded text
        for (const auto& text : decoded) {
            if (!text.empty()) {
                cv::putText(
                    frame,
                    text,
                    cv::Point(20, 40),
                    cv::FONT_HERSHEY_SIMPLEX,
                    1.0,
                    cv::Scalar(0, 255, 0),
                    2
                );
                std::cout << "Decoded: " << text << "\n";
            }
        }

        // Show windows
        cv::imshow("Raw", gray);
        cv::imshow("Enhanced", enhanced);
        cv::imshow("Debug", frame);

        // ESC to quit
        if (cv::waitKey(1) == 27)
            break;
    }

    cap.release();
    cv::destroyAllWindows();
    return 0;
}