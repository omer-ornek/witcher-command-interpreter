#include "ingredient.hpp"
using namespace std;

map<string, Ingredient> Ingredient::Ingredients;

int Ingredient::getIngredientAmount(string name) {
    auto it = Ingredients.find(name);
    if (it != Ingredients.end()) {
        return it->second.amount;
    }
    return 0;
}
    
void Ingredient::update_ingredient(string name, int amount) {
    auto it = Ingredients.find(name);
    if (it != Ingredients.end()) {
        it->second.amount += amount;
        if (it->second.amount == 0) {
            Ingredients.erase(it); // Remove the ingredient from map if amount is zero or less
        }
    } 
    else {
        Ingredients[name] = Ingredient(name, amount);
    }
}

bool Ingredient::is_enough(string name, int amount) {
    auto it = Ingredients.find(name);
    if (it != Ingredients.end()) {
        return it->second.amount >= amount;
    }
    return false;
}

void Ingredient::print_all_ingredients() {
    if (Ingredients.empty()) {
        cout << "None\n";
        return;
    }
    int counter = 0;
    for (const auto& ingredient : Ingredients) {
       cout << ingredient.second.amount << " " << ingredient.first; 
        if (counter != Ingredients.size() - 1) {
            cout << ", ";
        }
        else {
            cout << "\n";
        }
        counter++;
    }
}



