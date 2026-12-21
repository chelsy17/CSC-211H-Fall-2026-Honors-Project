#pragma once

#include "Processor.h"
#include <opencv2/opencv.hpp>

// Manages webcam operations and video fram capture.
class VideoProcessor : public Processor {

private:

	// OpenCV object used to access the webcam
	cv::VideoCapture camera;

public:

	// Initializes and opens the default camera device
	bool startCamera();

	// Captures and returns a single frame from the active video stream
	cv::Mat captureFrame();

	// Releases the camera resource and stops video capture
	void stopCamera();
};