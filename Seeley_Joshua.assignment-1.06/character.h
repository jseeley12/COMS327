#ifndef CHARACTER_H
# define CHARACTER_H

# include <stdint.h>
#include "pair_t.h"

#define DIJKSTRA_PATH_MAX (INT_MAX / 2)

typedef struct map map_t;

typedef enum __attribute__ ((__packed__)) movement_type {
  move_hiker,
  move_rival,
  move_pace,
  move_wander,
  move_sentry,
  move_explore,
  move_swim,
  move_pc,
  num_movement_types
} movement_type_t;

typedef enum __attribute__ ((__packed__)) character_type {
  char_pc,
  char_hiker,
  char_rival,
  char_swimmer,
  char_other,
  num_character_types
} character_type_t;

extern const char *char_type_name[num_character_types];

class character {
	public:
		pair_t pos;
		char symbol;
		int next_turn;
		int seq_num;
		bool merchant = false;
		movement_type_t mtype;
		character_type_t ctype;
		int defeated;
		pair_t dir;
};

class pc : public character {
};

class npc : public character {
		
};

int32_t cmp_char_turns(const void *key, const void *with);
void delete_character(void *v);
void pathfind(map_t *m);



int pc_move(char);

#endif
