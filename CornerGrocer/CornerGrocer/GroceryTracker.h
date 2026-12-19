/*
 * GroceryTracker.h
 *
 *  Date: December 13, 2026
 *  Author: Paul Okea
 *  Course: CS 210 Programming Languages - Project Three
 *  Purpose: Declares the GroceryTracker class for the Corner Grocer. The
 *           class reads the day's purchase records, counts how often each
 *           item was bought, saves a backup file, and displays the results.
 */

#ifndef CORNERGROCER_GROCERYTRACKER_H_
#define CORNERGROCER_GROCERYTRACKER_H_

#include <map>
#include <string>

class GroceryTracker {
public:
    // Reads every item from the input file and counts it.
    // Returns false if the file cannot be opened.
    bool loadPurchaseRecords(const std::string& t_inputFileName);

    // Writes every item and its count to the backup file.
    // Returns false if the file cannot be created.
    bool writeBackupFile(const std::string& t_backupFileName) const;

    // Returns how many times one item was purchased (0 if never).
    // The search ignores upper/lower case, so "apples" finds "Apples".
    int getItemFrequency(const std::string& t_itemName) const;

    // Menu option 2: prints every item with its count as a number
    void printAllFrequencies() const;

    // Menu option 3: prints every item with one asterisk per purchase
    void printHistogram() const;

    // Returns true if at least one item was loaded
    bool hasRecords() const;

private:
    // Each item name maps to how many times it was purchased.
    // std::map keeps the items in alphabetical order automatically.
    std::map<std::string, int> m_itemFrequencies;

    // Length of the longest item name, used to line up the output columns
    std::size_t m_longestNameLength = 0;

    // Returns a lowercase copy of the text, for case-insensitive searches
    static std::string toLowerCase(const std::string& t_text);
};

#endif // CORNERGROCER_GROCERYTRACKER_H_
