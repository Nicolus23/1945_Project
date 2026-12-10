#include "update_manager.h"
#include "aiv_vector.h"
#include "stddef.h"

aiv_vector_t updatable_items;

void update_manager_init()
{
    aiv_vector_init(&updatable_items, sizeof(updatable_t));
}

void update_manager_add(void* self, update_function update)
{
    updatable_t tmp = {self, update};
    aiv_vector_add(&updatable_items, &tmp);
}

void update_manager_remove(void* self)
{
    for (size_t i = 0; i < aiv_vector_size(&updatable_items); ++i)
    {
        updatable_t* tmp = (updatable_t*)aiv_vector_at(&updatable_items, i);
        if (tmp->self == self)
        {
            aiv_vector_remove_at(&updatable_items, i);
            return;
        }
    }
}

void update_manager_update()
{
    for (size_t i = aiv_vector_size(&updatable_items); i > 0; --i)
    {
        updatable_t* tmp = (updatable_t*)aiv_vector_at(&updatable_items, i - 1);
        tmp->update(tmp->self);
    }   
}

void update_manager_destroy()
{
    aiv_vector_destroy(&updatable_items);
}
