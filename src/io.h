#include <iostream>
#include <string>
#include <vector>
using namespace std;
class io {
public:
    /*
        * Function: token_line
        Tokenizes a line of text into words based on spaces, commas, and newlines.
        The tokens are separated by spaces, commas, newlines, or question marks.
        @param line: The line to be tokenized.
        @return: A vector of strings, each representing a token.
    */
    static vector<string> token_line(const string& line);

    /* 
        * Function: is_alphabetic
        Checks if a given token contains only alphabetic characters (A-Z, a-z).
        @param token: The token to be checked.
        @return: true if the token is alphabetic, false otherwise.
    */
    static bool is_alphabetic(const string& token);

    /*
        * Function: is_postivie_number
        Checks if a given token is a positive number.
        @param token: The token to be checked.
        @return: true if the token is a positive number, false otherwise.
    */
    static bool is_postivie_number(const string& token);

    /*
        * Function: find_index
        Finds the index of a specific token in a vector of tokens.
        @param tokens: The vector of tokens to search in.
        @param token: The token to find.
        @return: The index of the token in the vector, or -1 if not found.
    */
    static int find_index(const vector<string> tokens, const string& token);

    /*
        * Function: locate_potion_in_line
        Locates the position of a specific token in a line of text.
        @param line: The line to search in.
        @param token: The token to find.
        @return: The index of the token in the line, or -1 if not found.
    */
    static int locate_potion_in_line(const string& line, const string& token);

    /*
        * Function: check_ingredient
        Checks if the given sublist of tokens are in the form of (quantity name) seperated by commas
        where quantity is a positive number and name is alphabetic.
        @param tokens: The vector of tokens to check.
        @param start: The starting index for the check.
        @param end: The ending index for the check.
        @return: true if the token is a valid ingredient, false otherwise.
    */
    static bool check_ingredient(const vector<string> tokens, int start, int end);

    /*
        * Function: check_potion_name
        *
        * Checks whether a sequence of tokens in the input line forms a valid potion name.
        * A valid potion name:
        *   - Consists only of alphabetic words (A–Z, a–z)
        *   - Allows exactly one space between each word in the original input line
        *
        @param line: The line to check.
        @param tokens: The vector of tokens to check.
        @param start: The starting index for the check.
        @param end: The ending index for the check.
        @return: true if the token is a valid potion name, false otherwise.
    */
    static bool check_potion_name(const string& line, const vector<string> tokens, int start, int end);

    /*
        * Function: execute_line
        ---------------------------------------------------------
        Executes a command line by parsing it and performing the appropriate action.
        @param line: The line to be executed
        @return: 0 if the command was executed successfully, -1 if there was an error.
    */
    static int execute_line(const string& line);

};