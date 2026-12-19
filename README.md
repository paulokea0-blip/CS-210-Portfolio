# Corner Grocer Item Tracker (CS 210 Project Three)

**Author:** Paul Okea
**Course:** CS 210 Programming Languages, Southern New Hampshire University
**Language:** C++

## Summary

The Corner Grocer wanted to rearrange its produce section, so it needed to know how often each item was bought. The store writes down every purchase in a text file throughout the day, but a raw list of words doesn't tell you much. This program reads that file, counts how many times each item shows up, and gives the user a menu to look up one item, see a list of every item with its count, or see the same counts as a text histogram. It also saves a backup of all the counts to `frequency.dat` as soon as the program starts.

## What I did well

I think the design is the strongest part. All the data and the code that works on it live in one `GroceryTracker` class, with the item counts kept in a private `std::map`. The map does a lot of the heavy lifting: it adds new items on its own, counts them with one line, and keeps everything in alphabetical order so the reports are easy to read. I also made the search ignore capitalization, so typing "zucchini" finds "Zucchini", and I validated every menu choice so the program doesn't crash when someone types a letter or a number outside 1 to 4.

## Where I could improve

- **Faster searches:** right now, looking up an item checks the map one entry at a time so it can ignore capitalization. Storing a lowercase version of each name as the key would let the map find items directly, which matters if the store's list ever gets big.
- **More flexible input:** the file names are hard-coded. Letting the user pick the input file, or reading it from a settings file, would make the program reusable for other days or other stores.
- **Better security and error handling:** the program could check that each line in the input file is actually a valid item name and skip anything weird, so a damaged or tampered file can't cause bad output.
- **Unit tests:** adding tests for the counting and search functions would catch mistakes before they reach users.

## Most challenging parts

Getting the histogram and the list to line up neatly was trickier than I expected, because item names are all different lengths. I solved it by tracking the longest name while reading the file and using `setw` to pad every name to the same width. Input validation also took some trial and error, since `cin >> number` can get stuck in a loop when someone types letters. Reading the whole line with `getline` and checking it myself fixed that. The resources I leaned on, and will keep using, are zyBooks, cppreference.com for how the standard library works, and the Visual Studio debugger for stepping through code line by line.

## Transferable skills

- Using maps and other standard containers to organize data instead of writing everything from scratch
- Reading from and writing to files, which comes up in almost every real program
- Splitting a program into a class with clear public and private sections
- Validating user input so a program doesn't break on bad data
- Planning the program before coding, then testing each menu option against expected results

## Maintainability, readability, and adaptability

I kept each job in its own function, so changing one feature doesn't break the others. Every file starts with a header comment, and the in-line comments explain *why* the code does something, not just what it does. I used clear names with consistent prefixes (`m_` for class members and `t_` for parameters), constants for the file names, and an `enum` for the menu options, so there are no mystery numbers in the code. To adapt it later, like adding a new menu option or a different report, you'd only need to add one method to the class and one case to the menu.

## Files

| File | Purpose |
|---|---|
| `main.cpp` | Starts the program, creates the backup file, and runs the menu |
| `GroceryTracker.h` | Declares the `GroceryTracker` class |
| `GroceryTracker.cpp` | Counting, backup, search, list, and histogram code |
| `CS210_Project_Three_Input_File.txt` | Sample purchase records for testing |
| `CornerGrocer.sln` / `.vcxproj` | Visual Studio project files |
