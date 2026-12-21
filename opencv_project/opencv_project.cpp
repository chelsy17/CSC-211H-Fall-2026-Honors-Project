#include <opencv2/opencv.hpp> // Main OpenCV header
#include "VideoProcessor.h"
#include "ImageProcessor.h"
#include "HandDetector.h"
#include "Gesture.h"
#include "GestureRecognizer.h"
#include <fstream>
#include <vector>
#include <string>
#include <iostream>
 
using namespace cv;
using namespace std;

int main() {
	try {
		VideoProcessor camera;
		ImageProcessor image;
		HandDetector detector;

		// Write gesture definitions if the file does not exist
		ifstream checkFile("Gestures.txt");
		
		// file output
		if (!checkFile.is_open()) {

			ofstream file("Gestures.txt");

			if (!file.is_open()) {

				cerr << "Error: Could not create Gestures.txt" << endl;
				return -1;
			}

			file << "1=Goodbye\n";
			file << "2=Please\n";
			file << "3=Help\n";
			file << "4=Thank you\n";
			file << "5=Hello\n";
		}

		checkFile.close();

		// Store Gesture objects independently 
		vector<Gesture> gestureDefinitions;

		// Reserve space
		gestureDefinitions.reserve(5);

		// file input
		ifstream file("Gestures.txt");

		string line;

		while (getline(file, line)) {

			size_t pos = line.find('=');

			if (pos != string::npos) {

				int fingers = stoi(line.substr(0, pos));
				string name = line.substr(pos + 1);

				gestureDefinitions.emplace_back(name, fingers);
			}
		}

		file.close();

		// Recognizer stores pointers to Gesture objects created from the file
		GestureRecognizer recognizer;
		
		for (const Gesture& gesture : gestureDefinitions) {

			recognizer.addGesture(gesture);
		}

		// Display instructions befor starting gesture recognition
		Mat instructions = imread("instructions.png");

		if (instructions.empty()) {

			cerr << "Error: Could not load instructions.png" << endl;
		}

		else {

			imshow("Gesture Recognition Instructions", instructions);

			waitKey(0);

			destroyWindow("Gesture Recognition Instructions");
		}

		camera.startCamera();

		while (true) {

			Mat frame = camera.captureFrame();
			Mat imgMask = image.processFrame(frame);
			Rect roi(200, 100, 300, 300);

			// Extract original hand region for drawing
			Mat handROI = frame(roi).clone();

			// Detect hand from binary mask
			if (detector.detectHand(imgMask)) {

				// Retrieve largest hand contour
				const vector<Point>& contour = detector.getLargestContour();

				// Estimate extended finger count
				int fingerCount = detector.countFingers(contour);

				// Match finger count to predefined gesture
				string gesture = recognizer.recognizeGesture(fingerCount);

				// Draw contour, hull, and defects
				detector.drawHandFeatures(handROI, contour);

				// Display finger count
				putText(handROI, "Fingers: " + to_string(fingerCount), Point(10, 30),
					FONT_HERSHEY_SIMPLEX, 0.6, Scalar(0, 0, 255), 2);

				// Display recognized gesture
				putText(handROI, "Gesture: " + gesture, Point(10, 60),
					FONT_HERSHEY_SIMPLEX, 0.6, Scalar(0, 0, 255), 2);
			}

			rectangle(frame, roi, Scalar(0, 255, 0), 2);
			
			imshow("Live feed", frame);
			imshow("Hand Mask", imgMask);
			imshow("Hand Detection", handROI);

			// Press ESC to exit
			if (waitKey(30) >= 0) {

				break;
			}
		}

		camera.stopCamera();
	}

	catch (const cv::Exception& error) {
		cout << "OpenCV Error: "
			<< error.what()
			<< endl;
	}

	catch (const char* msg) {
		cout << msg << endl;
	}

	return 0;
}
