#ifndef POKEMON_H
# define POKEMON_H

enum pokemon_stat {
  stat_hp,
  stat_atk,
  stat_def,
  stat_spatk,
  stat_spdef,
  stat_speed
};

enum pokemon_gender {
  gender_female,
  gender_male
};

class pokemon {
 private:
 int hp;
  int level;
  int pokemon_index;
  int move_index[4];
  int pokemon_species_index;
  int IV[6];
  int effective_stat[6];
  bool shiny;
  pokemon_gender gender;
  
 public:
  pokemon();
  pokemon(int level);
  const char *get_species() const;
  int get_hp() const;
  int get_atk() const;
  int get_def() const;
  int get_spatk() const;
  int get_spdef() const;
  int get_speed() const;
  const char *get_gender_string() const;
  bool is_shiny() const;
  const char *get_move(int i) const;
  int pokemon_gethealth()const;
  int pokemon_moveaccuracy(int m) const;
void pokemon_sethealth(int hp1);
int pokemon_level() const;
int pokemon_basespeed() const;
int pokemon_movepower(int m) const;
int pokemon_movepriority(int m) const;
int pokemon_stab(int m) const;
 void pokemon_sethealth(int hp1) const;
int take_damage(int damage);
int calculate_damage(int move_index, pokemon *opponent) const;
bool isFainted() const ;
        
};

#endif
