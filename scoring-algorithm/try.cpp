#include <iostream>
#include <string>
#include <vector>

using namespace std;

const size_t NUMBER_OF_FRAMES = 10;
const size_t ROLLS_PER_FRAME = 2;
const size_t TOTAL_ROLLS = NUMBER_OF_FRAMES * 2 + 1;
const int NUMBER_OF_PINS = 10;

void printPlayerRolls(const vector<int> &playerRolls) {
    for (size_t i = 0; i < playerRolls.size(); ++i) {
        cerr << playerRolls[i] << " ";
    }
    cerr << endl;
}

vector<int> inputPlayerRolls() {
    vector<int> playerRolls(TOTAL_ROLLS, 0);
    int rollInput;

    for (size_t frame = 0; frame < NUMBER_OF_FRAMES; ++frame) {
        for (size_t roll = 0; roll < ROLLS_PER_FRAME; ++roll) {
            cout << "Enter score for frame " << frame + 1 << ", roll " << roll + 1 << ": ";
            cin >> rollInput;
            if (rollInput == NUMBER_OF_PINS) {
                playerRolls[frame * 2] = NUMBER_OF_PINS;
                if (frame == NUMBER_OF_FRAMES - 1) {
                    if (roll == 0) {
                        cout << "Enter score for frame 10, roll 2: ";
                        cin >> rollInput;
                        playerRolls[frame * 2 + 1] = rollInput;
                        if (rollInput == NUMBER_OF_PINS) {
                            cout << "Enter score for frame 10, roll 3: ";
                            cin >> rollInput;
                            playerRolls[frame * 2 + 2] = rollInput;
                        }
                    } else {
                        cout << "Enter score for frame 10, roll 3: ";
                        cin >> rollInput;
                        playerRolls[frame * 2 + 2] = rollInput;
                    }
                }
                break;
            } else {
                playerRolls[frame * 2 + roll] = rollInput;
            }
        }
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
        const bool isDoubleStrike = frameNumber == NUMBER_OF_FRAMES - 1 && isStrike && rolls[nextFrame] == NUMBER_OF_PINS;

        if (isDoubleStrike) {
            // Handle double strike
            roundScore += NUMBER_OF_PINS + rolls[nextFrame] + rolls[nextNextFrame];
        } else if (isStrike) {
            roundScore += NUMBER_OF_PINS + rolls[nextFrame] + rolls[nextFrame + 1];
        } else if (isSpare) {
            roundScore += NUMBER_OF_PINS + rolls[nextFrame];
        } else {
            roundScore += roll1 + roll2;
        }
    }

    return roundScore;
}


void printGameSummary(const vector<string> &playerNames, const vector<int> &playerScores) {
    if (playerNames.size() == 0) {
        cout << "No players were entered." << endl;
        return;
    }

    cout << endl;

    string worstPlayerName = playerNames[0];
    int worstPlayerScore = playerScores[0];

    string bestPlayerName = playerNames[0];
    int bestPlayerScore = playerScores[0];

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

    for (size_t i = 0; i < playerNames.size(); ++i) {
        cout << playerNames[i] << " scored " << playerScores[i] << "." << endl;
    }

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
            break; // Exit the loop when "done" is entered
        }

        playerNames.push_back(inputString); // Store player names

        const vector<int> playerRolls = inputPlayerRolls();
        const int roundScore = calculatePlayerScore(playerRolls);

        playerScores.push_back(roundScore); // Store player scores

        if (!cin) {
            throw runtime_error("Invalid input");
        }
    }

    printGameSummary(playerNames, playerScores);

    return 0;
}

