#include <opencv2/opencv.hpp> // Main OpenCV header
#include "ImageProcessor.h"
#include <iostream>

using namespace cv;
using namespace std;

Mat ImageProcessor::processFrame(const Mat& frame) {
	// Verify that the frame received from VideoProcessor
	// contains valid image data before processing
	if (!validInput(frame)) {
		throw "Invalid frame"; // Exception handling for invalid frame input
	}

	// Apply Gaussian Blur to reduce image noise
	Mat blurredFrame = blurImage(frame);

	// Return final processed image to caller
	return blurredFrame;
}

Mat ImageProcessor::blurImage(const Mat& frame) {
	Mat frameBlur;

	// Apply Gaussian Blur using a 3x3 kernel
	// Smooths image and reduces noise while preserving overall object structure
	GaussianBlur(frame, frameBlur, Size(3, 3), 3, 0);

	return frameBlur;
}

Mat ImageProcessor::drawText(const Mat& frame, const string& message) {
	// Create a deep copy of the original frame and its image data
	// so that text can be drawn w/out modifying the source image
	Mat output = frame.clone();

	putText(output, message, Point(20, 40), FONT_HERSHEY_SIMPLEX, 1, Scalar(255, 255, 255), 2);

	return output;
}

bool ImageProcessor::validInput(const Mat& frame) {
	bool validFrame = false;

	// Detect truly empty Mat object
	if (!frame.empty())
		validFrame = true;

	return validFrame;
}

