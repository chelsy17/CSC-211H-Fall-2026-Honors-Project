#pragma once

#include <opencv2/opencv.hpp>

// Abstract base class for all detector types
class Detector {
public:
	// Pure virtual function that determines whether target obj 
	// is detected within the provided frame
	virtual bool detect(const cv::Mat& frame) = 0;

	// Virtual destructor ensures that derived detector objs are 
	// cleaned when accessed through a base-class pointer
	virtual ~Detector() = default;
};