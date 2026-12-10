#ifndef PERK_MANAGER
#define PERK_MANAGER
#include "perk.h"

#define PERK_POOL_SIZE 30


void perk_manager_init();
perk_t* perk_manager_get(perk_type_t type);
void perk_manager_update();
void perk_manager_restore(perk_t* perk);
void perk_manager_reset();
void perk_manager_destroy();
#endif //PERK_MANAGER