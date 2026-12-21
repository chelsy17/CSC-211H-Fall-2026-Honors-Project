#include <opencv2/opencv.hpp> // Main OpenCV header
#include "ImageProcessor.h"
#include <iostream>

using namespace cv;
using namespace std;

Mat ImageProcessor::processFrame(const Mat& frame) {

	// Verify that the frame received from VideoProcessor
	if (!validInput(frame)) {

		throw "Invalid frame"; 
	}

	// Define a fixed region for hand detection
	Rect roi(200, 100, 300, 300);

	if (roi.x + roi.width > frame.cols ||
		roi.y + roi.height > frame.rows) {
		throw "ROI exceeds frame boundaries";
	}

	// Extract hand region
	Mat handROI = frame(roi);

	Mat grayFrame = convertToGray(handROI);
	Mat blurredFrame = blurImage(grayFrame);
	Mat maskedFrame = thresholdImage(blurredFrame);

	// Fills small gaps in the hand mask
	Mat kernel = getStructuringElement(MORPH_ELLIPSE, Size(7, 7));

	morphologyEx(maskedFrame, maskedFrame, MORPH_CLOSE, kernel);

	// Return processed hand mask
	return maskedFrame;
}

Mat ImageProcessor::blurImage(const Mat& frame) {

	Mat frameBlur;

	GaussianBlur(frame, frameBlur, Size(5, 5), 0);

	return frameBlur;
}

Mat ImageProcessor::convertToGray(const Mat& frame) {

	Mat gray;

	cvtColor(frame, gray, COLOR_BGR2GRAY);

	return gray;
}

Mat ImageProcessor::thresholdImage(const cv::Mat& frame) {

	Mat imgMask;

	// Apply inverse binary threshold to separate hand from background
	threshold(frame, imgMask, 130, 255, THRESH_BINARY_INV);


	// Remove small white noise from binary mask
	Mat kernel = getStructuringElement(
		MORPH_ELLIPSE, Size(5, 5)
	);

	morphologyEx(imgMask, imgMask, MORPH_OPEN, kernel);

	return imgMask;
}

bool ImageProcessor::validInput(const Mat& frame) {

	bool validFrame = false;

	// Detect truly empty Mat object
	if (!frame.empty())
		validFrame = true;

	return validFrame;
}

