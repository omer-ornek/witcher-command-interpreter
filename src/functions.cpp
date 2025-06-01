#include "functions.hpp"

/**
 * @brief Converts a sequence of tokens into a single spaced name.
 * 
 * This function is typically used to reconstruct potion or monster names
 * that are split across multiple tokens in the input.
 * 
 * @param pot_start Index of the first token in the name
 * @param pot_end Index of the last token in the name
 * @param tokens The full vector of input tokens
 * @return Concatenated name string
 */
string functions::token_to_name(int pot_start, int pot_end, vector<string>& tokens) {
    string name = "";
    for (int i = pot_start; i <= pot_end; i++) {
        name += tokens[i]; // Append token to name
        if (i != pot_end) {
            name += " "; // Add space between words
        }
    }
    return name;
}

/**
 * @brief Converts a range of tokens into a list of (amount, name) pairs.
 * 
 * Used for interpreting ingredients or trophy trades from tokenized input.
 * The pattern is assumed to be: amount1 name1 amount2 name2 ...
 * 
 * @param ing_start Start index in tokens
 * @param ing_end End index in tokens
 * @param tokens Vector of parsed input
 * @return A vector of pairs containing amount and ingredient/trophy name
 */
vector<pair<int,string> > functions::token_to_pair_list(int ing_start, int ing_end, vector<string>& tokens) {
    vector<pair<int,string>> formula;
    for (int i = ing_start; i <= ing_end; i += 3) {
        int amount = stoi(tokens[i]); // Convert quantity string to integer
        string ingredient_name = tokens[i+1]; // Get ingredient/trophy name
        formula.push_back(make_pair(amount, ingredient_name));  // Store pair
    }
    return formula;
}

/**
 * @brief Adds ingredients to Geralt’s inventory.
 * 
 * Parses the input tokens and adds each specified ingredient in the given quantity.
 * 
 * @param ing_start Start index of ingredient list
 * @param ing_end End index of ingredient list
 * @param tokens Vector of parsed tokens
 */
void functions::loot(int ing_start, int ing_end, vector<string>& tokens) {
    vector<pair<int,string>> ingredients = token_to_pair_list(ing_start, ing_end, tokens); // Convert tokens to ingredient list
    for (auto& ingredient : ingredients) { // Add each ingredient to the inventory
        Ingredient::update_ingredient(ingredient.second, ingredient.first);
    }
    cout << "Alchemy ingredients obtained\n";
}


/**
 * @brief Attempts to brew a potion if formula is known and ingredients are sufficient.
 * 
 * Handles game logic around potion creation and user feedback.
 * 
 * @param pot_start Start index of potion name
 * @param pot_end End index of potion name
 * @param tokens Vector of parsed input
 */
void functions::brew(int pot_start, int pot_end, vector<string>& tokens) {
    string potion_name = token_to_name(pot_start, pot_end, tokens);
    int res = Potion::brew_potion(potion_name);
    
    // Interpret result code and provide feedback
    if (res == 0) {
        cout << "No formula for " << potion_name << '\n';
    } else if (res == 1) {
        cout << "Not enough ingredients\n";
    } else if (res == 2) {
        cout << "Alchemy item created: " << potion_name << '\n';
    }
}


/**
 * @brief Learns a new potion formula.
 * 
 * Adds a new potion recipe to Geralt's known formulas.
 * 
 * @param pot_start Start index of potion name
 * @param pot_end End index of potion name
 * @param ing_start Start index of ingredient list
 * @param ing_end End index of ingredient list
 * @param tokens Vector of parsed input
 */
void functions::learn_formula(int pot_start, int pot_end, int ing_start, int ing_end, vector<string>& tokens) {
    string potion_name = token_to_name(pot_start, pot_end, tokens);
    vector<pair<int, string>> formula;
    formula = token_to_pair_list(ing_start, ing_end, tokens); // Convert tokens to formula
    int res = Potion::learnFormula(potion_name, formula);

    // Output depending on whether formula was newly learned
    if (res == 1) {
        cout << "New alchemy formula obtained: " << potion_name << '\n';
    } 
    else {
        cout << "Already known formula" << '\n';
    }
    
}

/**
 * @brief Associates a sign with a monster for combat effectiveness.
 * 
 * @param sign_pos Index of the sign token
 * @param mons_pos Index of the monster token
 * @param tokens Vector of parsed input
 */
void functions::learn_effective_sign(int sign_pos, int mons_pos,  vector<string>& tokens) {
    string sign_name = tokens[sign_pos];
    string monster_name = tokens[mons_pos];
    int res = Monster::learn_sign(monster_name, sign_name);

    // Print message depending on whether monster was updated or added
    if (res == 0) {
        cout << "Already known effectiveness" << '\n';
    } else if (res == 1) {
        cout << "Bestiary entry updated: " << monster_name << '\n';
    } else if (res == 2) {
        cout << "New bestiary entry added: " << monster_name <<'\n';
    }
}

/**
 * @brief Associates a potion with a monster for combat effectiveness.
 * 
 * @param pot_start Start index of potion name
 * @param pot_end End index of potion name
 * @param mons_pos Index of monster name
 * @param tokens Vector of parsed input
 */
void functions::learn_effective_potion(int pot_start, int pot_end ,int mons_pos,  vector<string>& tokens) {
    string potion_name = token_to_name(pot_start, pot_end, tokens);
    string monster_name = tokens[mons_pos];
    int res = Monster::learn_potion(monster_name, potion_name);
    
    // Feedback message
    if (res == 0) {
        cout << "Already known effectiveness" << '\n';
    } else if (res == 1) {
        cout << "Bestiary entry updated: " << monster_name << '\n';
    } else if (res == 2) {
        cout << "New bestiary entry added: " << monster_name <<'\n';
    }
}

/**
 * @brief Trades trophies for ingredients.
 * 
 * Validates if the player has enough trophies and performs the trade.
 * 
 * @param troph_list_start Start index of trophy list
 * @param troph_list_end End index of trophy list
 * @param ingr_list_start Start index of ingredient list
 * @param ingr_list_end End index of ingredient list
 * @param tokens Vector of parsed input
 */
void functions::trade(int troph_list_start, int troph_list_end, int ingr_list_start, int ingr_list_end, vector<string>& tokens) {
    vector<pair<int,string> > trophy_list = token_to_pair_list(troph_list_start, troph_list_end, tokens);
    vector<pair<int,string> > ingredient_list = token_to_pair_list(ingr_list_start, ingr_list_end, tokens);
    for (auto& trophy : trophy_list) { // Check if there are enough trophies
        if (!Trophy::is_enough(trophy.second, trophy.first)) {
            cout << "Not enough trophies\n";
            return;
        }
    }
    for (auto& trophy :trophy_list) { // Decrease the amount of trophies according to the trade
        Trophy::update_trophy(trophy.second, -trophy.first);
    }
    for (auto& ingredient : ingredient_list) { // Increase the amount of ingredients according to the trade
        Ingredient::update_ingredient(ingredient.second, ingredient.first);
    }
    cout << "Trade successful\n";
    return;
}

/**
 * @brief Handles a monster encounter.
 * 
 * If Geralt is prepared, he defeats the monster and gains a trophy.
 * 
 * @param mons_pos Index of monster token
 * @param tokens Vector of parsed input
 */
void functions::encounter(int mons_pos, vector<string>& tokens) {
    string monster_name = tokens[mons_pos];
    if (Monster::encounter_monster(monster_name)) {
        Trophy::update_trophy(monster_name); // Geralt wins the encounter increase the trophy amount 1
        cout << "Geralt defeats " << monster_name << '\n';
    } 
    else {
        cout << "Geralt is unprepared and barely escapes with his life\n";
    }
}

// ------------------ Printing and Query Commands ------------------

/**
 * @brief Prints all brewed potions and their counts.
 * 
 * Outputs a summary of every potion currently in Geralt's inventory.
 */
void functions::print_total_potion() {
    Potion::print_all_potions();
}

/**
 * @brief Prints the quantity of a specific potion.
 * 
 * Reconstructs the potion name from tokens and queries its count.
 * 
 * @param pot_start Start index of potion name in tokens
 * @param pot_end End index of potion name
 * @param tokens Parsed input token list
 */
void functions::print_specific_potion(int pot_start, int pot_end, vector<string>& tokens) {
    string potion_name = token_to_name(pot_start, pot_end, tokens);
    cout << Potion::getPotionNum(potion_name) << '\n';
}

/**
 * @brief Prints all trophies and their counts.
 * 
 * Shows a full list of all monster trophies Geralt has collected.
 */
void functions::print_total_trophy() {
    Trophy::print_all_trophies();
}

/**
 * @brief Prints the count of a specific trophy.
 * 
 * @param troph_pos Index of the trophy name in tokens
 * @param tokens Parsed input tokens
 */
void functions::print_specific_trophy(int troph_pos, vector<string>& tokens) {
    string trophy_name = tokens[troph_pos];
    cout << Trophy::getTrophyNum(trophy_name) << '\n';
}

/**
 * @brief Prints all known ingredient types and their quantities.
 */
void functions::print_total_ingredient() {
    Ingredient::print_all_ingredients();
}

/**
 * @brief Prints the quantity of a specific ingredient.
 * 
 * @param ing_pos Index of the ingredient name in tokens
 * @param tokens Parsed input tokens
 */
void functions::print_specific_ingredient(int ing_pos, vector<string>& tokens) {
    string ingredient_name = tokens[ing_pos];
    cout << Ingredient::getIngredientAmount(ingredient_name) << '\n';
}

/**
 * @brief Prints the full recipe (ingredients) for a specified potion.
 * 
 * @param pot_start Start index of potion name
 * @param pot_end End index of potion name
 * @param tokens Parsed input tokens
 */
void functions::what_is_in(int pot_start, int pot_end, vector<string>& tokens) {
    string potion_name = token_to_name(pot_start, pot_end, tokens);
    Potion::print_formula(potion_name);  // Show ingredients used in this potion
}

/**
 * @brief Prints all effective potions and signs against a specific monster.
 * 
 * @param mons_pos Index of monster name in tokens
 * @param tokens Parsed input tokens
 */
void functions::what_is_effective(int mons_pos, vector<string>& tokens) {
    string monster_name = tokens[mons_pos];
    Monster::print_effective(monster_name);
}
