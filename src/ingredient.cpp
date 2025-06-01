#include "ingredient.hpp"
using namespace std;

// Static container that holds all Ingredient instances mapped by name
map<string, Ingredient> Ingredient::Ingredients;

/**
 * @brief Retrieves the amount of a specific ingredient from the inventory.
 * 
 * @param name The name of the ingredient.
 * @return The quantity of the ingredient. Returns 0 if the ingredient is not found.
 */
int Ingredient::getIngredientAmount(string name) {
    auto it = Ingredients.find(name); // Try to find the ingredient in the map
    if (it != Ingredients.end()) {
        return it->second.amount;  // Return the stored amount if found
    }
    return 0;
}
    
/**
 * @brief Updates the amount of an ingredient in the inventory.
 * 
 * Adds the given amount to the existing value or creates a new entry if it doesn't exist.
 * If the amount becomes zero, the ingredient is removed.
 * 
 * @param name The name of the ingredient to update.
 * @param amount The amount to add (can be negative).
 */
void Ingredient::update_ingredient(string name, int amount) {
    auto it = Ingredients.find(name); // Check if the ingredient already exists
    if (it != Ingredients.end()) {
        it->second.amount += amount; // Update the amount
        if (it->second.amount == 0) {
            Ingredients.erase(it); // Remove the ingredient from map if amount is zero or less
        }
    } 
    else {
        // Create new ingredient entry if it doesn’t exist
        Ingredients[name] = Ingredient(name, amount);
    }
}

/**
 * @brief Checks if the specified amount of an ingredient is available.
 * 
 * @param name The name of the ingredient to check.
 * @param amount The required amount.
 * @return True if available in sufficient quantity, false otherwise.
 */
bool Ingredient::is_enough(string name, int amount) {
    auto it = Ingredients.find(name); // Look for the ingredient in the map
    if (it != Ingredients.end()) {
        return it->second.amount >= amount; // Check if there’s enough quantity
    }
    return false;
}

/**
 * @brief Prints all ingredients and their quantities.
 * 
 * Prints “None” if the inventory is empty. Otherwise, lists all ingredients with quantities.
 */
void Ingredient::print_all_ingredients() {
    if (Ingredients.empty()) {
        cout << "None\n"; // Empty inventory message
        return;
    }
    int counter = 0;
    for (const auto& ingredient : Ingredients) {
       cout << ingredient.second.amount << " " << ingredient.first; 
       
        // Print commas between ingredients, avoid trailing comma
       if (counter != Ingredients.size() - 1) {
            cout << ", ";
        }
        else {
            cout << "\n";
        }
        counter++;
    }
}



