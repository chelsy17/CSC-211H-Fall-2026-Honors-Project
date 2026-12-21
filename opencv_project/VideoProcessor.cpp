#include <opencv2/opencv.hpp> // Main OpenCV header
#include "VideoProcessor.h"
#include <iostream>

using namespace cv;
using namespace std;

bool VideoProcessor::startCamera() {

    // 0 = default camera
    if (!camera.open(0)) {

        throw "ERROR! Unable to open camera";

    } // Returns fasle if default camera hasn't been initialized

    else

        return true; // Return true when default camera is open
}

Mat VideoProcessor::captureFrame() {

    // Initialize a new frame from camera and store input to 'frame'
    Mat frame;

    camera.read(frame); // Grabs, decode, and returns the next video frame

    // Check if succeeded 
    if (frame.empty()) {

        throw "ERROR! blank frame grabbed";
    }

    return frame;
}

void VideoProcessor::stopCamera() {

    camera.release();
}