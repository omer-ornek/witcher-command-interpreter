#include <iostream>
#include <string>
#include <vector>
#include "io.hpp"

using namespace std;

/**
 * @brief Entry point for the interpreter program.
 *
 * Continuously reads user input line-by-line and delegates command parsing and execution
 * to the `io::execute_line` function. The loop continues until the user inputs "Exit" or EOF is encountered.
 * 
 * @return int Returns 0 upon successful termination.
 */
int main() {
    std::string line;
    size_t index = 0;

    while (true) {
        cout << ">> ";
        flush(cout);  // Ensure all buffered output is written before prompting input 
                
        getline(cin, line);

        if (cin.eof() || line == "Exit")
            break;
        
        // Try to execute the line using our parser
        int result = io::execute_line(line); 

        // If execution fails, print INVALID
        if (result == -1) {
            std::cout << "INVALID\n";
        }
    }
    return 0;
}
