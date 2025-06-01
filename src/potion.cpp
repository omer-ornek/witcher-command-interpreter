#include <iostream>
#include "potion.hpp"
#include <string>
#include <vector>
#include <set>
#include "potion.hpp"
using namespace std;

// Global map to store all potions
map<string, Potion> Potion::Potions;

/**
 * @brief Learns a new potion formula and stores it in the Potions map.
 * 
 * If the potion already exists, nothing changes.
 * Ingredients are sorted by quantity (descending), then alphabetically.
 * 
 * @param name Name of the potion.
 * @param formula Vector of ingredient pairs (amount, name).
 * @return 1 if the potion was newly learned, 0 if it already existed.
 */
int Potion::learnFormula(string name, vector<pair<int,string> >& formula) {
    auto it = Potions.find(name);
    if (it == Potions.end()) {
        Potion potion;
        potion.name = name;
        sort(formula.begin(), formula.end(), [](const auto& a, const auto& b) { // Sort by amount first, then by name
        if (a.first != b.first) return a.first > b.first; // custom lambda function to sort by amount
        else return a.second < b.second;
        });
        potion.formula = formula;
        potion.numberOfPotion = 0; // Initialize the number of potions to 0
        Potions[name] = potion; // Add new potion to the map
        return 1; // New potion added
    } 
    else {
        return 0;
    }
}

/**
 * @brief Returns the current number of potions available for a given name.
 * 
 * @param name Name of the potion.
 * @return The number of potions brewed and not yet used. Returns 0 if unknown.
 */
int Potion::getPotionNum(string name) {
    auto it = Potions.find(name);
    if (it == Potions.end()) {
        return 0; // Potion not found
    }
    return it->second.numberOfPotion; // Return the number of potions
}

/**
 * @brief Checks if all required ingredients for a potion are available.
 * 
 * @param name Name of the potion.
 * @return true if all ingredients are present in sufficient quantity, false otherwise.
 */
bool Potion::check_ingredients(string name) {
    auto it = Potions.find(name);
    const Potion& potion = it->second; // only called if potion exists so safe
    for (auto& ingredient : potion.formula) {
        if (!Ingredient::is_enough(ingredient.second, ingredient.first)) {
            return false;
        }
    }
    return true;    
}

/**
 * @brief Attempts to brew a potion if ingredients are sufficient.
 * 
 * Deducts required ingredients from the inventory if successful.
 * 
 * @param name Name of the potion.
 * @return 2 if successfully brewed, 1 if not enough ingredients, 0 if unknown potion.
 */
int Potion::brew_potion(string name) {
    auto it = Potions.find(name);
    if (it == Potions.end()) {
        return 0; // Potion formula is not known
    }

    Potion& potion = it->second;  
    if (!check_ingredients(name)) {
        return 1; // Not enough ingredients
    }

    for (const auto& ingredient : potion.formula) {
        Ingredient::update_ingredient(ingredient.second, -ingredient.first);
    }
    potion.numberOfPotion++; 
    return 2;
}

/**
 * @brief Uses a potion (if available) and decreases its count.
 * 
 * @param name Name of the potion to use.
 * @return true if the potion was used successfully, false if none available or unknown.
 */
bool Potion::use_potion(string name) {
    auto it = Potions.find(name);
    if (it == Potions.end()) {
        return false;
    }
    Potion& potion = it->second;
    if (potion.numberOfPotion > 0) {
        potion.numberOfPotion--;
        return true;
    } else {
        return false;
    }
}

/**
 * @brief Prints all potions with positive count.
 * 
 * Format: "2 Swallow, 1 Thunderbolt". If none exist, prints "None".
 */
void Potion::print_all_potions() {
    int count = 0;
    for (const auto& potion : Potions) {
        if (potion.second.numberOfPotion > 0) {
            if (count > 0) cout << ", ";
            cout << potion.second.numberOfPotion << " " << potion.first;
            count++;
        }
    }

    if (count == 0) {
        cout << "None\n";
    } else {
        cout << "\n";
    }
}

/**
 * @brief Prints the formula (ingredients) of a given potion.
 * 
 * Format: "3 Vitriol, 2 Rebis". If potion is unknown, prints a warning.
 * 
 * @param name Name of the potion.
 */
void Potion::print_formula(string name) {
    auto it = Potions.find(name);
    if (it == Potions.end()) {
        cout << "No formula for " << name << "\n";
        return;
    }
    const Potion& potion = it->second;
    int counter = 0;

    // Print each ingredient in the formula
    for (auto& ingredient : potion.formula) {
        cout << ingredient.first << " " << ingredient.second;
        if (counter != potion.formula.size() - 1) {
            cout << ", ";
        }
        else if (counter == potion.formula.size() - 1) {
            cout << "\n";
        }
        counter++;
    }
    
}



