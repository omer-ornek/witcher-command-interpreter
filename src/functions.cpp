#include "functions.hpp"

string functions::token_to_name(int pot_start, int pot_end, vector<string>& tokens) {
    string name = "";
    for (int i = pot_start; i <= pot_end; i++) {
        name += tokens[i];
        if (i != pot_end) {
            name += " ";
        }
    }
    return name;
}

vector<pair<int,string> > functions::token_to_pair_list(int ing_start, int ing_end, vector<string>& tokens) {
    vector<pair<int,string>> formula;
    for (int i = ing_start; i <= ing_end; i += 3) {
        int amount = stoi(tokens[i]);
        string ingredient_name = tokens[i+1];
        formula.push_back(make_pair(amount, ingredient_name));
    }
    return formula;
}

void functions::loot(int ing_start, int ing_end, vector<string>& tokens) {
    vector<pair<int,string>> ingredients = token_to_pair_list(ing_start, ing_end, tokens); // Convert tokens to ingredient list
    for (auto& ingredient : ingredients) { // Add each ingredient to the inventory
        Ingredient::update_ingredient(ingredient.second, ingredient.first);
    }
    cout << "Alchemy ingredients obtained\n";
}

void functions::brew(int pot_start, int pot_end, vector<string>& tokens) {
    string potion_name = token_to_name(pot_start, pot_end, tokens);
    int res = Potion::brew_potion(potion_name);
    if (res == 0) {
        cout << "No formula for " << potion_name << '\n';
    } else if (res == 1) {
        cout << "Not enough ingredients\n";
    } else if (res == 2) {
        cout << "Alchemy item created: " << potion_name << '\n';
    }
}

void functions::learn_formula(int pot_start, int pot_end, int ing_start, int ing_end, vector<string>& tokens) {
    string potion_name = token_to_name(pot_start, pot_end, tokens);
    vector<pair<int, string>> formula;
    formula = token_to_pair_list(ing_start, ing_end, tokens); // Convert tokens to formula
    int res = Potion::learnFormula(potion_name, formula);
    if (res == 1) {
        cout << "New alchemy formula obtained: " << potion_name << '\n';
    } 
    else {
        cout << "Already known formula" << '\n';
    }
    
}

void functions::learn_effective_sign(int sign_pos, int mons_pos,  vector<string>& tokens) {
    string sign_name = tokens[sign_pos];
    string monster_name = tokens[mons_pos];
    int res = Monster::learn_sign(monster_name, sign_name);
    if (res == 0) {
        cout << "Already known effectiveness" << '\n';
    } else if (res == 1) {
        cout << "Bestiary entry updated: " << monster_name << '\n';
    } else if (res == 2) {
        cout << "New bestiary entry added: " << monster_name <<'\n';
    }
}

void functions::learn_effective_potion(int pot_start, int pot_end ,int mons_pos,  vector<string>& tokens) {
    string potion_name = token_to_name(pot_start, pot_end, tokens);
    string monster_name = tokens[mons_pos];
    int res = Monster::learn_potion(monster_name, potion_name);
    if (res == 0) {
        cout << "Already known effectiveness" << '\n';
    } else if (res == 1) {
        cout << "Bestiary entry updated: " << monster_name << '\n';
    } else if (res == 2) {
        cout << "New bestiary entry added: " << monster_name <<'\n';
    }
}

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

void functions::print_total_potion() {
    Potion::print_all_potions();
}

void functions::print_specific_potion(int pot_start, int pot_end, vector<string>& tokens) {
    string potion_name = token_to_name(pot_start, pot_end, tokens);
    cout << Potion::getPotionNum(potion_name) << '\n';
}

void functions::print_total_trophy() {
    Trophy::print_all_trophies();
}

void functions::print_specific_trophy(int troph_pos, vector<string>& tokens) {
    string trophy_name = tokens[troph_pos];
    cout << Trophy::getTrophyNum(trophy_name) << '\n';
}

void functions::print_total_ingredient() {
    Ingredient::print_all_ingredients();
}

void functions::print_specific_ingredient(int ing_pos, vector<string>& tokens) {
    string ingredient_name = tokens[ing_pos];
    cout << Ingredient::getIngredientAmount(ingredient_name) << '\n';
}

void functions::what_is_in(int pot_start, int pot_end, vector<string>& tokens) {
    string potion_name = token_to_name(pot_start, pot_end, tokens);
    Potion::print_formula(potion_name);
}

void functions::what_is_effective(int mons_pos, vector<string>& tokens) {
    string monster_name = tokens[mons_pos];
    Monster::print_effective(monster_name);
}
