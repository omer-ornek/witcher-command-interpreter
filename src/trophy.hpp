#include <map>
#include <string>
#include <stdlib.h>
#include <iostream>
using namespace std;

class Trophy {
public:
    static map<string, Trophy> Trophies;
    string name;
    int amount;

    Trophy() = default; // Default constructor
    Trophy(string name) : name(name), amount(1) {} // Constructor with parameters
    
    /* 
        * Function: getTrophyNum
        * --------------------
        * This function returns the amount of a specified trophy in the inventory.
        * If the trophy does not exist, it returns 0.
        * @param name: The name of the trophy.
        * @return: The amount of the trophy in the inventory.
        */
    static int getTrophyNum(string name); 
    /* 
        * Function: earn_trophy
        * --------------------
        * This function adds a trophy to the inventory. Will be called when Geralt wins against a monster.
        * If the trophy already exists, it increases the amount by 1.
        * If the amount is 0 it removes the trophy from the inventory.
        * @param name: The name of the trophy.
        */
    static void update_trophy(string name, int amount = 1); 

    /* 
        * Function: is_enough
        * --------------------
        * This function checks if there is enough of a specified trophy in the inventory.
        * @param name: The name of the trophy.
        * @param amount: The amount of the trophy to check.
        * @return: true if there is enough of the trophy, false otherwise.
        */
    static bool is_enough(string name, int amount);

    /* 
        * Function: print_trophy
        * --------------------
        * This function prints the amount of a specified trophy in the inventory.
        * @param name: The name of the trophy.
        */
    static void print_all_trophies();

};