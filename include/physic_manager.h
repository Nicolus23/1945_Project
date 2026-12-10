#ifndef PHYSIC_MANAGER
#define PHYSIC_MANAGER
#include "collider_config.h"

void physic_manager_init();
void physic_manager_add(void* self, collider_t collider, collide_function on_collide);
void physic_manager_remove(void* self);
void physic_manager_check_collisions();
void physic_manager_destroy();
#endif //PHYSIC_MANAGER