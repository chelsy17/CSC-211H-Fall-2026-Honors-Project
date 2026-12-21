#pragma once

#include <string>
#include <vector>
#include "Gesture.h"

// Stores pointers to Gesture objects
class GestureRecognizer {
private:

    // Aggregates Gesture objects 
    std::vector<const Gesture*> gestures;

public:

    // Add an existing gesture to recognizer
    void addGesture(const Gesture& gesture);

    // Returns the gesture and its corresponding finger count
    std::string recognizeGesture(int fingerCount);
};
