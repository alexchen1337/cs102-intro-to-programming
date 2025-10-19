/* Program Name: boiling.cpp
 * Student Name: Alex Chen
 * Net ID: achen22
 * Student ID: 000664140
 * Program Description: Prompt the user for a city, which then outputs the boiling point for specific city due to altitude changes */

#include <cmath> 
#include <fstream>
#include <iostream>
#include <iomanip>
#include <sstream> 
#include <string>
#include <vector>

using namespace std;

// Function that calculates boiling point based on altitude
double elevationToBoilingPoint(const double elevation) {
  double pressure = 29.921 * pow((1 - 0.0000068753 * elevation), 5.2559);
  return 49.161 * log(pressure) + 44.932;
}

int main(int argc, char *argv[]) {

	// Create vectors to store city names and altitudes connected to said cites
	vector<string> cityNames;
	vector<int> altitudes;

	// Checking for user error
	if (argc != 2) {
	cerr << "usage: ./boiling filename" << endl;
	return 1;
	}

	//Open input file & check if it opened successfully
	ifstream fin;
	fin.open(argv[1]);
	if (!fin.is_open()) {
	  cerr << "File failed to open." << endl;
	  return 1;
	}

	// Create a string to keep track of input file line and using getline() to ignore first line of each file
	string line;
	getline(fin,line);

	// While loop to put cities and altitudes into vectors
	while (getline(fin, line)) {
		string city, state, cityAltitude;
		istringstream sin(line);

		getline(sin, city, ',');
		getline(sin, state, ',');
		getline(sin, cityAltitude, ',');

		cityNames.push_back(city);
		altitudes.push_back(stoi(cityAltitude));
	}

	// Close da file
	fin.close();

	// Print out what cities the user can choose from
	cout << "Boiling Point at Altitude Calculator" << endl;
	for (int i = 0; i < int(cityNames.size()); i++) {
		cout << i+1 << ". " << cityNames[i] << endl;
	}

	// Ask for user input
	int inputNum;
	cout << "Enter city number: ";
	cin >> inputNum;

	// Create a variable boilingPoint so we can use the function we made earlier to calculate boiling point at certain elevation
	double boilingPoint = elevationToBoilingPoint(altitudes[inputNum-1]);

	cout << "The boiling point at " << cityNames[inputNum-1] << " is ";
	cout << fixed << setprecision(3) << boilingPoint << " degrees Fahrenheit." << endl;

  return 0;
}
