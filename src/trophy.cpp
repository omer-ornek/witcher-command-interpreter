#include "trophy.hpp"

map<string, Trophy> Trophy::Trophies;  // Global map to store all trophies

/**
 * @brief Returns the number of a specified trophy in the inventory.
 * 
 * @param name Name of the trophy.
 * @return Number of that trophy, or 0 if it doesn't exist.
 */
int Trophy::getTrophyNum(string name) {
    auto it = Trophies.find(name);
    if (it != Trophies.end()) {
        return it->second.amount; // Return existing amount
    }
    return 0; // Return 0 if the trophy does not exist
}

/**
 * @brief Checks if there are at least the given number of a specific trophy.
 * 
 * @param name Name of the trophy.
 * @param amount Minimum required amount.
 * @return true if enough trophies exist, false otherwise.
 */
bool Trophy::is_enough(string name, int amount) {
    auto it = Trophies.find(name);
    if (it != Trophies.end()) {
        return it->second.amount >= amount;
    }
    return false;
}

/**
 * @brief Updates the number of a specific trophy by a given amount.
 * 
 * If the trophy doesn't exist, a new one is added. 
 * If the new amount becomes 0, the trophy is removed.
 * 
 * @param name Name of the trophy.
 * @param amount Amount to add (can be negative to remove).
 */
void Trophy::update_trophy(string name, int amount) {
    auto it = Trophies.find(name);
    if (it != Trophies.end()) {
        it->second.amount += amount;
        if (it->second.amount == 0) {
            Trophies.erase(it); // Remove the trophy from map if amount is zero or less
        }
    } else {
        Trophies[name] = Trophy(name);  // Add new trophy with initial amount = 1
    }
}

/**
 * @brief Prints all trophies and their quantities in the inventory.
 * 
 * If no trophies exist, prints "None".
 * Format: "2 ghoul, 1 griffin"
 */
void Trophy::print_all_trophies() {
    if (Trophies.empty()) {
        cout << "None\n";
        return;
    }
    int counter = 0;
    for (const auto& trophy : Trophies) {
        cout << trophy.second.amount << " " << trophy.first; 
        if (counter != Trophies.size() - 1) {
            cout << ", ";
        }
        else {
            cout << "\n";
        }
        counter++;
    }
}

