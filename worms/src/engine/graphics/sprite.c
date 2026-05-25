#include "sprite.h"

Sprite* create_sprite_xpm(xpm_map_t xpm) {
    Sprite *sp = (Sprite *) malloc(sizeof(Sprite));
    if (sp == NULL) return NULL;

    xpm_image_t img;
    sp->colors = (uint32_t *) xpm_load(xpm, GAME_XPM_TYPE, &img);

    if (sp->colors == NULL) {
        free(sp);
        return NULL;
    }

    sp->width   = img.width;
    sp->height  = img.height;

    return sp;
}

void destroy_sprite(Sprite *sprite) {
    if (sprite == NULL) return;
    if (sprite->colors != NULL) free(sprite->colors);
    free(sprite);
}
