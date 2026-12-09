#ifndef BULLET_MANAGER
#define BULLET_MANAGER
#include "bullet.h"

#define POOL_SIZE 100

void bullet_manager_init();
bullet_t* bullet_manager_get(bullet_type_t type);
void bullet_manager_restore(bullet_t* bullet);


#endif //BULLET_MANAGER