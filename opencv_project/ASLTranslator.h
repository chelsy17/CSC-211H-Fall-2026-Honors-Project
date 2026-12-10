#pragma once

#include <map>
#include <string>


// Translation mappings are loaded from an external text file so new
// gestures can be added without modifying source code.

class ASLTranslator {
private:

	// Stores pairs of gesture identifiers and their translated phrases
	std::map<std::string, std::string> phraseMappings;

public:

	// Converts a recognized gesture name into a readable phrase
	std::string translateGesture(const std::string& gesture);

	// Loads translation mappings from a file into memory and return success/failure
	bool loadMappings(const std::string& filename);
};