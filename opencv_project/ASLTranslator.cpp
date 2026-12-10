#include "ASLTranslator.h"

#include <fstream>
#include <sstream>
#include <iostream>

using namespace std;

string ASLTranslator::translateGesture(const string& gesture) {
    // Search for the gesture in the translation map
    // auto automatically determines the iterator type returned by phraseMappings.find()
    auto it = phraseMappings.find(gesture);

    // If gesture doesn't exist in the file
    if (it == phraseMappings.end()) {
        // Return a default message when the gesture is not found
        return "UNKNOWN";
    }

    // The returned iterator points to the matching key-value pair
    // where second represents the value associated with the gesture key
    return it->second;
}

bool ASLTranslator::loadMappings(const string& filename) {
    // Open the gesture mapping file
    ifstream file(filename);

    // Verify that the file was opened successfully
    if (!file.is_open()) {

        return false;
    }

    string line;

    // Read the file line by line
    while (getline(file, line)) {
        stringstream stream(line);

        string gesture;
        string phrase;

        // If '=' was found
        // string::npos indicates 'not found'
        if (getline(stream, gesture, '=') && getline(stream, phrase)) {
 
            // Store the key-value pair in the map
            phraseMappings[gesture] = phrase;
        }
    }

    return true;
}