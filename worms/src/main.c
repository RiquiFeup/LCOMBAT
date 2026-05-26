#include <lcom/lcf.h>
#include "config.h"
#include "drivers/video/video.h"
#include "engine/graphics/renderer.h"
#include "engine/graphics/animated_sprite.h"
#include "assets/assets.h"
#include "game/terrain.h"

int main(int argc, char *argv[]) {
  lcf_set_language("EN-US");
  lcf_trace_calls("/home/lcom/labs/worms/trace.txt");
  lcf_log_output("/home/lcom/labs/worms/output.txt");

  if (lcf_start(argc, argv))
    return 1;

  lcf_cleanup();
  return 0;
}

int (proj_main_loop)(int argc, char *argv[]) {
  vbe_mode_info_t vmi;
  if (vbe_get_mode_info(GAME_VIDEO_MODE, &vmi) == 0) {
    if (vmi.BitsPerPixel == 0) return 1; 
  }

  if (map_vram(GAME_VIDEO_MODE) != 0) return 1;
  if (set_graphic_mode(GAME_VIDEO_MODE) != 0) return 1;

  if (assets_init() != 0) {
    video_exit();
    return 1;
  }

  if (terrain_init() != 0) {
    assets_cleanup();
    video_exit();
    return 1;
  }

  AnimatedSprite *anim_walk_l = animated_sprite_create(assets_get_walk_l(), assets_get_walk_count(), 5, true);
  AnimatedSprite *anim_walk_r = animated_sprite_create(assets_get_walk_r(), assets_get_walk_count(), 5, true);
  AnimatedSprite *anim_jump_l = animated_sprite_create(assets_get_jump_l(), assets_get_jump_count(), 5, true);
  AnimatedSprite *anim_jump_r = animated_sprite_create(assets_get_jump_r(), assets_get_jump_count(), 5, true);
  AnimatedSprite *anim_die = animated_sprite_create(assets_get_die(), assets_get_die_count(), 5, true);
  AnimatedSprite *anim_idle1 = animated_sprite_create(assets_get_idle1(), assets_get_idle1_count(), 5, true);
  AnimatedSprite *anim_idle2 = animated_sprite_create(assets_get_idle2(), assets_get_idle2_count(), 5, true);
  AnimatedSprite *anim_idle3 = animated_sprite_create(assets_get_idle3(), assets_get_idle3_count(), 5, true);
  AnimatedSprite *anim_idle4 = animated_sprite_create(assets_get_idle4(), assets_get_idle4_count(), 5, true);
  AnimatedSprite *anim_explosion = animated_sprite_create(assets_get_explosion(), assets_get_explosion_count(), 5, false);

  for (int i = 0; i < 600; i++) { 
    if (i % 60 == 0) {
      terrain_explode(100 + (i / 60) * 50, 450, 40);
      animated_sprite_reset(anim_explosion); 
    }

    renderer_clear(); 
    
    // Draw static assets
    renderer_draw_sprite(assets_get_background(), 0, 0);
    terrain_draw();
    renderer_draw_sprite(assets_get_water(), 0, 500);
    
    renderer_draw_sprite(assets_get_wind_l(), 10, 10);
    renderer_draw_sprite(assets_get_wind_r(), 60, 10);
    renderer_draw_sprite(assets_get_crosshair(), 110, 10);
    renderer_draw_sprite(assets_get_cursor(), 160, 10);
    renderer_draw_sprite(assets_get_bazooka(), 210, 10);

    // Draw animations
    if (anim_walk_l) { renderer_draw_sprite(animated_sprite_get_current_frame(anim_walk_l), 10, 50); animated_sprite_tick(anim_walk_l); }
    if (anim_walk_r) { renderer_draw_sprite(animated_sprite_get_current_frame(anim_walk_r), 80, 50); animated_sprite_tick(anim_walk_r); }
    if (anim_jump_l) { renderer_draw_sprite(animated_sprite_get_current_frame(anim_jump_l), 150, 50); animated_sprite_tick(anim_jump_l); }
    if (anim_jump_r) { renderer_draw_sprite(animated_sprite_get_current_frame(anim_jump_r), 220, 50); animated_sprite_tick(anim_jump_r); }
    if (anim_die) { renderer_draw_sprite(animated_sprite_get_current_frame(anim_die), 290, 50); animated_sprite_tick(anim_die); }
    
    if (anim_idle1) { renderer_draw_sprite(animated_sprite_get_current_frame(anim_idle1), 10, 120); animated_sprite_tick(anim_idle1); }
    if (anim_idle2) { renderer_draw_sprite(animated_sprite_get_current_frame(anim_idle2), 80, 120); animated_sprite_tick(anim_idle2); }
    if (anim_idle3) { renderer_draw_sprite(animated_sprite_get_current_frame(anim_idle3), 150, 120); animated_sprite_tick(anim_idle3); }
    if (anim_idle4) { renderer_draw_sprite(animated_sprite_get_current_frame(anim_idle4), 220, 120); animated_sprite_tick(anim_idle4); }
    
    if (anim_explosion && !animated_sprite_is_done(anim_explosion)) { 
      renderer_draw_sprite(animated_sprite_get_current_frame(anim_explosion), 100 + (i / 60) * 50 - 30, 450 - 30); 
      animated_sprite_tick(anim_explosion); 
    }

    renderer_flip();
    
    tickdelay(micros_to_ticks(16666));
  }

  if (anim_walk_l) animated_sprite_destroy(anim_walk_l);
  if (anim_walk_r) animated_sprite_destroy(anim_walk_r);
  if (anim_jump_l) animated_sprite_destroy(anim_jump_l);
  if (anim_jump_r) animated_sprite_destroy(anim_jump_r);
  if (anim_die) animated_sprite_destroy(anim_die);
  if (anim_idle1) animated_sprite_destroy(anim_idle1);
  if (anim_idle2) animated_sprite_destroy(anim_idle2);
  if (anim_idle3) animated_sprite_destroy(anim_idle3);
  if (anim_idle4) animated_sprite_destroy(anim_idle4);
  if (anim_explosion) animated_sprite_destroy(anim_explosion);

  terrain_cleanup();
  assets_cleanup();
  if (video_exit() != 0) return 1;

  return 0;
}
