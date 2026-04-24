// line_check_q1.cpp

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

// This program checks if any lines in a file are longer than a given length.
// When the program finds a long line it prints "line 15 is too long: 106 characters".

#include <iostream>

using namespace std;

// Main function
int main()
{
    const int maxLineLength = 100;

    int lineNum = 1;
    int currentLineLength = 0;
    int numLongLines = 0;

    char c;

    // Read input character-by-character until EOF
    while (cin.get(c))
    {
        if (c == '\n')
        {
            if (currentLineLength > maxLineLength)
            {
                cout << "Line " << lineNum << " is too long: " << currentLineLength << " characters.\n";
                numLongLines++;
            } // if
            lineNum++;
            currentLineLength = 0;
        } // if
        else
        {
            currentLineLength++;
        } // else
    } // while

    if (currentLineLength > maxLineLength)
    {
        cout << "Line " << lineNum << " is too long: "
             << currentLineLength << " characters.\n";
        numLongLines++;
    }

    if (numLongLines == 0)
    {
        cout << "No lines are too long.\n";
    } // if
} // main
