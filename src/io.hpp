#include <iostream>
#include <string>
#include <vector>
using namespace std;

/**
 * @class io
 * @brief Provides utility functions for tokenizing input lines and validating command structure.
 * 
 * The io class is responsible for parsing user input strings and validating the format of various elements
 * such as potion names, ingredient lists, and complete commands.
 */
class io {
public:
     /**
     * @brief Tokenizes a line of text into discrete tokens (words, ',', '?', etc.).
     * 
     * Tokens are split by spaces, commas, newlines, and question marks. This function is designed to prepare
     * a user's input for command parsing.
     * 
     * @param line The raw input line to be tokenized.
     * @return A vector of strings representing individual tokens.
     */
    static vector<string> token_line(const string& line);

    /**
     * @brief Checks whether a given token is made up entirely of alphabetic characters (A-Z or a-z).
     * 
     * @param token The string to be checked.
     * @return true if the token contains only alphabetic characters; false otherwise.
     */
    static bool is_alphabetic(const string& token);

     /**
     * @brief Determines if a token is a positive integer.
     * 
     * This function returns true only if the token contains digits and represents a positive number (> 0).
     * 
     * @param token The string token to validate.
     * @return true if the token is a valid positive number; false otherwise.
     */
    static bool is_postivie_number(const string& token);

    /**
     * @brief Finds the index of the first occurrence of a given token in a vector.
     * 
     * @param tokens The vector to search in.
     * @param token The token to locate.
     * @return The index of the token if found; -1 otherwise.
     */
    static int find_index(const vector<string> tokens, const string& token);

    /**
     * @brief Finds the position in the line just after a given keyword.
     * 
     * Useful for determining alignment and spacing of potion names relative to keywords.
     * 
     * @param line The input line to search.
     * @param token The keyword to find.
     * @return The character index in the string right after the keyword; -1 if not found.
     */
    static int locate_potion_in_line(const string& line, const string& token);

    /**
     * @brief Validates whether a range of tokens represents a valid ingredient list.
     * 
     * The expected form is: quantity name , quantity name , ... , quantity name (no comma after last one).
     * Quantities must be positive numbers, and names must be alphabetic.
     * 
     * @param tokens The token list to check.
     * @param start The starting index of the ingredient list.
     * @param end The ending index of the ingredient list.
     * @return true if the format is valid; false otherwise.
     */
    static bool check_ingredient(const vector<string> tokens, int start, int end);

    /**
     * @brief Validates a sequence of tokens as a properly formatted potion name.
     * 
     * Rules:
     * - All words in the potion name must be alphabetic.
     * - In the raw input line, there should be exactly one space between words.
     * - Tokens must be contiguous.
     * 
     * @param line The original input line.
     * @param tokens The tokenized form of the line.
     * @param start The index of the first token of the potion name.
     * @param end The index of the last token of the potion name.
     * @return true if the potion name is valid; false otherwise.
     */
    static bool check_potion_name(const string& line, const vector<string> tokens, int start, int end);

   /**
     * @brief Parses and executes a full line of input based on predefined command patterns.
     * 
     * Supported commands include "Geralt loots", "Geralt brews", "Geralt learns", "Geralt trades", etc.
     * Returns -1 on invalid input or failed parsing; 0 on successful interpretation and dispatch.
     * 
     * @param line The full input line.
     * @return int 0 on success, -1 on failure.
     */
    static int execute_line(const string& line);

};