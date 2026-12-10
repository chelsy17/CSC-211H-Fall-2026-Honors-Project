#include "GestureRecognizer.h"
#include <iostream>

using namespace cv;
using namespace std;

// Initialize gesture to 'unknown'
GestureRecognizer::GestureRecognizer() {

    currentGesture = Gesture::Unknown;
}

Gesture GestureRecognizer::classifyGesture(const Hand& hand) {

    if (!hand.isValid()) {
        currentGesture = Gesture::Unknown;

        return currentGesture;
    }

    // TODO:
    // Gesture recognition logic.
   
    // Temporary placeholder.
   
    // Future implementation will analyze
    // the 21 MediaPipe landmarks and classify
    // the detected hand pose.
    currentGesture = Gesture::OpenHand;


    return currentGesture;
}

Gesture GestureRecognizer::getCurrentGesture() const {

    return currentGesture;
}

string GestureRecognizer::getGestureName() const{
    switch (currentGesture) {
    case Gesture::OpenHand:
        return "OPEN_HAND";

    case Gesture::ClosedFist:
        return "CLOSED_FIST";

    case Gesture::ThumbsUp:
        return "THUMBS_UP";

    case Gesture::A:
        return "A";

    case Gesture::B:
        return "B";

    case Gesture::C:
        return "C";

    default:
        return "UNKNOWN";
    }
}