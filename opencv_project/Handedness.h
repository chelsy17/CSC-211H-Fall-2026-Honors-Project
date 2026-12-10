#pragma once

// Indicated whether a detected hand is left or right hand
// 
// Values correspond to MediaPipe's handedness classification output
enum class Handedness {
    Unknown,
    Left,
    Right
};