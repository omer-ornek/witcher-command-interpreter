#include <map>
#include <string>
#include <stdlib.h>
#include <iostream>
using namespace std;

/**
 * @class Trophy
 * @brief Manages trophy items obtained from defeating monsters.
 * 
 * Each trophy has a name and an amount. The class provides static methods
 * to manage and query the trophy inventory globally.
 */
class Trophy {
public:
    static map<string, Trophy> Trophies; ///< Static map holding all trophies by name
    string name;
    int amount;

    Trophy() = default; // Default constructor

    /**
     * @brief Constructs a new Trophy with a given name and sets amount to 1.
     * @param name The name of the trophy.
     */
    Trophy(string name) : name(name), amount(1) {}
    
     /**
     * @brief Returns the amount of a specified trophy in the inventory.
     * @param name The name of the trophy.
     * @return The amount of the trophy if it exists, otherwise 0.
     */
    static int getTrophyNum(string name); 
    
    /**
     * @brief Adds or removes a trophy from the inventory.
     * 
     * If the trophy already exists, its count is increased by `amount`.
     * If the new amount becomes 0, the trophy is removed from the map.
     * @param name The name of the trophy.
     * @param amount The amount to add (or subtract if negative). Default is 1.
     */
    static void update_trophy(string name, int amount = 1); 

    /**
     * @brief Checks if there is enough of a specified trophy.
     * @param name The name of the trophy.
     * @param amount The required minimum quantity.
     * @return true if the current amount is greater than or equal to the requested amount.
     */
    static bool is_enough(string name, int amount);

    /**
     * @brief Prints all trophies and their quantities in the inventory.
     * 
     * If there are no trophies, it prints "None".
     */
    static void print_all_trophies();

};