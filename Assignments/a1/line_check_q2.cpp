// line_check_q2.cpp

/////////////////////////////////////////////////////////////////////////
//
// Student Info
// ------------
//
// Name : Abdalla Elboraei
// St.# : 301641695
// Email: ame16@sfu.ca
//
//
// Statement of Originality
// ------------------------
//
// All the code and comments below are my own original work. For any non-
// original work, I have provided citations in the comments with enough detail
// so that someone can see the exact source and extent of the borrowed work.
//
// In addition, I have not shared this work with anyone else, and I have not
// seen solutions from other students, tutors, websites, books, etc.
//
/////////////////////////////////////////////////////////////////////////

// This program reads lines from standard input and checks if any line exceeds
// a specified maximum length. The default maximum length is 100 characters,
// but it can be changed by providing a command-line argument.

#include <iostream>
#include <string>
#include <cstdlib>

using namespace std;

// Main function
int main(int argc, char* argv[])
{
    int maxLineLength = 100;

    string line;
    int lineNum = 0;
    bool foundTooLong = false;

    if (argc > 2) {
        cerr << "Too many arguments. \n";
        cerr << "Usage: ./line_check_q2 [maxLineLength] \n";
        return 1;
    } // if

    if (argc == 2) {
        char* end;
        long value = strtol(argv[1], &end, 10);
        if (*end != '\0' || value < 0) {
            cerr << "Invalid argument " << argv[1] << '\n';
            cerr << "Usage: ./line_check_q2 [maxLineLength] \n";
            return 1;
        } // if
        maxLineLength = static_cast<int>(value);
    } // if

    while(getline(cin, line)) {
        lineNum++;
        if (static_cast<int>(line.length()) > maxLineLength) {
            cout << "Line " << lineNum << " is too long: " << line.length() << " characters.\n";
            foundTooLong = true;
        } // if
    } // while

    if(!foundTooLong) {
        cout << "No lines are too long.\n";
    } //if

    return 0;
} // main
