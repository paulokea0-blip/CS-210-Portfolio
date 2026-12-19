/*
 * main.cpp
 *
 *  Date: December 13, 2026
 *  Author: Paul Okea
 *  Course: CS 210 Programming Languages - Project Three
 *  Purpose: Corner Grocer item tracker. Reads the day's purchase records,
 *           backs up the item counts to frequency.dat, and offers a menu to
 *           look up one item, list every item's count, show a histogram,
 *           or exit.
 */

#include <iostream>
#include <string>

#include "GroceryTracker.h"

using std::cin;
using std::cout;
using std::endl;
using std::string;

// File names are constants so they are defined in one place
const string INPUT_FILE_NAME = "CS210_Project_Three_Input_File.txt";
const string BACKUP_FILE_NAME = "frequency.dat";

// Menu choices, named so the code doesn't rely on "magic numbers"
enum MenuOption {
    FIND_ITEM = 1,
    LIST_ALL_ITEMS = 2,
    SHOW_HISTOGRAM = 3,
    EXIT_PROGRAM = 4
};

// Prints the four menu options
void displayMenu() {
    cout << "========== Corner Grocer ==========" << endl;
    cout << " 1 - Look up how often an item sold" << endl;
    cout << " 2 - List every item and its count" << endl;
    cout << " 3 - Show a histogram of all items" << endl;
    cout << " 4 - Exit" << endl;
    cout << "===================================" << endl;
}

// Reads a menu choice from 1 to 4. Letters, decimals, and numbers outside
// that range get an error message and the user is asked again.
int getMenuChoice() {
    while (true) {
        cout << "Enter your choice (1-4): ";
        string input;
        if (!std::getline(cin, input)) {
            return EXIT_PROGRAM;  // Input ended (console closed), so exit safely
        }

        // Accept exactly one digit from 1 to 4
        if (input.length() == 1 && input[0] >= '1' && input[0] <= '4') {
            return input[0] - '0';
        }
        cout << "Invalid choice. Please enter a number from 1 to 4." << endl;
    }
}

// Menu option 1: asks for an item and prints how many times it sold
void lookUpItem(const GroceryTracker& t_tracker) {
    string itemName;
    while (itemName.empty()) {
        cout << "Enter the item to look up: ";
        if (!std::getline(cin, itemName)) {
            return;
        }
        // Remove spaces the user may have typed before or after the name
        const auto firstLetter = itemName.find_first_not_of(" \t");
        const auto lastLetter = itemName.find_last_not_of(" \t");
        itemName = (firstLetter == string::npos)
            ? ""
            : itemName.substr(firstLetter, lastLetter - firstLetter + 1);

        if (itemName.empty()) {
            cout << "Please type an item name." << endl;
        }
    }

    cout << itemName << " was purchased " << t_tracker.getItemFrequency(itemName)
         << " time(s) today." << endl << endl;
}

int main() {
    GroceryTracker tracker;

    // Read the records and create the backup file at startup, with no
    // input needed from the user
    if (!tracker.loadPurchaseRecords(INPUT_FILE_NAME)) {
        cout << "Error: Could not open " << INPUT_FILE_NAME << "." << endl;
        cout << "Make sure the file is in the same folder as the program." << endl;
        return 1;
    }
    if (!tracker.hasRecords()) {
        cout << "Warning: " << INPUT_FILE_NAME << " has no items in it." << endl;
    }
    if (!tracker.writeBackupFile(BACKUP_FILE_NAME)) {
        cout << "Warning: Could not create the backup file " << BACKUP_FILE_NAME << "." << endl;
    }

    // Keep showing the menu until the user picks option 4
    int choice = 0;
    while (choice != EXIT_PROGRAM) {
        displayMenu();
        choice = getMenuChoice();

        switch (choice) {
        case FIND_ITEM:
            lookUpItem(tracker);
            break;
        case LIST_ALL_ITEMS:
            tracker.printAllFrequencies();
            break;
        case SHOW_HISTOGRAM:
            tracker.printHistogram();
            break;
        case EXIT_PROGRAM:
            cout << "Goodbye!" << endl;
            break;
        }
    }

    return 0;
}
