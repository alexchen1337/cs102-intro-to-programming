/* Program Name: lab8.cpp
 * Student Name: Alex Chen
 * Net ID: achen22
 * Student ID: 000664140
 * Program Description: Gets a collection of bit sets and tests, sets, clears, and gets binary representations of each set. */

#include <iostream>
#include <sstream>
#include <string>
#include <vector>

using namespace std;

class BITSET {
    vector<int> mSets;

public:
    BITSET();
    bool Test(int index) const;
    void Set(int index);
    void Clear(int index);
    int GetNumSets() const;
    int GetSet(int index) const;
};

string ToBinary(int bit_set, int spacing = 4);

int main() {
    BITSET sets;
    string command;
    int which;

    do {
        cout << "> ";

        if (!(cin >> command)) {
            // If cin fails for any reason, break and quit.
            break;
        }

        if ("t" == command) {
			// Test bit at index
            if (!(cin >> which)) {
                cout << "Invalid index\n";
            } else {
                cout << sets.Test(which) << '\n';
            }
        } else if ("s" == command) {
            // Set bit at index
			if (!(cin >> which)) {
                cout << "Invalid index\n";
            } else {
                sets.Set(which);
            }
        } else if ("g" == command) {
            // Get binary representation of set
			int spacing;
            string line;
            getline(cin, line);
            istringstream sin{line};
            if (!(sin >> which)) {
                cout << "Invalid index\n";
            } else {
                if (!(sin >> spacing)) {
                    spacing = 4;
                }
                cout << ToBinary(sets.GetSet(which), spacing) << '\n';
            }
        } else if ("c" == command) {
			// Clear bit at index
            if (!(cin >> which)) {
                cout << "Invalid index\n";
            } else {
                sets.Clear(which);
            }
        } else if ("n" == command) {
			// Prints the number of sets in a bitset
			cout << sets.GetNumSets() << '\n';
        } else if ("q" == command) {
            break; // Exit the loop on 'q'
        } else {
            cout << "Unknown command '" << command << "'\n";
        }
    } while (true);

    return 0;
}

// Function to convert integer bitset to binary 
string ToBinary(int bit_set, int spacing) {
    string ret;
    int bit_count = 0;  // To count the number of bits processed
    for (int i = 31; i >= 0; i--) {
        if (bit_set & (1 << i)) {
            ret += '1';
        } else {
            ret += '0';
        }

        bit_count++;

        // Check to see if we need a space here
        if (bit_count % spacing == 0 && i != 0) {
            ret += ' ';
        }
    }
    return ret;
}


BITSET::BITSET() : mSets(1, 0) {}

bool BITSET::Test(int index) const {
    // Calculate set and bit index
	int which_set = index / 32;
    int which_bit = index % 32;

	// Check if set index is greater than current number of sets
    if (which_set >= GetNumSets()) {
        return false;
    }
    return mSets[which_set] & (1 << which_bit);
}

void BITSET::Set(int index) {
	// Calculate set and bit index
    int which_set = index / 32;
    int which_bit = index % 32;
	
	// Check if set index is greater than current number of sets
    if (which_set >= GetNumSets()) {
        mSets.resize(which_set + 1, 0);
    }
    mSets.at(which_set) |= (1 << which_bit);
}

void BITSET::Clear(int index) {
    int which_set = index / 32;
    int which_bit = index % 32; 

    if (which_set < GetNumSets()) {
        mSets.at(which_set) &= ~(1 << which_bit); // Clear the specified bit

        // Check if the highest set is empty and truncate if necessary
        while (GetNumSets() > 1 && mSets.back() == 0) {
            mSets.pop_back();
        }
    }
}

int BITSET::GetNumSets() const {
    return static_cast<int>(mSets.size());
}

int BITSET::GetSet(int which_set) const {
    // Checks to see if index exists
	if (which_set < GetNumSets()) {
        return mSets[which_set];
    } else {
        return 0;
    }
}

