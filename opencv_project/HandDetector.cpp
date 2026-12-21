#include <opencv2/opencv.hpp>
#include "HandDetector.h"
#include <iostream>
#include <cmath>
#include <algorithm>

using namespace cv;
using namespace std;

// Detects the largest hand contour and calculates its convex hull
bool HandDetector::detectHand(const Mat& image) {

    // Clear previous frame data
    contours.clear();
    hull.clear();
    hullIndices.clear();
    defects.clear();
    largestContourIndex = -1;

    // Verify that the image contains valid data
    if (image.empty()) {
        return false;
    }

    // Find external contours in the binary hand mask
    findContours(image, contours, RETR_EXTERNAL, CHAIN_APPROX_SIMPLE);

    double largestArea = 0;

    // Find the largest contour and filter noise
    for (int i = 0; i < contours.size(); i++) {

        double area = contourArea(contours[i]);

        if (area > largestArea && area > 200) {
            largestArea = area;
            largestContourIndex = i;
        }
    }

    // Return false if no valid contour was found
    if (largestContourIndex == -1) {
        return false;
    }

    // Calculate convex hull points for drawing
    convexHull(contours[largestContourIndex], hull);

    // Calculate hull indices for convexity defects
    convexHull(contours[largestContourIndex], hullIndices, false, false);

    cout << "Largest Area: " << largestArea << endl;

    return true;
}


// Estimates the number of extended fingers using convexity defects
int HandDetector::countFingers(const vector<Point>& contour) {

    // Verify that the contour and hull contain enough points
    if (contour.size() < 4 || hullIndices.size() < 3) {

        return 0;
    }

    // Clear previously detected defects
    defects.clear();

    // Calculate convexity defects
    convexityDefects(contour, hullIndices, defects);

    int count = 0;

    // Examine each convexity defect
    for (size_t i = 0; i < defects.size(); i++) {

        // Convert defect depth to pixels
        float depth = defects[i][3] / 256.0f;

        // Retrieve defect point indices
        int startIndex = defects[i][0];
        int endIndex = defects[i][1];
        int farIndex = defects[i][2];

        Point start = contour[startIndex];
        Point end = contour[endIndex];
        Point far = contour[farIndex];

        // Calculate distances between defect points
        double a = norm(end - start);
        double b = norm(far - start);
        double c = norm(end - far);

        if (b == 0 || c == 0) {

            continue;
        }

        // Calculate angle at the deepest point
        double cosine = (b * b + c * c - a * a) / (2 * b * c);

        // Keep cosine within the valid range
        cosine = max(-1.0, min(1.0, cosine));

        double angle = acos(cosine) * 180.0 / CV_PI;

        // Count defects that resemble finger gaps
        if (depth > 15 && angle < 90) {

            count++;
        }
    }

    // Estimate extended fingers from detected gaps
    int fingerCount = count + 1;

    cout << "Defects: " << count << endl;
    cout << "Finger Count: " << fingerCount << endl;

    return fingerCount;
}


// Draws the hand contour, convex hull, and detected finger gaps
void HandDetector::drawHandFeatures(Mat& image, const vector<Point>& contour) {

    // Draw hand contour and convex hull
    if (!hull.empty()) {

        vector<vector<Point>> contourToDraw;
        vector<vector<Point>> hullToDraw;

        contourToDraw.push_back(contour);
        hullToDraw.push_back(hull);

        // Draw hand contour in magenta
        drawContours(image, contourToDraw, 0, Scalar(255, 0, 255), 2);

        // Draw convex hull in blue
        drawContours(image, hullToDraw, 0, Scalar(255, 0, 0), 2);
    }

    // Mark valid convexity defect points
    for (size_t i = 0; i < defects.size(); i++) {

        float depth = defects[i][3] / 256.0f;

        int startIndex = defects[i][0];
        int endIndex = defects[i][1];
        int farIndex = defects[i][2];

        Point start = contour[startIndex];
        Point end = contour[endIndex];
        Point far = contour[farIndex];

        // Calculate distances between defect points
        double a = norm(end - start);
        double b = norm(far - start);
        double c = norm(end - far);

        if (b == 0 || c == 0) {

            continue;
        }

        // Calculate angle at the deepest point
        double cosine = (b * b + c * c - a * a) / (2 * b * c);
        cosine = max(-1.0, min(1.0, cosine));

        double angle = acos(cosine) * 180.0 / CV_PI;

        // Draw only defects that resemble finger gaps
        if (depth > 15 && angle < 90) {

            circle(image, far, 5, Scalar(0, 255, 0), -1);
        }
    }

    // Draw bounding rectangle around the hand
    Rect handBox = boundingRect(contour);

    rectangle(image, handBox, Scalar(0, 255, 255), 2);
}


// Returns the largest detected hand contour
const vector<Point>& HandDetector::getLargestContour() const {

    return contours[largestContourIndex];
}