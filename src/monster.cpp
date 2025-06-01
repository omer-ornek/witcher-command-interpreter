#include "monster.hpp"

map<string, Monster> Monster::Monsters;

bool Monster::encounter_monster(const string& name) {
    auto it = Monsters.find(name);
    bool won = false;
    if (it == Monsters.end()) {
        return won;
    }
    auto& monster = it->second;
    for (const auto& potion : monster.effective_potions) {
        if (Potion::use_potion(potion)) {
            won = true;
        }
    }
    if (!monster.effective_signs.empty()) {
        won = true;
    }
    return won;
}

bool Monster::add_monster(const string& name) {
    auto it = Monsters.find(name);
    if (it != Monsters.end()) {
        return false;
    }
    Monsters[name] = Monster();
    Monsters[name].name = name;
    return true;
}

int Monster::learn_sign(const string& monster_name , const string& sign_name) {
    add_monster(monster_name);
    auto& monster = Monsters[monster_name];

    auto result = monster.effective_signs.insert(sign_name);
    if (!result.second) {
        return 0;  // Already known
    }

    // Just added this sign, now check if *before this*, monster had anything
    if (monster.effective_signs.size() + monster.effective_potions.size() == 1) {
        return 2;  // This is the first effective thing learned
    }

    return 1;  // Learned successfully, and already knew at least one thing
}

int Monster::learn_potion(const string& monster_name , const string& potion_name) {
    add_monster(monster_name);
    auto& monster = Monsters[monster_name];

    auto result = monster.effective_potions.insert(potion_name);
    if (!result.second) {
        return 0;  // Already known
    }

    if (monster.effective_signs.size() + monster.effective_potions.size() == 1) {
        return 2;  // First known effective item
    }

    return 1;  // Added and already had some effective knowledge
}

void Monster::print_effective(string name) {
    auto it = Monsters.find(name);
    if (it == Monsters.end()) {
        cout << "No knowledge of " << name << '\n';
        return;
    }
    Monster& monster = it->second;
    auto it1 = monster.effective_signs.begin();
    auto it2 = monster.effective_potions.begin();

    vector<string> merged;
    while (it1 != monster.effective_signs.end() && it2 != monster.effective_potions.end()) {
        if (*it1 < *it2) {
            merged.push_back(*it1++);
        } else if (*it2 < *it1) {
            merged.push_back(*it2++);
        } else {
            // Equal:  push both
            merged.push_back(*it1);
            merged.push_back(*it2);
            ++it1;
            ++it2;
        }
    }

    // Add remaining elements
    while (it1 != monster.effective_signs.end()) merged.push_back(*it1++);
    while (it2 != monster.effective_potions.end()) merged.push_back(*it2++);

    if (merged.empty()) {
        cout << "No effective potions or signs\n";
        return;
    }

    for (size_t i = 0; i < merged.size(); ++i) {
        cout << merged[i];
        if (i + 1 < merged.size()) cout << ", ";
    }
    cout << '\n';
}