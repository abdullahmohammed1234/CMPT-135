// mysort.cpp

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

// This program sorts lines from an input file either in lexicographical order,
// in reverse order, or by increasing string length based on command-line options.

#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <algorithm>

using namespace std;

// Function Prototypes
void printUsage();

// Main function
int main(int argc, char *argv[])
{
    if (argc < 2 || argc > 3)
    {
        cerr << "Error: Invalid number of Arguments" << '\n';
        printUsage();
        return 1;
    } // if

    string filename = argv[1];
    bool reverseSort = false;
    bool lengthSort = false;

    if (argc == 3)
    {
        string option = argv[2];
        if (option == "-r")
        {
            reverseSort = true;
        }
        else if (option == "-s")
        {
            lengthSort = true;
        }
        else
        {
            cerr << "Error: Invalid option " << option << '\n';
            printUsage();
            return 1;
        } // else
    } // if

    ifstream inputFile(filename);
    if (inputFile.fail())
    {
        cerr << "Error: Could not open file " << filename << '\n';
        printUsage();
        return 1;
    } // if

    vector<string> lines;
    string line;

    while (getline(inputFile, line))
    {
        lines.push_back(line);
    } // while

    if (lengthSort)
    {
        sort(lines.begin(), lines.end(), [](const string &a, const string &b)
            {
                if (a.length() != b.length())
                    return a.length() < b.length();
                return a < b; // alphabetical if same length
            });
    } // if
    else if (reverseSort)
    {
        sort(lines.begin(), lines.end());
        reverse(lines.begin(), lines.end());
    } // else if
    else
    {
        sort(lines.begin(), lines.end());
    } // else

    for (const auto &sortedLine : lines)
    {
        cout << sortedLine << '\n';
    } // for

    return 0;
}

// Print correct usage instructions for the program
void printUsage()
{
    cerr << "Usage: ./mysort input_file.txt [-r|-s] \n"
         << " -r : sort in reverse order \n"
         << " -s : sort in increasing order of string length \n";
}
