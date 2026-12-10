#pragma once

#include <string>
#include "Hand.h"
#include "Gesture.h"
#include <opencv2/opencv.hpp>

class GestureRecognizer {
private:

    // Current recognized gesture
    Gesture currentGesture;

public:

    GestureRecognizer();

    // Classifies the detected landmark pattern into a predefined ASL pattern
    Gesture classifyGesture(const Hand& hand);

    // Returns the currently recognized gesture name
    std::string getGestureName() const;

    Gesture getCurrentGesture() const;
};