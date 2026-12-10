#ifndef UPDATE_MANAGER
#define UPDATE_MANAGER
#include "collider_config.h"
typedef void (*update_function)(void* self);

typedef struct updatable
{
    void* self;
    update_function update;
}updatable_t;

void update_manager_init();
void update_manager_add(void* self, update_function update);
void update_manager_remove(void* self);
void update_manager_update();
void update_manager_check_collisions();
void update_manager_destroy();
#endif //UPDATE_MANAGER