#pragma once

#include <vector> // for std::vector 
#include <opencv2/opencv.hpp>

using namespace cv;
// Detetcts hand contours and extracts geometric features using open cv

class HandDetector {

private:

	std::vector<std::vector<cv::Point>> contours;
	// Store the convex hull points of the detected hand contour
	std::vector<cv::Point> hull;
	// Store indices of contour points thay belong to the hull
	std::vector<int> hullIndices;
	// Stores defect points that signal large gaps between fingers
	std::vector<cv::Vec4i> defects;
	int largestContourIndex;


public:

	// Detects whether a hand is present in the frame using the largest contour area
	bool detectHand(const cv::Mat& image);

	// Estimates the number of raised fingers using depth and angle filtering
	int countFingers(const std::vector<cv::Point>& contour);

	// Draw magenta contours, blue hulls, and green defect points
	void drawHandFeatures(cv::Mat& image, const std::vector<cv::Point>& contour);

	const std::vector<cv::Point>&getLargestContour() const;
};