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
        case 'e':
            return room.east;
        case 'w':
            return room.west;
        default:
            cerr << "Invalid direction: " << direction << endl;
            return -1;  // Indicate an error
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
        case 'e':
            room.east = roomIndex;
            break;
        case 'w':
            room.west = roomIndex;
            break;
        default:
            cerr << "Invalid direction: " << direction << endl;
    }
}

// Take in a name and description and assign them to the room.
void setInfo(Room &room, const string &name, const string &description) {
    room.name = name;
    room.description = description;
}

// Print the room's name, description, and exits.
void look(const Room &room) {
    cout << "Room Name: " << room.name << endl;
    cout << "Description: " << room.description << endl;
    cout << "Exits: ";
    
    if (room.north != -1) cout << "N ";
    if (room.south != -1) cout << "S ";
    if (room.east != -1) cout << "E ";
    if (room.west != -1) cout << "W ";
    
    cout << endl;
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
        case 'e':
            return "EAST";
        case 'w':
            return "WEST";
        default:
            return "UNKNOWN";
    }
}

const Room *loadRooms(const char *const dungeonFilename) {
    ifstream fin(dungeonFilename);

    if (!fin.is_open()) {
        cerr << "error: file did not open correctly" << endl;
        return nullptr;
    }

    size_t tildeCount = 0;
    char ch;
    while (fin.get(ch)) {
        if (ch == '~') {
            tildeCount++;
        }
    }

    size_t roomCount = tildeCount / 3;
    fin.clear();
    fin.seekg(0);

    Room *rooms = new Room[roomCount];

    for (size_t i = 0; i < roomCount; i++) {
        string name, description;
        char exits;
        int roomIndex;

        getline(fin, name, '~');
        stripWhitespace(name);

        getline(fin, description, '~');
        stripWhitespace(description);

        fin >> exits >> roomIndex;

        setInfo(rooms[i], name, description);
        setExit(rooms[i], exits, roomIndex);
    }

    fin.close();
    return rooms;
}

int main(int argc, char **argv) {
    if (argc != 2) {
        cerr << "usage: " << "./mud filename" << endl;
        return 1;
    }

    const Room *rooms = loadRooms(argv[1]);

    if (!rooms) {
        return 1;
    }

    int currentRoom = 0; // Start at room 0

    while (true) {
        char input;
        cout << "> ";
        cin >> input;

        switch (input) {
            case 'q':
                delete[] rooms;
                return 0; // Quit the program
            case 'l':
                look(rooms[currentRoom]);
                break;
            case 'n':
            case 's':
            case 'e':
            case 'w':
                {
                    int nextRoom = getExit(rooms[currentRoom], input);
                    if (nextRoom != -1) {
                        cout << "You moved " << getDirectionName(input) << "." << endl;
                        currentRoom = nextRoom;
                    } else {
                        cout << "You can't go " << getDirectionName(input) << "!" << endl;
                    }
                }
                break;
            default:
                // Invalid input: do nothing
                break;
        }
    }

    // This part will not be reached, as the game loop can only be exited by quitting (q).
    // However, it's good practice to clean up resources.
    delete[] rooms;
    return 0;
}

