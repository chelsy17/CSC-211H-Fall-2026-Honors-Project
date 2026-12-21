#include "SpeechGenerator.h"
//#include "VoiceKit.h"
#include <fstream>
#include <iostream>

//VoiceKit vk;
using namespace std;


string SpeechGenerator::readGesture() {
    // Opens the specified file
    ifstream fin;
    fin.open("Gestures.txt");
    
    if (!fin.is_open()) {
        throw "Unable to open file";
    }

    // Read gesture from the file
    string gesture;
    getline(fin, gesture);


}

void SpeechGenerator::speakPhrase(const string& phrase) {
    // Input validation: verify that a phrase was provided before attempting speech output
    if (phrase.empty()) {
        throw "No phrase provided";
    }

}

void SpeechGenerator::stopSpeech() {
    // Speech implementation will be added later

    // Clear the current speech message
    message.clear();
}