#pragma once
#include <string>
#include <map>
#include <vector>
#include <iostream>
#include <algorithm>
#include "ingredient.hpp"
using namespace std;

class Potion {
public:
    static map<string, Potion> Potions; // only potions whose formulas are learned are stored in this map
    string name;
    vector<pair<int,string> > formula;
    int numberOfPotion;
    Potion() = default; // Default constructor

    /* 
        * Function: learnFormula
        * --------------------
        * This function learns a new potion formula and adds it to the Potions map.
        * Formula is stored sorted by amount first, then by name.
        * @param name: The name of the potion.
        * @return: 1 if the potion was added successfully, 0 if it already exists.
    */
    static int learnFormula(string name, vector<pair<int,string> >& formula);

    /* 
        * Function: getPotionNum
        * --------------------
        * This function returns the number of a specified potion in the inventory.
        * @param name: The name of the potion.
        * @return: The number of the potion in the inventory.
        * If the potion does not exist, it returns 0.
    */
    static int getPotionNum(string name);

    /* 
        * Function: check_ingredients
        * --------------------
        * This function checks if there are enough ingredients to brew a potion.
        * @return: true if there are enough ingredients, false otherwise.
        * @param name: The name of the potion to check.
    */
    static bool check_ingredients(string name);

    /* 
        * Function: brew_potion
        * --------------------
        * This function brews a potion if there are enough ingredients and the formula is known.
        * @param name: The name of the potion to brew.
        * @return: 0 if the potion formula is not known, 1 if there are not enough ingredients, 2 if the potion was brewed successfully.
    */
    static int brew_potion(string name);

    /* 
        * Function: use_potion
        * --------------------
        * This function uses a potion if there is at least one in the inventory.
        * @param name: The name of the potion to use.
        * @return: true if the potion was used successfully, false otherwise.
    */
    static bool use_potion(string name);

    /* 
        * Function: print_all_potions
        * --------------------
        * This function prints all the potions in the inventory.
        * If there are no potions, it prints "None".    
    */
    static void print_all_potions();

    /* 
        * Function: print_formula
        * --------------------
        * This function prints the formula of a potion.
        * If the formula is not known, it prints "No formula for potion_name".
        * @param name: The name of the potion to print the formula for.
    */
    static void print_formula(string name);

};