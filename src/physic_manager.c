#include "physic_manager.h"
#include "aiv_vector.h"

aiv_vector_t physic_manager_items;
void physic_manager_init()
{
    aiv_vector_init(&physic_manager_items, sizeof(collidable_t));
}
void physic_manager_add(void* self, collider_t collider, collide_function on_collide)
{
    collidable_t collidable = {self, collider, on_collide};
    aiv_vector_add(&physic_manager_items, &collidable);
}

void physic_manager_remove(void* self)
{
    for (size_t i = 0; i < aiv_vector_size(&physic_manager_items); ++i)
    {
        collidable_t* tmp = (collidable_t*)aiv_vector_at(&physic_manager_items,i);
        if (tmp->self == self)
        {
            aiv_vector_remove_at(&physic_manager_items, i);
            return;
        }
    }
}

void physic_manager_check_collisions()
{
    size_t n = aiv_vector_size(&physic_manager_items);
    for (size_t i = 0; i + 1 < n; ++i)
    {
        collidable_t* a = (collidable_t*)aiv_vector_at(&physic_manager_items, i);
        for (size_t j = i + 1; j < n; ++j)
        {
            collidable_t* b = (collidable_t*)aiv_vector_at(&physic_manager_items, j);
            bool a_hit = (a->collider.collision_mask & b->collider.type) != 0;           
            bool b_hit = (b->collider.collision_mask & a->collider.type) != 0;   
            if(!a_hit && ! b_hit) continue;
            
            Rectangle rect_a = {a->collider.position->x, a->collider.position->y, a->collider.size.x, a->collider.size.y};
            Rectangle rect_b = {b->collider.position->x, b->collider.position->y, b->collider.size.x, b->collider.size.y};
            
            if (CheckCollisionRecs(rect_a, rect_b))
            {
                if (a_hit && a->on_collide)
                {
                    a->on_collide(a->self, b->self, b->collider.type);
                }
                if (b_hit && b->on_collide)
                {
                    b->on_collide(b->self, a->self, a->collider.type);
                }
            }
        }
    }
}

void physic_manager_destroy()
{
    aiv_vector_destroy(&physic_manager_items);
}
