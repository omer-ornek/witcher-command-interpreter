#include "trophy.hpp"

map<string, Trophy> Trophy::Trophies;

int Trophy::getTrophyNum(string name) {
    auto it = Trophies.find(name);
    if (it != Trophies.end()) {
        return it->second.amount;
    }
    return 0; // Return 0 if the trophy does not exist
}

bool Trophy::is_enough(string name, int amount) {
    auto it = Trophies.find(name);
    if (it != Trophies.end()) {
        return it->second.amount >= amount;
    }
    return false;
}

void Trophy::update_trophy(string name, int amount) {
    auto it = Trophies.find(name);
    if (it != Trophies.end()) {
        it->second.amount += amount;
        if (it->second.amount == 0) {
            Trophies.erase(it); // Remove the trophy from map if amount is zero or less
        }
    } else {
        Trophies[name] = Trophy(name);
    }
}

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

