#pragma once

#include <vector>

#include "Landmark.h"
#include "Handedness.h"

//Represents a complete hand detected in a frame

// Each hand contains: 
// - Handedness classification 
// - Collection of 21 hand landmarks

struct Hand {
    Handedness handedness;

    std::vector<Landmark> landmarks;

    bool isValid() const {

        return landmarks.size() == 21;
    }
};

// Outputs 21 landmarks per hand