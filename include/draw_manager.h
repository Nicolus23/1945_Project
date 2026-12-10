#ifndef DRAW_MANAGER
#define DRAW_MANAGER

typedef void (*draw_function)(void* self);

typedef struct drawable
{
    void* self;
    draw_function draw;
}drawable_t;

void draw_manager_init();
void draw_manager_add(void* self, draw_function draw);
void draw_manager_remove(void* self);
void draw_manager_draw();
void draw_manager_destroy();
#endif //DRAW_MANAGER