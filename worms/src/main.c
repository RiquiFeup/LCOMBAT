#include <lcom/lcf.h>
#include "config.h"
#include "drivers/video/video.h"
#include "engine/renderer/renderer.h"
#include "engine/sprite/animated_sprite.h"
#include "assets/assets.h"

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

  if (load_all_assets() != 0) {
    video_exit();
    return 1;
  }

  AnimatedSprite *worm_anim = animated_sprite_create(
    assets_get_worm_walk_frames(),
    assets_get_worm_walk_count(),
    5,   
    true 
  );

  int x = 460;
  for (int i = 0; i < 300; i++) { 
    renderer_clear(); 
    
    if (worm_anim) {
      // Guardar o frame atual e desenhar
      const Sprite *frame_before = animated_sprite_get_current_frame(worm_anim);
      renderer_draw_sprite(frame_before, x, 250);
      
      // Fazer o avanço temporal (tick)
      animated_sprite_tick(worm_anim);
      
      // Ver qual é a frame depois do tick
      const Sprite *frame_after = animated_sprite_get_current_frame(worm_anim);
      
      // Se acabou de "dar a volta" da frame 14 para a 0
      if (frame_before == assets_get_worm_walk_frames()[14] && frame_after == assets_get_worm_walk_frames()[0]) {
        // Subtrair o tamanho exato do esticão da minhoca
        x -= 10; 
      }
    }

    renderer_flip();
    
    tickdelay(micros_to_ticks(16666));
  }

  if (worm_anim) {
    animated_sprite_destroy(worm_anim);
  }

  free_all_assets();
  if (video_exit() != 0) return 1;

  return 0;
}
