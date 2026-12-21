#pragma once
#include <string>

// Stores information about a recognized hand gesture
class Gesture {

private:

    std::string gestureName;
    int fingerCount;

public:

    Gesture();

    // Creates a gesture with a name and finger count
    Gesture(std::string name, int fingers);

    // Returns the gesture name
    std::string getGestureName() const;

    // Returns the finger count
    int getFingerCount() const;
};