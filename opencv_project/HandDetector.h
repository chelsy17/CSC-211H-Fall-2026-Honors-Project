#pragma once

#include <vector> // for std::vector 
#include "Hand.h"
#include "Detector.h"
#include <opencv2/opencv.hpp>

// Detetcts hands within webcam frames and extracts landmark information

class HandDetector : public Detector {
public:
	// Creates a new hand detector
	HandDetector(); 

	~HandDetector() override = default;

	// Initialize hand tracking system
	bool initialize();

	// Determines whether a hand is present in current video frame
	// and updates the current collection of detected hands.
	bool detect(const cv::Mat& frame) override;
	
	// Returns all hands detected in the lastest frame
	const std::vector<Hand>& getHands() const;

	// Returns true if at least one hand was detected during the last update
	bool hasHands() const;

private:
	// Collection of hands detected in the more recently processed frame.
	std::vector<Hand> detectedHands;
};