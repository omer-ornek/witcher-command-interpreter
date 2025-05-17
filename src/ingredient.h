#pragma once
#include <string>
#include <map>
#include <iostream>
using namespace std;

class Ingredient {
public:
    static map<string, Ingredient> Ingredients;
    string name;
    int amount;


    Ingredient() = default; // Default constructor
    Ingredient(string name, int amount = 0) : name(name), amount(amount) {} // Constructor with parameters
    
    /* 
        * Function: getIngredientNum
        * --------------------
        * This function returns the number of a specified ingredient in the inventory.
        * @param name: The name of the ingredient.
        * @return: The number of the ingredient in the inventory.
        * If the ingredient does not exist, it returns 0.
    */
    static int getIngredientAmount(string name);
    
    /* 
        * Function: update_ingredient
        * --------------------
        * This function adds or a specified amount of an ingredient to the inventory.
        * If the ingredient does not exist, it creates a new entry.
        * If the amount is 0 it removes the ingredient from the inventory.
        * @param name: The name of the ingredient.
        * @param amount: The amount of the ingredient to be added or removed.
        */
    static void update_ingredient(string name, int amount);

    /* 
        * Function: is_enough
        * --------------------
        * This function checks if there is enough of a specified ingredient in the inventory.
        * @param name: The name of the ingredient.
        * @param amount: The amount of the ingredient to check.
        * @return: true if there is enough of the ingredient, false otherwise.
        */
    static bool is_enough(string name, int amount);

     /* 
        * Function: print_ingredient
        * --------------------
        * This function prints the amount of a specified ingredient in the inventory.
        * @param name: The name of the ingredient.
        */
    static void print_all_ingredients();
   
};
