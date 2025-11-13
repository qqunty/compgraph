#include <opencv2/opencv.hpp>
#include <iostream>
#include <filesystem>

using namespace cv;
using namespace std;

namespace fs = filesystem;

int limit(int v) { 
    if (v < 0) { 
        return 0; 
    } 
    else if (v > 255) 
    { 
        return 255; 
    } 
    return v; 
}

void floydSteinbergChannel(Mat& image, int channel, int n) {
    int levels = 1 << n;
    int rows = image.rows;
    int cols = image.cols;

    for (int y = 0; y < rows; ++y) {
        for (int x = 0; x < cols; ++x) {
            int oldv = image.at<Vec3b>(y, x)[channel];
            int nearestLevel = (oldv * (levels - 1) + 127) / 255;
            int newv = (nearestLevel * 255 + (levels - 1) / 2) / (levels - 1);
            image.at<Vec3b>(y, x)[channel] = static_cast<uchar>(newv);
            int err = oldv - newv;

            if (x + 1 < cols)
                image.at<Vec3b>(y, x + 1)[channel] = limit(image.at<Vec3b>(y, x + 1)[channel] + (err * 7) / 16);
            if (y + 1 < rows) {
                if (x > 0)
                    image.at<Vec3b>(y + 1, x - 1)[channel] = limit(image.at<Vec3b>(y + 1, x - 1)[channel] + (err * 3) / 16);
                image.at<Vec3b>(y + 1, x)[channel] = limit(image.at<Vec3b>(y + 1, x)[channel] + (err * 5) / 16);
                if (x + 1 < cols)
                    image.at<Vec3b>(y + 1, x + 1)[channel] = limit(image.at<Vec3b>(y + 1, x + 1)[channel] + (err * 1) / 16);
            }
        }
    }
}

void floydSteinberg(Mat& image, int n) {
    for (int c = 0; c < 3; ++c) {
        floydSteinbergChannel(image, c, n);
    }
}

int main() {
    vector<int> bitDepths = {1, 2, 4, 6, 8};
    string baseDir = "results";
    fs::create_directories(baseDir);

    vector<string> tests = {
        "test_image1.png",
        "test_image2.png",
        "test_image3.png",
        "test_image4.png",
        "test_image5.png"
    };

    int i = 0;
    for (auto& test : tests) {
        Mat src = imread(test);

        string folderName = "test" + to_string(++i);
        string fullDir = baseDir + "/" + folderName;
        fs::create_directories(fullDir);

        string srcFilename = fullDir + "/" + fs::path(test).filename().string();
        imwrite(srcFilename, src);

        for (int n : bitDepths) {
            Mat copy = src.clone(); 
            floydSteinberg(copy, n);
            string filename = fullDir + "/" + fs::path(test).stem().string() + "_dither_" + to_string(n) + "b.png";
            imwrite(filename, copy);
        }
    }

    return 0;
}
