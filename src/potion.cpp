#include <iostream>
#include "potion.hpp"
#include <string>
#include <vector>
#include <set>
#include "potion.hpp"
using namespace std;

map<string, Potion> Potion::Potions;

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

int Potion::getPotionNum(string name) {
    auto it = Potions.find(name);
    if (it == Potions.end()) {
        return 0; // Potion not found
    }
    return it->second.numberOfPotion; // Return the number of potions
}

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

void Potion::print_formula(string name) {
    auto it = Potions.find(name);
    if (it == Potions.end()) {
        cout << "No formula for " << name << "\n";
        return;
    }
    const Potion& potion = it->second;
    int counter = 0;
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



