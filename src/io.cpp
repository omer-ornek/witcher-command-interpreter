#include <iostream>
#include <string>
#include <vector>
#include "io.hpp"
#include "functions.hpp"
using namespace std;

/**
 * @brief Tokenizes a line of input into meaningful components (words, punctuation).
 * 
 * @param line The input line as a string.
 * @return A vector of tokens (words, ',', '?') extracted from the line.
 */
vector<string> io::token_line(const string& line) {
    vector<string> tokens;
    string token;
    size_t start = 0;                               
    for (size_t i = 0; i < line.length(); ++i) {  
        if (line[i] == ' ' || line[i] == ',' || line[i] == '\n' || line[i] == '?') {
            if (start < i) {
                token = line.substr(start, i - start);  // Extract token between delimiters
                tokens.push_back(token);
            }
            start = i + 1; // Move to the next potential token
        }
        if (line[i] == '\n') {
            break;
        }
        else if (line[i] == '?') {
            tokens.push_back("?");
        }
        else if (line[i] == ',') {
            tokens.push_back(",");
        }    
    }
    if (start < line.length()) {
        token = line.substr(start); // Append any remaining token at end
        tokens.push_back(token);
    }
    return tokens;       
}
 /**
 * @brief Checks if a token is entirely alphabetic.
 */
bool io::is_alphabetic(const string& token) {
    for (char c : token) {
        if (!((c >= 'A' && c <= 'Z') || (c >= 'a' && c <= 'z'))) {
            return false;
        }
    }
    return true;
}

/**
 * @brief Checks if a token is a valid positive integer.
 */
bool io::is_postivie_number(const string& token) {
    for (char c : token) {
        if (!(c >= '0' && c <= '9')) {
            return false;
        }
    }
    int number = stoi(token);
    if (number <= 0) {
        return false; // Check if the number is positive
    }
    return true;
}

/**
 * @brief Finds the index of a token in a token vector.
 */
int io::find_index(const vector<string> tokens, const string& token) {
    for (size_t i = 0; i < tokens.size(); ++i) {
        if (tokens[i] == token) {
            return i;
        }
    }
    return -1; // Not found
}

/**
 * @brief Locates the character index in the line just after a given token.
 */
int io::locate_potion_in_line(const string& line, const string& token) {
    size_t pos = line.find(token);
    if (pos == string::npos) {
        return -1; // Not found
    }
    pos += token.length();
    while (line[pos] == ' ') { // Skip trailing spaces
        pos++;
    }
    return pos; // Return the position after the token
}

/**
 * @brief Validates a token range to represent a correct ingredient list.
 */
bool io::check_ingredient(const vector<string> tokens, int start, int end) {
    if (start > end) return false; // Invalid range
    int range = end - start + 1;   
    if (range % 3  != 2) {  // quan name comma triplet form except the last one so it must be 3k + 2 
        return false;
    } 
    for (int i = 0; i < range; i++) {
        if (i %3 == 0) { // quantity
            if (!is_postivie_number(tokens[start + i])) {
                return false;
            }
        } else if (i % 3 == 1) { // name
            if (!is_alphabetic(tokens[start + i])) {
                return false;
            }
        } else { // comma
            if (tokens[start + i] != ",") {
                return false;
            }
        }
    }
    return true;
}

/**
 * @brief Validates if a series of tokens represent a correctly formatted potion name.
 */
// Start: index of the first name of the potion
// End: index of the last name of the potion before "potion" key word
bool io::check_potion_name(const string& line, const vector<string> tokens, int start, int end) {
    if (start > end) return false; // Invalid range
    int index = locate_potion_in_line(line, tokens[start-1]); // locates the potion from the keyword before itself
    //Geralt brews   potion_name   (start-1) gives brews and locate_potion_in_line locates the potion from brews.
    for (int i = start; i < end; i++) {
        if (!is_alphabetic(tokens[i])) return false; // check if the token is alphabetic
        index += tokens[i].length(); // move the index to the next token
        if (line[index] == ' ' && line[index+1] == ' ') return false; // return if 2 space is detected
        index += 1; // skip the space
    }
    if (!is_alphabetic(tokens[end])) return false; // check if the last token is alphabetic
    return true; // return true if all tokens are alphabetic
}

/**
 * @brief Main command interpreter that parses and dispatches an input line.
 */
int io::execute_line(const string& line) {
    vector<string> tokens = token_line(line);
    int n = tokens.size();    
    if (n < 3) return -1; // Invalid line at least 3 tokens are required
    if (tokens[0] == "Geralt") {
        if (tokens[1] == "loots") {
            if (!io::check_ingredient(tokens, 2, n-1)) return -1; // Invalid line
            functions::loot(2, n-1, tokens); // loot function
            return 0;
        }
        else if (tokens[1] == "brews") {
            if (!check_potion_name(line, tokens, 2, n-1)) return -1; // Invalid line n-1 is the last token
            functions::brew(2, n-1, tokens); // brew function
            return 0;
        }
        else if (tokens[1] == "learns") {   // Geralt learns x potion consist of 3 bla
            if (n < 8) return -1; // Invalid line at least 8 tokens are required
            if (find_index(tokens,"consists") != -1) {
                int potion_end = io::find_index(tokens, "consists") - 1; // potion name ends before consists
                if (tokens[potion_end+2] != "of") return -1; // bla potion consists of
                if (tokens[potion_end] != "potion") return -1; // this word must be potion 
                if (potion_end < 3) return -1; // potion name must be at least 1 word
                if (n < potion_end + 1 + 4) return -1; // // must be at least 4:  potion consists of 1 vitriol
                if (!check_potion_name(line, tokens, 2, potion_end - 1)) return -1; // -1 for potion key word
                if (!check_ingredient(tokens,potion_end + 3, n-1)) return -1; // +3 to skip potion consists of
                functions::learn_formula(2, potion_end - 1, potion_end + 3, n-1, tokens); // learn_formula function 
                return 0; // return 0 if the function is executed successfully
            }
            else if (find_index(tokens,"is") != -1) {
                int type_index = find_index(tokens, "is") - 1; // type name (potion or sign) ends before is
                if (n != type_index + 1+ 4) return -1; // exactly 4 tokens are required is effective against bla
                if (tokens[type_index+2] != "effective") return -1; 
                if (tokens[type_index+3] != "against") return -1; 
                if (!is_alphabetic(tokens[n-1])) return -1; // monster name must be alphabetic
                if (tokens[type_index] == "sign") {
                    if (n != 8 ) return -1; // Invalid line exactly 8 tokens are required
                    if (type_index != 3) return -1; // sign can not be more than one word
                    if (!is_alphabetic(tokens[2])) return -1; // sign name must be alphabetic
                    functions::learn_effective_sign(2,7,tokens); // learn_effective_sign function
                    return 0; // return 0 if the function is executed successfully
                }
                else if (tokens[type_index] == "potion") {
                    if (type_index < 3) return -1; // potion name must be at least 1 word
                    if (check_potion_name(line, tokens, 2, type_index-1) == 0) return -1;
                    functions::learn_effective_potion(2,type_index-1, n-1, tokens); // learn_effective_potion function
                    return 0; // return 0 if the function is executed successfully
                }
                else return -1; // Invalid line
            }
            else return -1; // Invalid line
        }
        else if (tokens[1] == "trades") {
            int end = find_index(tokens, "trophy") -1;
            if (end < 3) return -1; // trophy list must be at least length of 2 or if not found end is -1 checks both
            if (n < end + 4 + 1) return -1; // must be at least 4: trophy for ingredient list
            if (tokens[end+2] != "for") return -1; // bla trophy for 3 vitriol
            if (!check_ingredient(tokens,2,end)) return -1; // control the trophy list
            if (!check_ingredient(tokens,end + 3, n - 1) ) return -1; // control the ingredient list
            functions::trade(2,end, end + 3, n-1, tokens); // trade function
            return 0; // return 0 if the function is executed successfully
        }
        else if (tokens[1] == "encounters") {
            if (tokens[2] == "a") {
                if (n != 4) return -1; // must be precisely 4 tokens
                if (!is_alphabetic(tokens[3])) return -1;
                functions::encounter(3,tokens); // encounter function
                return 0; // return 0 if the function is executed successfully
            }
            else return -1; // Invalid line
        }
        else return -1; // Invalid line
    }
    else if (tokens[0] == "Total") {
        if (tokens[n-1] != "?") return -1; //must and with a qm
        if (tokens[1] == "potion") {
            if (n == 3) { // total potion ?
                functions::print_total_potion(); 
                return 0; // return 0 if the function is executed successfully
            }
            else {
                if (!io::check_potion_name(line,tokens,2,n-2)) return -1;
                functions::print_specific_potion(2,n-2,tokens); // print_specific_potion function
                return 0; // return 0 if the function is executed successfully
            }
        }
        else if (tokens[1] == "trophy") {
            if (n == 3) { // total trophy ?
                functions::print_total_trophy(); 
                return 0; // return 0 if the function is executed successfully
            }
            else if (n == 4) { // total trophy bla ?
                if (!io::is_alphabetic(tokens[2])) return -1; // trophy name must be alphabetic
                functions::print_specific_trophy(2,tokens); // print_specific_trophy function
                return 0; // return 0 if the function is executed successfully
            }
            else return -1; // Trophy name must be one word
        }
        else if (tokens[1] == "ingredient") {
            if (n == 3) { // total ingredient ?
                functions::print_total_ingredient();
                return 0; // return 0 if the function is executed successfully
            }
            else if (n == 4) { // total ingredient bla ?
                if (!io::is_alphabetic(tokens[2])) return -1; // ingredient name must be alphabetic
                functions::print_specific_ingredient(2,tokens); 
                return 0; // return 0 if the function is executed successfully
            }
            else return -1; // ingredient name must be one word
        }
        else return -1; // Invalid line
    }
    else if (tokens[0] == "What") {
        if (tokens[1] == "is") {
            if (tokens[n-1] != "?") return -1; // must end with a qm
            if (tokens[2] == "in") {
                if (n < 5) return -1; // Invalid line min 5 tokens are required what is in bla ?
                if (!io::check_potion_name(line, tokens, 3, n-2)) return -1; // Potion name is not valid
                functions::what_is_in(3, n-2, tokens);
                return 0; // return 0 if the function is executed successfully
            }
            else if (tokens[2] == "effective") {
                if (n != 6 ) return -1; // Exactly 6 tokens are required what is effective against bla ?
                if (tokens[3] != "against") return -1; // Invalid line
                if (!io::is_alphabetic(tokens[4])) return -1; // Monster name must be alphabetic
                functions::what_is_effective(4, tokens); // what_is_effective function
                return 0; // return 0 if the function is executed successfully
            }
            else return -1; // Invalid line
        } 
        else return -1; // Invalid line
    }
    else return -1; // Invalid line 
}
