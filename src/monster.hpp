#include <iostream>
#include <string>
#include <vector>
#include <map> 
#include <set>
#include "potion.hpp"
using namespace std;

/**
 * @class Monster
 * @brief Represents a monster in the Witcher world.
 * 
 * Each monster has a name and a set of effective potions and signs that can be used to defeat it.
 * The class provides functionality to learn about monsters, register their weaknesses, and handle encounters.
 */
class Monster {

    public:
    static map<string, Monster> Monsters; ///< Global registry of all monsters
    string name;
    set<string> effective_signs;
    set<string> effective_potions;
    Monster() = default; 

    /**
     * @brief Attempts to encounter the specified monster using known effective potions or signs.
     * 
     * Potions are consumed if available and known to be effective.
     * A monster can be defeated either by an effective potion or by knowing effective signs.
     * 
     * @param name Name of the monster to encounter.
     * @return true if the encounter is successful (monster can be defeated), false otherwise.
     */
    static bool encounter_monster(const string& name);

    /**
     * @brief Registers a new monster into the global map if it doesn't already exist.
     * 
     * @param name Name of the monster to add.
     * @return true if the monster was newly added, false if it already existed.
     */
    static bool add_monster(const string& name);

    /**
     * @brief Records a sign that is effective against a given monster.
     * 
     * If this is the first known effective method (potion or sign), returns 2.
     * If added successfully but others were already known, returns 1.
     * If already known, returns 0.
     * 
     * @param monster_name Name of the monster.
     * @param sign_name Name of the effective sign.
     * @return int Status code (0 = already known, 1 = added but not first, 2 = first known method).
     */
    static int learn_sign(const string& monster_name , const string& sign_name);

    /**
     * @brief Records a potion that is effective against a given monster.
     * 
     * If this is the first known effective method (potion or sign), returns 2.
     * If added successfully but others were already known, returns 1.
     * If already known, returns 0.
     * 
     * @param monster_name Name of the monster.
     * @param potion_name Name of the effective potion.
     * @return int Status code (0 = already known, 1 = added but not first, 2 = first known method).
     */
    static int learn_potion(const string& monster_name , const string& potion_name);

    /**
     * @brief Prints all effective potions and signs known against the given monster.
     * 
     * If no knowledge exists, a warning is displayed.
     * Output is printed alphabetically and comma-separated.
     * 
     * @param name Name of the monster whose weaknesses are to be printed.
     */
    static void print_effective(string name);
};