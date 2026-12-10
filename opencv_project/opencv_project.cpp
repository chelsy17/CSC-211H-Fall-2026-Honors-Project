#include <opencv2/opencv.hpp> // Main OpenCV header
#include "VideoProcessor.h"
#include "ImageProcessor.h"
#include "HandDetector.h"
#include "GestureRecognizer.h"
#include "ASLTranslator.h"
#include <iostream>

using namespace cv;
using namespace std;

int main() {
	try {
		// Initialized 
		VideoProcessor cap;
		ImageProcessor img;
		HandDetector detector;
		GestureRecognizer recognizer;
		ASLTranslator translator;

		detector.initialize();

		if (!translator.loadMappings("Gestures.txt")) {

			throw "Unable to load gesture mappings.";
		}

		cap.startCamera();

		while (true) {
			Mat frame = cap.captureFrame();

			Mat processed = img.processFrame(frame);

			// Temporary placeholder.
			//
			// Future implementation:
			//
			// HandDetector
			//      ↓
			// GestureRecognizer
			//      ↓
			// OPEN_HAND
			//
			Gesture gesture = recognizer.getCurrentGesture();

			string gestureName = recognizer.getGestureName();

			string translation =translator.translateGesture(gestureName);

			Mat updatedFrame = img.drawText(processed, "Gesture: " + translation);

			imshow("Processed feed", updatedFrame);

			if (waitKey(30) >= 0) {
				break;
			}
		}

		cap.stopCamera();
	}

	catch (const char* msg) {
		cout << msg; // exception
	}

	// Future use for drawText()
	// putText(frame, "Gesture: HELP", Point(20, 40), FONT_HERSHEY_SIMPLEX, 0.8, Scalar(255, 255, 255), 2);
	return 0;
}


