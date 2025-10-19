/* Program Name: mpg.cpp
 * Student Name: Alex Chen
 * Net ID: achen22
 * Student ID: 000664140
 * Program Description: Take user input (car/truck miles & gallons), then calculate the average
 * miles per hour of the vehicles added altogether */

#include <iostream>
#include <limits>

using namespace std;

int main() {
     // Declare variables to store data about cars and trucks
    int cars, trucks;
    cars = trucks = 0;
    double carMiles, carGallons, truckMiles, truckGallons;
    carMiles, carGallons, truckMiles, truckGallons = 0;
      // Start a loop that stops when user types "done"
    while (true) {
        string input;
        cout << "Enter command: ";
        cin >> input;
        // Check if the user wants to exit the program
        if (input == "done") {
            break;
        } 
        else if (input == "car" || input == "truck") {
            double miles;
            double gallons;
            // Use a loop to ensure valid input
            cout << "Enter " << input << "'s miles: ";
            while (!(cin >> miles)) {
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                cout << "Enter " << input << "'s miles: ";
            }
            // Use a loop to ensure valid input
            cout << "Enter " << input << "'s gallons: ";
            while (!(cin >> gallons)) {
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                cout << "Enter " << input << "'s gallons: ";
            }
            // Update the total miles and gallons
            if (input == "car") {
                carMiles += miles;
                carGallons += gallons;
                cars++;
            } 
            else {
                truckMiles += miles;
                truckGallons += gallons;
                trucks++;
            }
        } 
        else {
            cout << "Unknown command." << endl;
        }
    }
    // If there are 0 cars or 0 trucks, will print that there are none
    if (cars == 0) {
        cout << "Fleet has no cars." << endl;
    }
    else {
        double avgCarMPG = carMiles / carGallons;
        cout << "Average car MPG = " << avgCarMPG << endl;
    }
    if (trucks == 0) {
        cout << "Fleet has no trucks." << endl;
    } 
    else {
        double avgTruckMPG = truckMiles / truckGallons;
        cout << "Average truck MPG = " << avgTruckMPG << endl;
    }
    return 0;
}


