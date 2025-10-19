/* Program Name: bowling.cpp
 * Student Name: Alex Chen
 * NET ID: achen22
 * Student ID : 000-66-4140
 * Program Description: This program scores bowling based on frames and the amount of pins hit during certian rolls
 */

#include <iostream>
#include <string>
#include <vector>

using namespace std;

const size_t NUMBER_OF_FRAMES = 10;
const size_t ROLLS_PER_FRAME = 2;
const size_t TOTAL_ROLLS = NUMBER_OF_FRAMES * 2 + 1; // 21
const int NUMBER_OF_PINS = 10;

// Use for debugging
void printPlayerRolls(const vector<int> &playerRolls) {
	for (size_t i =0; i < playerRolls.size(); ++i) {
		cerr << playerRolls[i] << " ";
	}
}

// Takes user input and formats a vector in frame style
vector<int> inputPlayerRolls() {
	vector<int> playerRolls(TOTAL_ROLLS, 0);
	int rollInput;
	// Track whether the 10th frame should have a third roll
	bool doThird = false;
	for (size_t frame = 0; frame < NUMBER_OF_FRAMES; ++frame) {
		for (size_t roll = 0; roll < ROLLS_PER_FRAME; ++roll) {
			cout << "Enter score for frame " << frame + 1 << ", roll " << roll + 1 << ": ";
			cin >> rollInput;

			// Checks for a strike
			if (rollInput == NUMBER_OF_PINS && roll == 0){
				// Checks if 10th frame (lol)
				if (frame == NUMBER_OF_FRAMES-1) {
					doThird = true;
					playerRolls[frame * 2] = rollInput;
				}
				// Frames 1-9 (woohoo)
				else {
					playerRolls[frame * 2] = rollInput;
					playerRolls[frame* 2 + 1] = 0;
					break;
				}
			}
			// Checks if it is a spare
			else if (rollInput + playerRolls[frame * 2] == NUMBER_OF_PINS && roll == 1 && frame == NUMBER_OF_FRAMES - 1) {
				doThird = true;
				playerRolls[frame * 2 + roll] = rollInput;
			}
			// Open frames (had to look that one up)
			else {
				playerRolls[frame * 2 + roll] = rollInput;
			}
		}
	}
	// Checks for a 3rd roll in the 10th frame
	if (doThird) {
		cout << "Enter score for frame 10, roll 3: ";
		cin >> rollInput;
		playerRolls[20] = rollInput;
	}
	return playerRolls;
}

int calculatePlayerScore(const vector<int> &rolls) {
	int roundScore = 0;

	for (size_t frameNumber = 0; frameNumber < NUMBER_OF_FRAMES - 1; ++frameNumber) {
		const size_t currentFrame = frameNumber * 2;
		const size_t nextFrame = currentFrame + 2;
		const size_t nextNextFrame = nextFrame + 2;

		const int roll1 = rolls[currentFrame];
		const int roll2 = rolls[currentFrame + 1];
		const bool isStrike = roll1 == NUMBER_OF_PINS;
		const bool isSpare = roll1 + roll2 == NUMBER_OF_PINS;

		// Checks for a strike
		if (isStrike) {
			roundScore += NUMBER_OF_PINS;
			roundScore += rolls[nextFrame];
			// If second roll is a strike, add the first roll of the next next frame
			if (rolls[nextFrame] == NUMBER_OF_PINS && frameNumber != NUMBER_OF_FRAMES - 2) {
				roundScore+= rolls[nextNextFrame];
			}
			// If second roll isn't a strike, add the second roll of the next frame
			else {
				roundScore += rolls[nextFrame + 1];
			}
		}
		// Checks for a spare
		else if (isSpare) {
			roundScore += NUMBER_OF_PINS;
			roundScore += rolls[nextFrame];
		}
		// Open frame
		else {
			roundScore += rolls[currentFrame] + rolls[currentFrame +1];
		}
	}

	// 10th frame (   >:(   )
	const size_t lastFrame = (NUMBER_OF_FRAMES) * 2;
	// Checks if it is a strike or a spare
	if (rolls[18] + rolls[19] >= NUMBER_OF_PINS) {
		// Adds up the whole 10th frame
		roundScore += rolls[lastFrame] + rolls[lastFrame - 1] + rolls[lastFrame - 2];
	}
	// Open 10th frame
	else {
		roundScore += rolls[lastFrame - 1] + rolls[lastFrame - 2];
	}
	return roundScore;
}


// Prints the game summary
void printGameSummary(const vector<string> &playerNames, const vector<int> &playerScores) {
	if (playerNames.size() == 0) {
		cout << "No players were entered." << endl;
		return;
	}

	cout << endl;

	for (size_t i = 0; i < playerNames.size(); ++i) {
		cout << playerNames[i] << " scored " << playerScores[i] << "." << endl;
	}

	// Assigns worstPlayerName and bestPlayerName to first values in respective vectors
	string worstPlayerName = playerNames[0];
	int worstPlayerScore = playerScores[0];

	string bestPlayerName = playerNames[0];
	int bestPlayerScore = playerScores[0];

	// Finds and assigns the actual best/worst player scores and their names
	for (size_t i = 1; i < playerNames.size(); ++i) {
		if (playerScores[i] < worstPlayerScore) {
			worstPlayerName = playerNames[i];
			worstPlayerScore = playerScores[i];
		}
		if (playerScores[i] > bestPlayerScore) {
			bestPlayerName = playerNames[i];
			bestPlayerScore = playerScores[i];
		}
	}

	// Prints the results of the best and worst players
	cout << worstPlayerName << " did the worst by scoring " << worstPlayerScore << "." << endl;
	cout << bestPlayerName << " won the game by scoring " << bestPlayerScore << "." << endl;
}

int main() {
	vector<string> playerNames;
	vector<int> playerScores;

	while (true) {
		string inputString;
		cout << "Enter player's name (done for no more players): ";
		cin >> inputString;

		if (inputString == "done") {
			break;
		}

		const vector<int> playerRolls = inputPlayerRolls();
		const int roundScore = calculatePlayerScore(playerRolls);
		// Stores the name and scores
		playerNames.push_back(inputString);
		playerScores.push_back(roundScore);
		// Prevents infinite loop if cin is in a bad state
		if (!cin) {
			throw runtime_error("Invalid input");
		}
	}

	printGameSummary(playerNames, playerScores);

	return 0;
}
