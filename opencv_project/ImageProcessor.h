#pragma once
#include <opencv2/opencv.hpp>

// Processes and prepares video frames before hand detection
class ImageProcessor {
public:

	// Validates input frame, applies blurImage and returns the processed image
	cv::Mat processFrame(const cv::Mat& frame);

	// Applies Gaussian Blur to reduce image noice and smooth small variations
	cv::Mat blurImage(const cv::Mat& frame);

	// Draws text information onto a copy of the frame and displays
	// status updates, and recognition results
	cv::Mat drawText(const cv::Mat& frame, const std::string& message);

	// Verifies that the frsme exists and contains valid image data
	bool validInput(const cv::Mat& frame);
};