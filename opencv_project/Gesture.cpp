#include "Gesture.h"
#include <iostream>

using namespace std;

Gesture::Gesture() : gestureName("UNKNOWN"), fingerCount(0) { 
}

// Initialize gesture with a name and finger count
Gesture::Gesture(string name, int fingers) : gestureName(name), fingerCount(fingers) {
}

// Return gesture name
string Gesture::getGestureName() const {

    return gestureName;
}

// Return associated finger count
int Gesture::getFingerCount() const {

    return fingerCount;
}
