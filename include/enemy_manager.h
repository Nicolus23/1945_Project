#ifndef ENEMY_MANAGER
#define ENEMY_MANAGER
#include "enemy.h"
#define ENEMY_POOLS_SIZE 30

void enemy_manager_init();
enemy_t* enemy_manager_get(enemy_type_t type);
void enemy_manager_update();
void enemy_manager_restore(enemy_t* enemy);
void enemy_manager_reset();
void enemy_manager_destroy();
#endif //ENEMY_MANAGER