#pragma once
#include <string>

class SpeechGenerator {
private:
	std::string message;

public:
	
	std::string readGesture();

	// Converts translated text into speech output
	void speakPhrase(const std::string& phrase);

	// Stops currently playing speech
	void stopSpeech();
};