/* Program Name: mud.cpp
 * Student Name: Alex Chen
 * Net ID: achen22
 * Student ID:	000664140
 * Program Description: Dungeon game where user inputs directions and is given exits, trying to find where the end is.*/

#include <fstream>
#include <iostream>
#include <sstream>
#include <string>

using namespace std;

struct Room {
    int north = -1; // -1 means no room
    int south = -1;
    int east = -1;
    int west = -1;
    string name;
    string description;
};

// Take in a direction char, return the room index in that direction.
int getExit(const Room &room, const char direction) {
	switch (direction) {
		case 'n':
			return room.north;
		case 's':
			return room.south;
		case 'w':
			return room.west;
		case 'e':
			return room.east;
		default:
			cerr << "ERROR" << direction << endl;
			return -2;
	}
}

// Take in a direction char and index and assign the exit to the room.
void setExit(Room &room, const char direction, const int roomIndex) {
	switch (direction) {
		case 'n':
			room.north = roomIndex;
			break;
		case 's':
			room.south = roomIndex;
			break;
		case 'w':
			room.west = roomIndex;
			break;
		case 'e':
			room.east = roomIndex;
			break;
		default:
			cerr << "ERROR" << direction << endl;
			break;
	}
}

// Take in a name and description and assign them to the room.
void setInfo(Room &room, const string &name, const string &description) {
    room.name = name;
	room.description = description;
}

// Print the room's name, description, and exits.
void look(const Room &room) {
    cout << room.name;
	cout << '\n';
	cout << room.description << endl;
	cout << '\n';

	cout << "Exits: ";
	//Printing out what exits are available
	if (room.north != -1)
		cout << 'n';
	if (room.south != -1){
		if (room.north != -1)
			cout << ' ';
		cout << 's';
	}
	if (room.east != -1){
		if (room.north != -1 || room.south != -1)
			cout << ' ';
		cout << 'e';
	}
		
	if (room.west != -1){
		if (room.north != -1 || room.east != -1 || room.south != -1)
			cout << ' ';
		cout << 'w';
	}
	cout << "\n";
}

// Use for debugging
void dumpRooms(const Room *const rooms, const size_t roomCount) {
    for (size_t i = 0; i < roomCount; ++i) {
        cerr << "Room " << i << endl;
        cerr << "  name: " << rooms[i].name << endl;
        cerr << "  description: " << rooms[i].description << endl;
        cerr << "  north: " << rooms[i].north << endl;
        cerr << "  south: " << rooms[i].south << endl;
        cerr << "  east: " << rooms[i].east << endl;
        cerr << "  west: " << rooms[i].west << endl;
    }
}

// Removes whitespace inplace from the front and back of a string.
// "\n hello\n \n" -> "hello"
void stripWhitespace(string &str) {
    while (isspace(str.back())) {
        str.pop_back();
    }
    while (isspace(str.front())) {
        str.erase(str.begin());
    }
}

// Take in a char 'n', 's', 'e', or 'w' and return the full direction name.
// e.g. 'n' -> "NORTH"
// Helpful for converting user input to direction names.
string getDirectionName(const char direction) {
    switch (direction) {
		case 'n':
			return "NORTH";
		case 's':
			return "SOUTH";
		case 'w':
			return "WEST";
		case 'e':
			return "EAST";
		default:
			cerr << "ERROR" << direction << endl;
			return "OOPS";
	}
}
// Read in the rooms
const Room *loadRooms(const char *const dungeonFilename) {
    ifstream fin(dungeonFilename);

	//Error checking
    if (!fin.is_open()) {
        cerr << "error: file did not open correctly" << endl;
        return nullptr;
    }

	//Get tilde count
    size_t tildeCount = 0;
    char temp;
    while (fin.get(temp)) {
        if (temp == '~') {
            tildeCount++;
        }
    }

	//Find room count
    size_t roomCount = tildeCount / 3;
    fin.clear();
    fin.seekg(0);

    Room *rooms = new Room[roomCount];

const Room *loadRooms(const char *const dungeonFilename) {
    ifstream fin(dungeonFilename);

    if (!fin.is_open()) {
        cerr << "Error: Unable to open the file." << endl;
        return nullptr;
    }

    size_t tildeCount = 0;
    char temp;
    while (fin.get(temp)) {
        if (temp == '~') {
            tildeCount++;
        }
    }

    size_t roomCount = tildeCount / 3;
    fin.clear();
    fin.seekg(0);

    Room *rooms = new Room[roomCount];

    // Read in the rooms
    for (size_t i = 0; i < roomCount; i++) {
        string name, description, exits;

        if (!getline(fin, name, '~') || !getline(fin, description, '~') || !getline(fin, exits, '~')) {
            cerr << "Error reading room information from the file." << endl;
            delete[] rooms; // Clean up allocated memory
            fin.close();
            return nullptr;
        }

        stripWhitespace(name);
        stripWhitespace(description);

        setInfo(rooms[i], name, description);

        int count = 1;
        for (unsigned int j = 0; j < exits.length(); j++) {
            if (exits[j] == '\n')
                count++;
        }

        stringstream ss(exits);
        for (int j = 0; j < count; j++) {
            string index;
            char direction;
            if (!(ss >> direction >> index)) {
                cerr << "Error reading exit information from the file." << endl;
                cerr << "Problematic line: " << name << " | " << description << " | " << exits << endl;
                delete[] rooms; // Clean up allocated memory
                fin.close();
                return nullptr;
            }

            stripWhitespace(index);
            int x = stoi(index);
            setExit(rooms[i], direction, x);
        }
    }

    fin.close();
    return rooms;
}
    // Read in the rooms
    for (size_t i = 0; i < roomCount; i++) {
        string name, description, exits;

		// Error checking
        if (!getline(fin, name, '~') || !getline(fin, description, '~') || !getline(fin, exits, '~')) {
            delete[] rooms;
            fin.close();
            return nullptr;
        }

		// Strip white space from description and name
        stripWhitespace(name);
        stripWhitespace(description);

        setInfo(rooms[i], name, description);

		//Calculate number of exits for the room
        int count = -1;
        for (unsigned int j = 0; j < exits.length(); j++) {
            if (exits[j] == '\n')
                count++;
        }

		// Uses stringstream to modify given strings for exits
        stringstream ss(exits);
        for (int j = 0; j < count; j++) {
			string index;
            char direction;
			//Error checking
            if (!(ss >> direction >> index)) {
                delete[] rooms;
                fin.close();
                return nullptr;
            }

			// Stripping whitespace then setting exits for room
            stripWhitespace(index);
			int x = stoi(index);
            setExit(rooms[i], direction, x);
        }
    }

    fin.close();
    return rooms;
}

int main(int argc, char **argv) {

	// Error checking
	if (argc != 2) {
		cerr << "usage: ./mud filename" << endl;
		return -1;
	}

	// Make pointer for file name
	char *fileName = argv[1];
	const Room *rooms = loadRooms(fileName);
	// Error checking
	if (!rooms) {
		return -1;
	}
    int currentRoom = 0; // Start at room 0

    while (true) {

        char input;
        cout << "> ";
        cin >> input;

        switch (input) {
            // quit (q)

			case 'q':
				delete[] rooms;
				return 0; // Quit
            // look (l)

			case 'l':
				look(rooms[currentRoom]);
				break;
            // navigate (n, s, e, w)

			case 'n':
			case 's':
			case 'e':
			case 'w':
				{
					int nextRoom = getExit(rooms[currentRoom], input);
					if (nextRoom != -1) {
						cout << "You moved " << getDirectionName(input) << "." << endl;
						currentRoom = nextRoom;
					}
					else {
						cout << "You can't go " << getDirectionName(input) << "!" << endl;
					}
				}
				break;
			default:
				break;
            // invalid input: do nothing
        }
    }
    return 0;
}
