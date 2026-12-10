#include <opencv2/opencv.hpp> //Main OpenCV header
#include "HandDetector.h"
#include <iostream>

using namespace cv;
using namespace std;


HandDetector::HandDetector() {
}

bool HandDetector::initialize() {
    // Load MediaPipe landmark Model
    // confirm detector settings
    // Allocated required resoruces

    return true;
}

bool HandDetector::detect(const cv::Mat& frame) {
    // Clear results from tje previous frame
    detectedHands.clear();

    // Validate input frame
    if (frame.empty())
    {
        return false;
    }

    // =====================================
    // TODO:
    // Run MediaPipe inference
    //
    // Example:
    // auto mediapipeResult =
    //      handLandmarker.detect(frame);
    // =====================================

    // Temporary prototype hand.

    Hand hand;

    hand.handedness = Handedness::Right;

    for (size_t i = 0; i < 21; ++i) {
        hand.landmarks[i].x = 0.0f;
        hand.landmarks[i].y = 0.0f;
        hand.landmarks[i].z = 0.0f;
    }
    
    detectedHands.push_back(hand);

    return true;

    //for (const auto& detectedHand : mediapipeResult.hands)
    //{
    //    Hand hand;

    //    if (detectedHand.isLeft())
    //    {
    //        hand.handedness = Handedness::Left;
    //    }
    //    else
    //    {
    //        hand.handedness = Handedness::Right;
    //    }

    //    hand.landmarks.resize(21);

    //    for (size_t i = 0; i < 21; ++i)
    //    {
    //        hand.landmarks[i].x =
    //            detectedHand.landmarks[i].x;

    //        hand.landmarks[i].y =
    //            detectedHand.landmarks[i].y;

    //        hand.landmarks[i].z =
    //            detectedHand.landmarks[i].z;
    //    }

    //    detectedHands.push_back(hand);
    //}
}

const std::vector<Hand>& HandDetector::getHands() const {

    return detectedHands;
}

bool HandDetector::hasHands() const {

    return !detectedHands.empty();
}
