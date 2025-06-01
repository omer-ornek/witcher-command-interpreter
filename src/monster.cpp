#include "monster.hpp"

map<string, Monster> Monster::Monsters;

/**
 * @brief Handles the encounter with a monster and attempts to defeat it using known effective items.
 * 
 * This function checks whether Geralt has an effective potion or sign for the monster.
 * If an effective potion is used or there are known effective signs, Geralt wins.
 *
 * @param name Name of the monster to encounter.
 * @return true if Geralt wins the encounter, false otherwise.
 */
bool Monster::encounter_monster(const string& name) {
    auto it = Monsters.find(name);
    bool won = false;

    // If monster is not known, return false
    if (it == Monsters.end()) {
        return won;
    }
    auto& monster = it->second;

    // Try using each effective potion
    for (const auto& potion : monster.effective_potions) {
        if (Potion::use_potion(potion)) {
            won = true;
        }
    }

    // If any effective sign exists, it's a win
    if (!monster.effective_signs.empty()) {
        won = true;
    }
    return won;
}

/**
 * @brief Adds a new monster to the registry if not already present.
 * 
 * @param name Name of the monster.
 * @return true if the monster was added, false if it already existed.
 */
bool Monster::add_monster(const string& name) {
    auto it = Monsters.find(name);
    if (it != Monsters.end()) {
        return false;
    }
    Monsters[name] = Monster();
    Monsters[name].name = name;
    return true;
}

/**
 * @brief Teaches a sign's effectiveness against a monster.
 * 
 * Adds the sign to the monster's set of effective signs.
 *
 * @param monster_name Name of the monster.
 * @param sign_name Name of the sign.
 * @return int:
 * - 0 if the sign was already known,
 * - 1 if the sign was added but not the first effective method,
 * - 2 if it is the first effective item added to the monster.
 */
int Monster::learn_sign(const string& monster_name , const string& sign_name) {
    add_monster(monster_name); // Ensure monster exists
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

/**
 * @brief Teaches a potion's effectiveness against a monster.
 * 
 * Adds the potion to the monster's set of effective potions.
 *
 * @param monster_name Name of the monster.
 * @param potion_name Name of the potion.
 * @return int:
 * - 0 if the potion was already known,
 * - 1 if the potion was added but not the first effective method,
 * - 2 if it is the first effective item added to the monster.
 */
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

/**
 * @brief Prints all effective signs and potions known for a given monster.
 * 
 * The output is sorted lexicographically and comma-separated.
 * If nothing is known about the monster, prints a warning message.
 *
 * @param name Name of the monster.
 */
void Monster::print_effective(string name) {
    auto it = Monsters.find(name);

    // No knowledge about the monster
    if (it == Monsters.end()) {
        cout << "No knowledge of " << name << '\n';
        return;
    }
    Monster& monster = it->second;
    
    // Use two iterators to merge sets lexicographically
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