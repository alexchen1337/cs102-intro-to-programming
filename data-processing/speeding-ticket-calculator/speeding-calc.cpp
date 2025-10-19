/* Program Name: speeding-ticket-calculator.cpp
 * Student Name: Alex Chen
 * Net ID: achen22
 * Student ID: 000664140
 * Program Description: Take input files that contain information about speeding tickets, then output the date of the ticket, ticket ID, and the fine */

#include <fstream>
#include <iomanip>
#include <iostream>

using namespace std;

//! Remember: non-const globals are a penalty
//    "non-const globals" aka variables defined outside of a function e.g. main
//    without the const keyword are a penalty on your grade

const string THREE_LETTER_MONTHS[] = {
    "Jan", "Feb", "Mar", "Apr", "May", "Jun",
    "Jul", "Aug", "Sep", "Oct", "Nov", "Dec",
};

const double INTERSTATE_MULTIPLIER = 5.2243;
const double HIGHWAY_MULTIPLIER = 9.4312;
const double RESIDENTIAL_MULTIPLIER = 17.2537;
const double DEFAULT_MULTIPLIER = 12.916;

int serializeDate(const int year, const int month, const int day) {
	int finalYear;
	if (year < 100)
		finalYear = 2000 + year;
	else
		finalYear = year;
	int fullDate = (finalYear * 10000) + (month * 100) + day;
	return fullDate;
}

int main() {
	string inputFilename, outputFilename;
	int startMonth, startDay, startYear;
	int endMonth, endDay, endYear;

	ifstream fin;

	cout << "Enter a ticket file: ";
	cin >> inputFilename;
	fin.open(inputFilename);

	if (!fin.is_open()) {
		cerr << "Unable to open " << inputFilename << "." << endl;
		return 1;
	}
	
	cout << "Enter a report file: ";
	cin >> outputFilename;
	ofstream fout(outputFilename);

	if (!fout.is_open()) {
		cerr << "Unable to open " << outputFilename << "." << endl;
		return 1;
	}

	cout << "Enter report start date (mm dd yyyy): ";
	cin >> startMonth >> startDay >> startYear;

	cout << "Enter report end date   (mm dd yyyy): ";
	cin >> endMonth >> endDay >> endYear;

	int serialStartDate = serializeDate(startYear, startMonth, startDay);
    int serialEndDate = serializeDate(endYear, endMonth, endDay);

	int citationMonth, citationDay, citationYear, speed, speedLimit;
	string citationNumber;
	char roadType;

	while (fin >> citationNumber >> citationMonth >> citationDay >> citationYear >> speed >> speedLimit >> roadType) {
		double multiplier;

		if (roadType == 'i' || roadType == 'I')
			multiplier = INTERSTATE_MULTIPLIER;
		else if (roadType == 'h' || roadType == 'H')
			multiplier = HIGHWAY_MULTIPLIER;
		else if (roadType == 'r' || roadType == 'R')
			multiplier = RESIDENTIAL_MULTIPLIER;
		else
			multiplier = DEFAULT_MULTIPLIER;

		double fine = (speed - speedLimit) * multiplier;
		if (fine < 0)
			fine = 0;
		
		int serialCitationDate = serializeDate(citationYear, citationMonth, citationDay);

		if (serialCitationDate >= serialStartDate && serialCitationDate <= serialEndDate) {
			fout << setw(2) << setfill('0') << citationDay << "-";
			fout << THREE_LETTER_MONTHS[citationMonth-1] << "-";
			if (citationYear < 100)
				citationYear += 2000;
			fout << setw(4) << setfill(' ') << citationYear;
			fout << " " << setw(11) << left << citationNumber << "$" << fixed << setprecision(2) << setw(9) << right << fine << endl;
		}
	}

	fin.close();
	fout.close();


  return 0;
}
