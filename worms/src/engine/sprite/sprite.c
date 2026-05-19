#include "sprite.h"

Sprite* create_sprite_xpm(xpm_map_t xpm) {
    Sprite *sp = (Sprite *) malloc(sizeof(Sprite));
    if (sp == NULL) return NULL;

    xpm_image_t img;
    sp->colors = (uint32_t *) xpm_load(xpm, XPM_8_8_8_8, &img);

    if (sp->colors == NULL) {
        free(sp);
        return NULL;
    }

    sp->width   = img.width;
    sp->height  = img.height;
    sp->color   = 0;
    sp->pressed = 0;

    return sp;
}

Sprite* create_sprite_button(uint16_t width, uint16_t height, uint32_t color) {
    Sprite *sp = (Sprite *) malloc(sizeof(Sprite));
    if (sp == NULL) return NULL;

    sp->width   = width;
    sp->height  = height;
    sp->colors  = NULL;  // no pixel array for solid sprites
    sp->color   = color;
    sp->pressed = 0;

    return sp;
}

void destroy_sprite(Sprite *sprite) {
    if (sprite == NULL) return;
    if (sprite->colors != NULL) free(sprite->colors);
    free(sprite);
}
