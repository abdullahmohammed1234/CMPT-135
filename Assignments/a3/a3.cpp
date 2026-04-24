// a3.cpp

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

#include "Chatbot.h"    // These are the only permitted includes!
#include "cmpt_error.h" // Don't include anything else.
#include <algorithm>
#include <cassert>
#include <cstdlib>
#include <ctime>
#include <fstream>
#include <iostream>
#include <string>
#include <vector>

using namespace std;

//
// ... write your code here here ...
//

// Echo bot
class Echo_bot : public Chatbot
{
private:
    string bot_name;
    string first_reply;
    string last_input;
    bool has_input;

public:
    Echo_bot(const string &name, const string &first_reply_message) : bot_name(name), first_reply(first_reply_message), last_input(""), has_input(false) {}

    string name() const override
    {
        return bot_name;
    }

    void give_to(const string &s) override
    {
        last_input = s;
        has_input = true;
    }

    string get_from() override
    {
        if (!has_input)
        {
            return first_reply;
        }
        return last_input;
    }

    ~Echo_bot() {}
};

// Random_bot
class Random_bot : public Chatbot
{
private:
    string bot_name;
    vector<string> replies;

    string random_reply() const
    {
        int index = rand() % replies.size();
        return replies[index];
    }

public:
    Random_bot(const string &name, const vector<string> &reply_vector) : bot_name(name), replies(reply_vector)
    {
        if (replies.empty())
        {
            cmpt::error("Random_bot constructor: reply vector is empty");
        }
    }
    Random_bot(const string &name, const string &filename) : bot_name(name)
    {
        ifstream infile(filename);
        if (!infile)
        {
            cmpt::error("Random_bot constructor: cannot open file " + filename);
        }
        string line;
        while (getline(infile, line))
        {
            replies.push_back(line);
        }
        if (replies.empty())
        {
            cmpt::error("Random_bot constructor: file contains no_replies");
        }
    }
    string name() const override
    {
        return bot_name;
    }
    void give_to(const string &s) override
    {
        (void)s;
    }
    string get_from() override
    {
        return random_reply();
    }
    ~Random_bot() {}
};

// Datetime_bot
class Datetime_bot : public Chatbot
{
private:
    string bot_name;
    string last_input;
    // searched online for how to convert string to lowercase in C++ and found this solution. My search (how to change to lowercase in c++)
    string to_lower(const string &s) const
    {
        string result = s;
        transform(result.begin(), result.end(), result.begin(), [](unsigned char c)
                  { return tolower(c); });
        return result;
    }
    string two_digit(int n) const
    {
        if (n < 10)
        {
            return "0" + to_string(n);
        }
        return to_string(n);
    }
    string current_date() const
    {
        time_t now = time(nullptr);
        tm *local = localtime(&now);
        int year = local->tm_year + 1900;
        int month = local->tm_mon + 1;
        int day = local->tm_mday;
        return to_string(year) + "-" + two_digit(month) + "-" + two_digit(day);
    }
    string current_time_only() const
    {
        time_t now = time(nullptr);
        tm *local = localtime(&now);
        int hour = local->tm_hour;
        int min = local->tm_min;
        int sec = local->tm_sec;
        return two_digit(hour) + ":" + two_digit(min) + ":" + two_digit(sec);
    }

public:
    Datetime_bot(const string &name) : bot_name(name), last_input("") {}
    string name() const override
    {
        return bot_name;
    }
    void give_to(const string &s) override
    {
        last_input = s;
    }
    // I searched online for how to detect if a substring exists in a string in C++ and found this solution. My search (how to check if string contains substring in c++)
    string get_from() override
    {
        string lower = to_lower(last_input);
        bool has_date = (lower.find("date") != string::npos);
        bool has_time = (lower.find("time") != string::npos);
        if (has_date && has_time)
        {
            return "Today is " + current_date() + " and the current time is " + current_time_only() + ".";
        }
        else if (has_date)
        {
            return current_date();
        }
        else if (has_time)
        {
            return "The current time is " + current_time_only();
        }
        else
        {
            return "Ask me about the date or time!";
        }
    }
    ~Datetime_bot() {}
};

/*
Turing_bot Design Notes

This chatbot is inspired by ELIZA (1966), one of the earliest natural language
processing programs developed by Joseph Weizenbaum at MIT:
https://en.wikipedia.org/wiki/ELIZA

Techniques used:

1. Reflection:
   The bot transforms statements into questions
   (e.g., "I am sad" → "Why are you sad?")

2. Keyword detection:
   Detects emotional words like "sad", "happy", "stress", etc.

3. Memory:
   Stores the user's name and previous topic, and refers back to them later.

4. Topic tracking:
   Remembers last meaningful subject and can revisit it.

5. Random variation:
   Uses simple randomness to vary replies and avoid repetition.
*/

class Turing_bot : public Chatbot
{
private:
    string bot_name;
    string last_input;
    string user_name;
    string last_topic;
    vector<string> generic_responses = {
        "That's interesting. Tell me more.",
        "Why do you say that?",
        "How does that make you feel?",
        "Can you explain that further?",
        "What do you think that means?"};
    string to_lower(const string &s) const
    {
        string result = s;
        transform(result.begin(), result.end(), result.begin(), [](unsigned char c)
                  { return tolower(c); });
        return result;
    }
    bool contains(const string &text, const string &word) const
    {
        return text.find(word) != string::npos;
    }
    string random_generic() const
    {
        int index = rand() % generic_responses.size();
        return generic_responses[index];
    }
    void detect_name(const string &lower)
    {
        size_t pos = lower.find("my name is");
        if (pos != string::npos)
        {
            string extracted = last_input.substr(pos + 11);
            user_name = extracted;
        }
    }

public:
    Turing_bot(const string &name) : bot_name(name) {}
    string name() const override
    {
        return bot_name;
    }
    void give_to(const string &s) override
    {
        last_input = s;
    }
    string get_from() override
    {
        string lower = to_lower(last_input);
        size_t name_pos = lower.find("my name is ");
        if (name_pos != string::npos)
        {
            user_name = last_input.substr(name_pos + 11);
            return "Nice to meet you, " + user_name + ". What would you like to talk about?";
        }
        if (contains(lower, "sad") || contains(lower, "depressed"))
        {
            last_topic = "sadness";
            return "I'm sorry you're feeling that way. What do you think is causing it?";
        }
        if (contains(lower, "happy") || contains(lower, "excited"))
        {
            last_topic = "happiness";
            return "That's wonderful to hear! What made you feel that way?";
        }
        if (contains(lower, "stress") || contains(lower, "anxious"))
        {
            last_topic = "stress";
            return "Stress can be overwhelming. What’s been on your mind lately?";
        }
        if (contains(lower, "because"))
        {
            return "Do you think that's the real reason?";
        }
        if (lower.find("i am ") != string::npos)
        {
            string statement = last_input.substr(5);
            return "Why are you " + statement + "?";
        }
        if (!last_topic.empty())
        {
            return "Earlier you mentioned " + last_topic + ". Has anything changed since then?";
        }
        return random_generic();
    }
    ~Turing_bot() override {}
};

// Functions
void converse_with_user_first(Chatbot *bot)
{
    cout << "Conversation with " << bot->name() << " (type !done to quit) \n\n";
    string input;
    int turn = 1;
    while (true)
    {
        cout << "User " << turn << "> ";
        getline(cin, input);
        cout << bot->name() << " " << turn << "> ";
        bot->give_to(input);
        cout << bot->get_from() << "\n\n";
        if (input == "!done")
        {
            break;
        }
        turn++;
    }
    cout << "User conversation with " << bot->name() << " ended\n";
}

void converse_with_user_second(Chatbot *bot)
{
    cout << "Conversation with " << bot->name() << " (type !done to quit)\n\n";
    string input;
    int turn = 1;
    while (true)
    {
        cout << bot->name() << " " << turn << "> " << bot->get_from() << "\n";
        cout << "User " << turn << "> ";
        getline(cin, input);
        bot->give_to(input);
        cout << "\n";
        if (input == "!done")
        {
            break;
        }
        turn++;
    }
    cout << "User conversation with " << bot->name() << " ended\n";
}

int tests_passed = 0;
int tests_failed = 0;
int test_number = 1;

void run_test(const string &description, const string &expected, const string &actual)
{
    cout << "Test " << test_number << ": " << description << "\n";
    if (expected == actual)
    {
        cout << "Passed\n\n";
        tests_passed++;
    }
    else
    {
        cout << "Failed\n";
        cout << "Expected: \"" << expected << "\"\n";
        cout << "Actual:   \"" << actual << "\"\n\n";
        tests_failed++;
    }
    test_number++;
}

int main()
{
    cout << "Assignment 3: Chatbots\n";
    //
    // ... put code for testing your functions here ...
    //
    srand(static_cast<unsigned int>(time(nullptr)));
    Echo_bot ebot("repeato", "repeato is ready to go!");
    // Test 1 — First reply
    run_test("First reply without input", "repeato is ready to go!", ebot.get_from());
    // Test 2 — Echo simple input
    ebot.give_to("Hello!");
    run_test("Echo simple input", "Hello!", ebot.get_from());
    // Test 3 — Echo long input
    string long_input(1000, 'A');
    ebot.give_to(long_input);
    run_test("Echo large string input", long_input, ebot.get_from());
    // Test 4 — Empty string
    ebot.give_to("");
    run_test("Echo empty string", "", ebot.get_from());
    // Test 5 — Random input
    ebot.give_to("42!@#random_text$%^");
    run_test("Echo random symbols", "42!@#random_text$%^", ebot.get_from());
    vector<string> cat_sounds = {"meow", "purr", "meeeeow"};
    Random_bot cat("Mittens", cat_sounds);
    // Test 6 — name test
    run_test("Random_bot name()", "Mittens", cat.name());
    // Test 7 — reply must be one of the vector items
    {
        string reply = cat.get_from();
        bool valid = false;
        for (const string &s : cat_sounds)
        {
            if (reply == s)
            {
                valid = true;
                break;
            }
        }
        run_test("Random reply is in vector", "true", valid ? "true" : "false");
    }
    // Test 8 — large vector
    vector<string> big_vector;
    for (int i = 0; i < 1000; i++)
    {
        big_vector.push_back("reply_" + to_string(i));
    }
    Random_bot big_bot("Biggie", big_vector);
    {
        string reply = big_bot.get_from();
        bool valid = false;
        for (const string &s : big_vector)
        {
            if (reply == s)
            {
                valid = true;
                break;
            }
        }
        run_test("Random reply from large vector", "true", valid ? "true" : "false");
    }
    Datetime_bot dt("deetee");
    // Test 1 — Name test
    run_test("Datetime_bot name()", "deetee", dt.name());
    // Test 2 — Neither date nor time
    dt.give_to("hello there");
    run_test("No keyword test", "Ask me about the date or time!", dt.get_from());
    // Test 3 — Date only format
    dt.give_to("what is the date?");
    {
        string reply = dt.get_from();
        bool correct_format = reply.size() == 10 && reply[4] == '-' && reply[7] == '-';
        run_test("Date format test", "true", correct_format ? "true" : "false");
    }
    // Test 4 — Time only format
    dt.give_to("tell me the time");
    {
        string reply = dt.get_from();
        bool has_phrase = reply.find("The current time is ") == 0;
        bool has_colons = reply.find(':') != string::npos;
        run_test("Time phrase present", "true", has_phrase ? "true" : "false");
        run_test("Time contains colon", "true", has_colons ? "true" : "false");
    }
    // Test 5 — Both date and time
    dt.give_to("give me the date and time please");
    {
        string reply = dt.get_from();
        bool has_today = reply.find("Today is ") == 0;
        bool has_and_time = reply.find("and the current time is") != string::npos;
        run_test("Combined date/time phrase start", "true", has_today ? "true" : "false");
        run_test("Combined date/time phrase middle", "true", has_and_time ? "true" : "false");
    }
    // Test 6 — Case insensitivity
    dt.give_to("WHAT'S THE dAtE???");
    {
        string reply = dt.get_from();
        bool correct_format = reply.size() == 10 && reply[4] == '-' && reply[7] == '-';
        run_test("Case insensitive date detection", "true", correct_format ? "true" : "false");
    }
    // Test 7 — Substring detection
    dt.give_to("update me");
    {
        string reply = dt.get_from();
        bool is_date_format = reply.size() == 10 && reply[4] == '-' && reply[7] == '-';
        run_test("Substring 'date' inside 'update'", "true", is_date_format ? "true" : "false");
    }
    Turing_bot smart("Alan");
    // Test 1 — Name test
    run_test("Turing_bot name()", "Alan", smart.name());
    // Test 2 — Name detection
    smart.give_to("My name is Sarah");
    {
        string reply = smart.get_from();
        bool contains_name = reply.find("Sarah") != string::npos;
        run_test("Name detection", "true", contains_name ? "true" : "false");
    }
    // Test 3 — Sad detection
    smart.give_to("I feel sad today");
    {
        string reply = smart.get_from();
        bool has_sad_response = reply.find("sorry") != string::npos || reply.find("causing") != string::npos;
        run_test("Sad emotion detection", "true", has_sad_response ? "true" : "false");
    }
    // Test 4 — Happy detection
    smart.give_to("I am happy");
    {
        string reply = smart.get_from();
        bool has_happy_response = reply.find("wonderful") != string::npos;
        run_test("Happy emotion detection", "true", has_happy_response ? "true" : "false");
    }
    // Test 5 — Because reflection
    smart.give_to("I am tired because exams are hard");
    {
        string reply = smart.get_from();
        bool reflects_reason = reply.find("real reason") != string::npos;
        run_test("Because reflection test", "true", reflects_reason ? "true" : "false");
    }
    // Test 6 — I am reflection
    smart.give_to("I am nervous");
    {
        string reply = smart.get_from();
        bool transforms = reply.find("Why are you nervous") != string::npos;
        run_test("I am reflection test", "true", transforms ? "true" : "false");
    }
    // Test 7 — Topic memory persistence
    smart.give_to("I feel stressed");
    smart.get_from(); // sets last_topic
    smart.give_to("I don't know what to do");
    {
        string reply = smart.get_from();
        bool remembers_topic = reply.find("Earlier you mentioned") != string::npos;
        run_test("Topic memory test", "true", remembers_topic ? "true" : "false");
    }
    // Test 8 — Generic response fallback
    smart.give_to("Bananas are blue");
    {
        string reply = smart.get_from();

        bool non_empty = !reply.empty();

        run_test("Generic fallback test",
                 "true",
                 non_empty ? "true" : "false");
    }
    // Summary
    cout << "====================================\n";
    cout << "Tests Passed: " << tests_passed << "\n";
    cout << "Tests Failed: " << tests_failed << "\n";
    if (tests_failed == 0)
    {
        cout << "All tests passed successfully.\n";
    }
    else
    {
        cout << "Some tests failed.\n";
    }
    cout << "====================================\n";
    return 0;
}
