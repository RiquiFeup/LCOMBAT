#include <lcom/lcf.h>
#include "config.h"
#include "drivers/video/video.h"
#include "engine/renderer/renderer.h"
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
      printf("Video Mode 0x%X -> BitsPerPixel: %d\n", GAME_VIDEO_MODE, vmi.BitsPerPixel);
  }

  if (map_vram(GAME_VIDEO_MODE) != 0) return 1;
  if (set_graphic_mode(GAME_VIDEO_MODE) != 0) return 1;

  if (load_all_assets() != 0) {
    video_exit();
    return 1;
  }

  renderer_clear(COLOR_DARK_BLUE);

  if (spr_ubuntu_logo != NULL) {
    renderer_draw_sprite(spr_ubuntu_logo, 200, 150);
  }
  
  renderer_flip(); 

  renderer_clear(COLOR_DARK_BLUE); 
  if (spr_wutl_bak != NULL) {
    renderer_draw_sprite(spr_wutl_bak, 300, 200);
  }

  tickdelay(micros_to_ticks(5 * 1000000));

  renderer_flip(); 

  tickdelay(micros_to_ticks(5 * 1000000));

  free_all_assets();
  video_exit();

  return 0;
}
