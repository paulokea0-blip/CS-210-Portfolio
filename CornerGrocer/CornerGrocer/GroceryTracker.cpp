/*
 * GroceryTracker.cpp
 *
 *  Date: December 13, 2026
 *  Author: Paul Okea
 *  Course: CS 210 Programming Languages - Project Three
 *  Purpose: Implements the GroceryTracker class: counting items from the
 *           input file with a map, writing the frequency.dat backup file,
 *           searching for one item, and printing the list and histogram.
 */

#include "GroceryTracker.h"

#include <algorithm>
#include <cctype>
#include <fstream>
#include <iomanip>
#include <iostream>

using std::cout;
using std::endl;
using std::left;
using std::setw;
using std::string;

bool GroceryTracker::loadPurchaseRecords(const string& t_inputFileName) {
    std::ifstream inputFile(t_inputFileName);
    if (!inputFile.is_open()) {
        return false;  // Let the caller show the error message
    }

    m_itemFrequencies.clear();
    m_longestNameLength = 0;

    string itemName;
    // >> reads one word at a time and skips spaces and blank lines.
    // Each item in the file is a single word, such as "Potatoes".
    while (inputFile >> itemName) {
        // Using [] adds the item with a count of 0 the first time it is
        // seen, then ++ adds one for this purchase
        ++m_itemFrequencies[itemName];
        m_longestNameLength = std::max(m_longestNameLength, itemName.length());
    }

    inputFile.close();
    return true;
}

bool GroceryTracker::writeBackupFile(const string& t_backupFileName) const {
    std::ofstream backupFile(t_backupFileName);
    if (!backupFile.is_open()) {
        return false;
    }

    // One item per line: the name, a space, then the count (e.g. "Peas 8")
    for (const auto& item : m_itemFrequencies) {
        backupFile << item.first << " " << item.second << endl;
    }

    backupFile.close();  // Closing saves everything to the file
    return true;
}

int GroceryTracker::getItemFrequency(const string& t_itemName) const {
    const string searchName = toLowerCase(t_itemName);

    // Compare lowercase versions so the user's capitalization doesn't matter
    for (const auto& item : m_itemFrequencies) {
        if (toLowerCase(item.first) == searchName) {
            return item.second;
        }
    }
    return 0;  // The item was never purchased
}

void GroceryTracker::printAllFrequencies() const {
    cout << endl << "Items purchased today:" << endl;
    for (const auto& item : m_itemFrequencies) {
        // setw pads each name to the same width so the numbers line up
        cout << "  " << left << setw(static_cast<int>(m_longestNameLength) + 2)
             << item.first << item.second << endl;
    }
    cout << endl;
}

void GroceryTracker::printHistogram() const {
    cout << endl << "Purchase histogram (one * per item sold):" << endl;
    for (const auto& item : m_itemFrequencies) {
        // string(count, '*') builds a row with exactly 'count' asterisks
        cout << "  " << left << setw(static_cast<int>(m_longestNameLength) + 2)
             << item.first << string(item.second, '*') << endl;
    }
    cout << endl;
}

bool GroceryTracker::hasRecords() const {
    return !m_itemFrequencies.empty();
}

string GroceryTracker::toLowerCase(const string& t_text) {
    string lowerText = t_text;
    for (char& letter : lowerText) {
        // The unsigned char cast keeps tolower safe for any character value
        letter = static_cast<char>(std::tolower(static_cast<unsigned char>(letter)));
    }
    return lowerText;
}
