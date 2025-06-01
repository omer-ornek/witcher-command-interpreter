#include "potion.hpp"
#include "ingredient.hpp"
#include "monster.hpp"
#include "trophy.hpp"
#include <iostream>

using namespace std;

/**
 * @class functions
 * @brief Contains all static handler functions for game commands such as looting, brewing, learning, and querying.
 * 
 * This class encapsulates interpreter logic that processes user commands and updates internal game state accordingly.
 */
class functions {
public:

    /*
        * Function: token_to_name
        * --------------------
        * This function converts a range of tokens into a potion name.
        * @param pot_start: The starting index of the potion name in the tokens vector.
        * @param pot_end: The ending index of the potion name in the tokens vector.
        * @param tokens: The vector of tokens containing the potion name.
        * @return: The potion name as a string.
    */
    static string token_to_name(int pot_start, int pot_end, vector<string>& tokens);
    
    /*
        * Function: token_to_pair_list
        * --------------------
        * This function converts a range of tokens into a vector of(int,name) pair.
        * @param ing_start: The starting index of the ingredients in the tokens vector.
        * @param ing_end: The ending index of the ingredients in the tokens vector.
        * @param tokens: The vector of tokens containing the ingredients.
        * @return: A vector of pairs, where each pair contains the amount and name of an ingredient.
    */
    static vector<pair<int,string> > token_to_pair_list(int ing_start, int ing_end, vector<string>& tokens);
   
    /* 
        * Function: loot
        * --------------------
        * This function loots a list of ingredients and adds them to the inventory. Print the according message.
        * @param ing_start: The starting index of the ingredients in the tokens vector.
        * @param ing_end: The ending index of the ingredients in the tokens vector.
        * @param tokens: The vector of tokens containing the ingredients.    
    */
    static void loot(int ing_start, int ing_end, vector<string>& tokens);
    
    /*
        * Function: brew
        * --------------------
        * @brief This function brews a potion if the formula is known and there are enough ingredients. Print the according message.
        * @param pot_start: The starting index of the potion name in the tokens vector.
        * @param pot_end: The ending index of the potion name in the tokens vector.
        * @param tokens: The vector of tokens containing the potion name.    
    */
    static void brew(int pot_start, int pot_end, vector<string>& tokens);
    /*
        * Function: learn_formula
        * --------------------
        * @brief This function learns a new potion formula and adds it to the Potions map.
        * @param pot_start: The starting index of the potion name in the tokens vector.
        * @param pot_end: The ending index of the potion name in the tokens vector.
        * @param ing_start: The starting index of the ingredients in the tokens vector.
        * @param ing_end: The ending index of the ingredients in the tokens vector.
        * @param tokens: The vector of tokens containing the potion name and ingredients.
    */
    static void learn_formula(int pot_start, int pot_end, int ing_start, int ing_end, vector<string>& tokens);

    /*
        * Function: learn_effective_sign
        * --------------------
        * @brief This function learns the effectiveness of a sign against a monster. Print the according message.
        * @param sign_pos: The index of the sign in the tokens vector.
        * @param mons_pos: The index of the monster in the tokens vector.
        * @param tokens: The vector of tokens containing the sign and monster names.
    */
    static void learn_effective_sign(int sign_pos, int mons_pos,  vector<string>& tokens);

    /*
        * Function: learn_effective_potion
        * --------------------
        * @brief This function learns the effectiveness of a potion against a monster. Print the according message.
        * @param pot_start: The starting index of the potion name in the tokens vector.
        * @param pot_end: The ending index of the potion name in the tokens vector.
        * @param mons_pos: The index of the monster in the tokens vector.
        * @param tokens: The vector of tokens containing the potion and monster names.
    */
    static void learn_effective_potion(int pot_start, int pot_end, int mons_pos,  vector<string>& tokens);

    /*
        * Function: trade
        * --------------------
        * @brief This function trades a list of trophies for a list of ingredients. Print the according message.
        * @param troph_list_start: The starting index of the trophy list in the tokens vector.
        * @param troph_list_end: The ending index of the trophy list in the tokens vector.
        * @param ingr_list_start: The starting index of the ingredient list in the tokens vector.
        * @param ingr_list_end: The ending index of the ingredient list in the tokens vector.
        * @param tokens: The vector of tokens containing the trophy and ingredient names.    
    */
    static void trade(int troph_list_start, int troph_list_end, int ingr_list_start, int ingr_list_end, vector<string>& tokens);

    /* 
        * Function: encounter
        * --------------------
        * @brief This function handles the encounter with a monster. Print the according message.
        * @param monster_pos: The index of the monster in the tokens vector.
        * @param tokens: The vector of tokens containing the monster name.
    */
    static void encounter(int monster_pos, vector<string>& tokens);

    /* 
        * Function: print_total_potion
        * --------------------
        * This function prints all the potions in the inventory.
    */
    static void print_total_potion();

    /* 
        * Function: print_specific_potion
        * --------------------
        * @brief This function prints the number of a specific potion in the inventory.
        * @param pot_start: The starting index of the potion name in the tokens vector.
        * @param pot_end: The ending index of the potion name in the tokens vector.
        * @param tokens: The vector of tokens containing the potion name.
    */
    static void print_specific_potion(int pot_start, int pot_end, vector<string>& tokens);

    /* 
        * Function: print_total_trophy
        * --------------------
        * @brief This function prints all the trophies in the inventory.
    */
    static void print_total_trophy();

    /* 
        * Function: print_specific_trophy
        * --------------------
        * @brief This function prints the number of a specific trophy in the inventory.
        * @param troph_pos: The index of the trophy in the tokens vector.
        * @param tokens: The vector of tokens containing the trophy name.
    */
    static void print_specific_trophy(int troph_pos, vector<string>& tokens);

    /* 
        * Function: print_total_ingredient
        * --------------------
        * @brief This function prints all the ingredients in the inventory.
    */
    static void print_total_ingredient();

    /* 
        * Function: print_specific_ingredient
        * --------------------
        * @brief This function prints the number of a specific ingredient in the inventory.
        * @param ing_pos: The index of the ingredient in the tokens vector.
        * @param tokens: The vector of tokens containing the ingredient name.
    */
    static void print_specific_ingredient(int ing_pos, vector<string>& tokens);

    /* 
        * Function: what_is_in
        * --------------------
        * @brief This function prints the fomrula of a potion. 
        * If the formula is not known it prints the according message.
        * @param pot_start: The starting index of the potion name in the tokens vector.
        * @param pot_end: The ending index of the potion name in the tokens vector.
        * @param tokens: The vector of tokens containing the potion name.
    */
    static void what_is_in(int pot_start, int pot_end, vector<string>& tokens);

    /* 
        * Function: what_is_effective
        * --------------------
        * @brief This function prints all the effective signs and potions against a monster.
        * If the effectiveness is not known it prints the according message.
        * @param mons_pos: The index of the monster in the tokens vector.
        * @param tokens: The vector of tokens containing the monster name.
    */
    static void what_is_effective(int mons_pos, vector<string>& tokens);

};