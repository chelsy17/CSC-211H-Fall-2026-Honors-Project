#pragma once

#include "Processor.h"
#include <opencv2/opencv.hpp>

// Processes and prepares video frames before hand detection
class ImageProcessor : public Processor{

public:

	// Validates input frame, applies blurImage and returns the processed image
	cv::Mat processFrame(const cv::Mat& frame);

	// Applies binary thresholding to separate foreground from background
	cv::Mat thresholdImage(const cv::Mat& frame);

	// Applies Gaussian Blur to reduce image noise
	cv::Mat blurImage(const cv::Mat& frame);

	// Convert color image to grayscale
	cv::Mat convertToGray(const cv::Mat& frame);

	// Verifies that the frsme exists and contains valid image data
	bool validInput(const cv::Mat& frame);
};