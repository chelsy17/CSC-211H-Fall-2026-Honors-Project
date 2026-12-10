#include "SpeechGenerator.h"

using namespace std;

void SpeechGenerator::speakPhrase(const string& phrase) {
    // Input validation: verify that a phrase was provided before attempting speech output
    if (phrase.empty()) {
        throw "No phrase provided";
    }

    // Store the phrase that will eventually be converted to speech
    message = phrase;
}

void SpeechGenerator::stopSpeech() {
    // Speech implementation will be added later

    // Clear the current speech message
    message.clear();
}