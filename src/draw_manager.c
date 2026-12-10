#include "draw_manager.h"
#include "aiv_vector.h"
#include <stddef.h>
aiv_vector_t drawable_items;
void draw_manager_init()
{
    aiv_vector_init(&drawable_items, sizeof(drawable_t));
}

void draw_manager_add(void* self, draw_function draw)
{
    drawable_t tmp = {self, draw};
    aiv_vector_add(&drawable_items, &tmp);
}

void draw_manager_remove(void* self)
{
    for (size_t i = 0; i < aiv_vector_size(&drawable_items); ++i)
    {
        drawable_t* tmp = (drawable_t*)aiv_vector_at(&drawable_items, i);         
        if (tmp->self == self)
        {
            aiv_vector_remove_at(&drawable_items, i);
            return;
        }                  
    }
}

void draw_manager_draw()
{
    for (size_t i = aiv_vector_size(&drawable_items); i > 0; --i)
    {
        drawable_t* tmp = (drawable_t*)aiv_vector_at(&drawable_items, i - 1);
        tmp->draw(tmp->self);
    }
}

void draw_manager_destroy()
{
    aiv_vector_destroy(&drawable_items);
}
