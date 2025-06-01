#pragma once
#include <string>
#include <map>
#include <vector>
#include <iostream>
#include <algorithm>
#include "ingredient.hpp"
using namespace std;

/**
 * @class Potion
 * @brief Represents a potion in the Witcher Tracker system.
 * 
 * Each potion has a name, a formula (list of ingredients with quantities),
 * and a count representing how many of that potion Geralt currently has.
 * 
 * Static methods manage the potion inventory globally via a shared Potions map.
 */
class Potion {
public:
    static map<string, Potion> Potions; ///< Global map storing all known potions by name
    string name;
    vector<pair<int,string> > formula;
    int numberOfPotion;
    Potion() = default; // Default constructor

    /**
     * @brief Learns a new potion formula and adds it to the global Potions map.
     * 
     * The formula is sorted by descending amount, then alphabetically by name.
     * 
     * @param name Name of the potion to learn.
     * @param formula Vector of ingredients required to brew this potion.
     * @return 1 if successfully learned, 0 if already exists.
     */
    static int learnFormula(string name, vector<pair<int,string> >& formula);

    /**
     * @brief Gets the number of brewed potions for a given name.
     * 
     * @param name Name of the potion.
     * @return The number of available potions. Returns 0 if potion is unknown.
     */
    static int getPotionNum(string name);

    /**
     * @brief Checks if the inventory has enough ingredients to brew the potion.
     * 
     * @param name Name of the potion to check.
     * @return true if all ingredients are available, false otherwise.
     */
    static bool check_ingredients(string name);

    /**
     * @brief Attempts to brew a potion.
     * 
     * Deducts required ingredients if available.
     * 
     * @param name Name of the potion.
     * @return 0 if unknown, 1 if not enough ingredients, 2 if brewed successfully.
     */
    static int brew_potion(string name);

    /**
     * @brief Uses a brewed potion, reducing its count by one.
     * 
     * @param name Name of the potion.
     * @return true if used successfully, false if none available.
     */
    static bool use_potion(string name);

    /**
     * @brief Prints all available potions and their counts.
     * 
     * Output format: "2 Swallow, 1 Thunderbolt", or "None" if empty.
     */
    static void print_all_potions();

    /**
     * @brief Prints the brewing formula of a specified potion.
     * 
     * Output format: "3 Vitriol, 2 Rebis". If unknown, shows "No formula for ...".
     * 
     * @param name Name of the potion to describe.
     */
    static void print_formula(string name);

};