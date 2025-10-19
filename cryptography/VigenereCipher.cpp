/* Program Name: VigenereCipher.cpp
 * Student Name: Alex Chen
 * Net ID: achen22
 * Student ID: 000664140
 * Program Description: BRIEF, 1-2 SENTENCE DESCRIPTION HERE */

#include <fstream>
#include <iostream>
#include <stdlib.h>
using namespace std;

class VigenereCipher {
  private:
    string key;
    char vTable[26][26];
    string fileToString(string fileName);
    void stringToFile(string s, string outputFileName);
    string makeKeystream(string msg);

  public:
    VigenereCipher(string k);
    void encrypt(string inputFile, string outputFile);
    void decrypt(string inputFilename, string outputFilename);
    void printVTable();
};

string VigenereCipher::fileToString(string fileName) {
    ifstream fin(fileName);
    string message;
    char character;

    if (!fin.is_open()) {
        cerr << "file " << fileName << " unable to open." << endl;
        exit(1);
    }
    while (fin.get(character)) {
        message.push_back(character);
    }
    fin.close();
    return message;
}

void VigenereCipher::stringToFile(string s, string outputFileName) {
    ofstream fout(outputFileName);
    if (!fout.is_open()) {
        cerr << "output file " << outputFileName << " unable to open." << endl;
        exit(1);
    }
    fout << s;
    fout.close();
}

string VigenereCipher::makeKeystream(string msg) {
	string keystream;
	for (int i = 0; i < msg.length(); i++) {
		keystream += key[i%key.length()];
	}
	return keystream;
}

VigenereCipher::VigenereCipher(string k) {
	key = k;
	const string alphabet = "abcdefghijklmnopqrstuvwxyz";
	for (int i = 0; i < 26; i++) {
		for (int j = 0; j < 26; j++) {
			vTable[i][j] = alphabet[(i+j)%26];
		}
	}
}

void VigenereCipher::encrypt(string inputFile, string outputFile) {
	string cipherText;
	string message = fileToString(inputFile);
	string keystream = makeKeystream(message);
	int counter = 0;
	for (int i = 0; i < message.length(); i++) {
		char messageChar = message[i];
		char keyChar = keystream[i-counter];
		if (isalpha(messageChar)) {
			char base = 'a';
			char encryptedChar = vTable[messageChar-base][keyChar-base];
			cipherText += encryptedChar;
		}	
		else {
			cipherText += messageChar;
			counter++;
		}
	}
	stringToFile(cipherText, outputFile);
}

void VigenereCipher::decrypt(string inputFile, string outputFile) {
	string plainText;
	string message = fileToString(inputFile);
	string keystream = makeKeystream(message);
	int counter = 0;
	for (int i = 0; i < message.length(); i++) {
		char messageChar = message[i];
		char keyChar = keystream[i-counter];
		if (isalpha(messageChar)) {
			char base = 'a';
			char decryptedChar = vTable[(26 + (messageChar-keyChar))%26][0];
			plainText += decryptedChar;
		}	
		else {
			plainText += messageChar;
			counter++;
		}
	}
	stringToFile(plainText, outputFile);
}

void VigenereCipher::printVTable() {
    for (int i = 0; i < 26; i++) {
        for (int j = 0; j < 26; j++) {
            cout << " " << vTable[i][j] << " ";
        }
        cout << endl;
    }
}

int main(int argc, char **argv) {

	if (argc != 5) {
		cerr << "usage: ./vigenereCipher inputFilename outputFilename key [e/d]" << endl;
		return -1;
	}
	string input = argv[1];
	string output = argv[2];
	string key = argv[3];
	string choice = argv[4];

    VigenereCipher v(key);
	if (choice == "e") 
		v.encrypt(input, output);
	else
		v.decrypt(input, output);
	return 0;
}
