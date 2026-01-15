#ifndef DATA_H
#define DATA_H

#include <string>
#include <vector>


struct Pokemon{
    int id;
    std::string identifier;
    int species_id;
    int height;
    int weight;
    int base_experience;
    int order;
    int is_default;
};


struct PokemonType{
    int pokemon_id;
    int type_id;
    int slot;
};

struct Stats {
    int id;
    int damage_class_id;
    std::string identifier;
    int is_battle_only;
    int game_index;
};

struct PokemonStat {
    int pokemon_id;
    int stat_id;
    int base_stat;
    int effort;
};

struct TypeName {
    int type_id;
    std::string name;
};

struct Experience {
    int growth_rate_id;
    int level;
    int experience;
};

struct PokemonMove {
    int pokemon_id;
    int version_group_id;
    int move_id;
    int pokemon_move_method_id;
    int level;
    int order;
};

struct Move {
    int id;
    std::string identifier;
    int generation_id;
    int type_id;
    int power;
    int pp;
    int accuracy;
    int priority;
    int target_id;
    int damage_class_id;
    int effect_id;
    int effect_chance;
    int contest_type_id;
    int contest_effect_id;
    int super_contest_effect_id;
};

struct PokemonSpecies {
    int id;
    std::string identifier;
    int generation_id;
    int evolves_from_species_id;
    int evolution_chain_id;
    int color_id;
    int shape_id;
    int habitat_id;
    int gender_rate;
    int capture_rate;
    int base_happiness;
    int is_baby;
    int hatch_counter;
    int has_gender_differences;
    int growth_rate_id;
    int forms_switchable;
    int is_legendary;
    int is_mythical;
    int order;
    int conquest_order;
};

void parseCSVLineAndPrint(const std::string& line);
void parseCSVFileAndPrint(const std::string& filename);



#endif