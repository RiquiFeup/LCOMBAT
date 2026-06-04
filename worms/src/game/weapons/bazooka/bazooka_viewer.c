#include "bazooka_viewer.h"
#include <math.h>
#include "../../../config.h"
#include "../../../assets/assets.h"
#include "../../../engine/graphics/renderer.h"

void bazooka_viewer_draw(const Bazooka *bazooka) {
    if (bazooka == NULL || !bazooka_is_active(bazooka)) return;

    Projectile *p = bazooka_get_projectile(bazooka);
    if (p == NULL) return;
    
    Hitbox hb = projectile_get_hitbox(p);

    int32_t vx = projectile_get_vx(p);
    int32_t vy = projectile_get_vy(p);

    double angle = atan2(vy, vx);
    if (angle < 0) {
        angle += 2 * M_PI;
    }

    uint8_t count = assets_get_missile_angles_count();
    if (count == 0) return;

    int index = (int)((angle + M_PI / count) * count / (2 * M_PI)) % count;
    
    Sprite *const *frames = assets_get_missile_angles();
    if (frames == NULL) return;
    const Sprite *frame = frames[index];
    if (frame == NULL) return;

    int draw_x = hb.x - (sprite_get_width(frame) / 2) + (hb.width / 2);
    int draw_y = hb.y - (sprite_get_height(frame) / 2) + (hb.height / 2);

    renderer_draw_sprite(frame, draw_x, draw_y);
}
