#pragma once
#include <string>
#include <map>
#include <iostream>
using namespace std;

/**
 * @class Ingredient
 * @brief Represents a single type of ingredient and manages the global inventory of all ingredients.
 * 
 * Each ingredient has a name and an amount. The class provides static functions
 * for interacting with the shared `Ingredients` map, which acts as Geralt’s alchemical inventory.
 */
class Ingredient {
public:
    static map<string, Ingredient> Ingredients;
    string name;
    int amount;


    Ingredient() = default; // Default constructor

    /**
     * @brief Constructs an Ingredient with a given name and initial amount.
     * @param name Name of the ingredient.
     * @param amount Initial quantity (default is 0).
     */
    Ingredient(string name, int amount = 0) : name(name), amount(amount) {} // Constructor with parameters
    
    /**
     * @brief Retrieves the current quantity of a specific ingredient.
     * 
     * @param name The name of the ingredient to check.
     * @return The quantity in inventory; returns 0 if the ingredient is not present.
     */
    static int getIngredientAmount(string name);
    
    /**
     * @brief Updates the quantity of a specific ingredient.
     * 
     * Adds or subtracts from the amount of the ingredient. Creates a new ingredient
     * if it doesn't exist. Removes the ingredient from the map if its quantity becomes 0.
     * 
     * @param name The name of the ingredient to update.
     * @param amount The amount to add (can be negative).
     */
    static void update_ingredient(string name, int amount);

    /**
     * @brief Checks whether a sufficient amount of an ingredient exists in the inventory.
     * 
     * @param name The name of the ingredient to check.
     * @param amount The required quantity.
     * @return true if the amount is available, false otherwise.
     */
    static bool is_enough(string name, int amount);

     /**
     * @brief Prints all ingredients and their amounts to standard output.
     * 
     * Prints “None” if the inventory is empty.
     */
    static void print_all_ingredients();
   
};
