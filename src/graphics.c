#include "graphics.h"
#include <stdlib.h>
void validateTexture(Texture2D* texture, const char* texturePath)
{
    *texture = LoadTexture(texturePath);
    if(texture->id == 0)
    {
        TraceLog(LOG_ERROR, "Error loading atlas");
        exit(-1);
    }
}