#include <iostream>
#include <string>
#include <vector>
#include <map> 
#include <set>
#include "potion.hpp"
using namespace std;

/*
    * Class: Monster
    Represents a monster in the game. Each monster has a name, effective signs, and effective potions.
    The class provides methods to encounter monsters, add new monsters, learn new signs, and learn new potions.
    @param name: The name of the monster.
    @param effective_signs: A set of signs that are effective against the monster.
    @param effective_potions: A set of potions that are effective against the monster.
    @param Monsters: A static map that stores all monsters in the game, with their names as keys and Monster objects as values.
*/
class Monster {

    public:
    static map<string, Monster> Monsters;
    string name;
    set<string> effective_signs;
    set<string> effective_potions;
    Monster() = default; 

    /* 
        * Function: encounter_monster
        Checks if Geralt can win based on the effective potions and signs. If Geralt has any effective potions or signs, he can win the encounter.
        All effective potions are used in the encounter if they are available.
        @param name: The name of the monster to encounter.
        @return: true if Geralt can win the encounter, false otherwise.  
    */
    static bool encounter_monster(const string& name);

    /* 
        * Function: add_monster
        Adds a new monster to the Monsters map. If the monster already exists, it does not add it again.
        @param name: The name of the monster to add.
        @return: true if the monster was added successfully, false if it already exists.  
    */
    static bool add_monster(const string& name);

    /* 
        * Function: learn_sign
        Adds a new sign to the monster's effective signs. If the sign already exists, it does not add it again.
        @param monster_name: The name of the monster to learn the sign for.
        @param sign_name: The name of the sign to learn.
        @return: 0 if already known, 1 if another effectiveness is known, 2 if it is the first effective thing against that monster.  
    */
    static int learn_sign(const string& monster_name , const string& sign_name);

    /* 
        * Function: learn_potion
        Adds a new potion to the monster's effective potions. If the potion already exists, it does not add it again.
        @param monster_name: The name of the monster to learn the potion for.
        @param potion_name: The name of the potion to learn.
        @return: 0 if already known, 1 if another effectiveness is known, 2 if it is the first effective thing against that monster.  
    */
    static int learn_potion(const string& monster_name , const string& potion_name);

    /* 
        * Function: print_effective
        Prints the effective potions and signs against a monster in alphabetic order.
        @param name: The name of the monster to print the effective items for.
    */
    static void print_effective(string name);
};