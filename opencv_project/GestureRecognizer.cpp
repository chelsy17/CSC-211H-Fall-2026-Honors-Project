#include "GestureRecognizer.h"
#include <iostream>

using namespace std;


void GestureRecognizer::addGesture(const Gesture& gesture) {
    
    gestures.push_back(&gesture);
}


// Returns the gesture associated with a finger count
string GestureRecognizer::recognizeGesture(int fingerCount) {

    for (const Gesture* gesture : gestures) {

        if (gesture->getFingerCount() == fingerCount) {

            return gesture->getGestureName();
        }

    }

    return "UNKOWN";
}