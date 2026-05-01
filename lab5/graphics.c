#include <lcom/lcf.h>
#include "graphics.h"
#include "vbe.h"

static char *video_mem;          /* frame-buffer VM address */
static vbe_mode_info_t vmi;      /* VBE mode info */
static unsigned bytes_per_pixel; /* Number of VRAM bytes per pixel */


/**
 * @brief Sets the VBE graphic mode using BIOS interruption.
 * @param mode VBE mode to set
 * @return 0 upon success, 1 otherwise
 */
int (set_graphic_mode)(uint16_t mode){
  reg86_t r86;
  memset(&r86, 0, sizeof(r86)); // Zera para limpar a VRAM (bit 15 a 0)

  r86.intno = BIOS_VIDEO_SERV; 
  r86.ah = VBE_CALL;           
  r86.al = VBE_SET_MODE;       
  r86.bx = mode | VBE_LINEAR_FB;

  if (sys_int86(&r86) != OK) {
    printf("Erro sys_int86() (set_graphic_mode).\n");
    return 1;
  }
  return 0;
}

/**
 * @brief Retrieves mode info and maps the physical video memory to logical memory.
 * @param mode VBE mode to get info from
 * @return 0 upon success, 1 otherwise
 */
int (map_vram)(uint16_t mode) {
  int r;
  struct minix_mem_range mr;

  // Inicializa vmi
  if (vbe_get_mode_info(mode, &vmi) != 0) {
    return 1;
  }

  // Calcula os bytes por píxel (arredondando bits para cima)
  bytes_per_pixel = (vmi.BitsPerPixel + 7) / 8; 

  // Set vram_base e vram_size
  unsigned int vram_base = vmi.PhysBasePtr;
  unsigned int vram_size = vmi.XResolution * vmi.YResolution * bytes_per_pixel;

  // Pede permissão e mapeia
  mr.mr_base = (phys_bytes) vram_base;
  mr.mr_limit = mr.mr_base + vram_size;
  if (OK != (r = sys_privctl(SELF, SYS_PRIV_ADD_MEM, &mr))) {
    return 1;
  }

  video_mem = vm_map_phys(SELF, (void *)mr.mr_base, vram_size);
  if (video_mem == MAP_FAILED) {
    return 1;
  }

  return 0;
}


// Getters for screen properties
uint16_t (get_h_res)() { 
  return vmi.XResolution; 
}
uint16_t (get_v_res)() { 
  return vmi.YResolution; 
}
unsigned (get_bytes_per_pixel)() { 
  return bytes_per_pixel; 
}
unsigned (get_bits_per_pixel)() { 
  return vmi.BitsPerPixel; 
}



/**
 * @brief Draws a pixel in the VRAM.
 */
int (vg_draw_pixel)(uint16_t x, uint16_t y, uint32_t color) {
  // Verificação de limites usando a vmi diretamente
  if (x >= vmi.XResolution || y >= vmi.YResolution) {
    return 1;
  }

  unsigned int index = (y * vmi.XResolution + x) * bytes_per_pixel;
  memcpy(&video_mem[index], &color, bytes_per_pixel);

/**
 * @brief Draws a horizontal line of pixels.
 */
  return 0;
}

int (vg_draw_hline)(uint16_t x, uint16_t y, uint16_t len, uint32_t color) {
  for (uint16_t i = 0; i < len; i++) {
    vg_draw_pixel(x + i, y, color);
  }
/**
 * @brief Draws a filled rectangle.
 */
  return 0;
}

int (vg_draw_rectangle)(uint16_t x, uint16_t y, uint16_t width, uint16_t height, uint32_t color) {
  for (uint16_t i = 0; i < height; i++) {
    vg_draw_hline(x, y + i, width, color);
  }
  return 0;
}


/**
 * @brief Draws an image from an XPM map.
 */
int (vg_draw_xpm)(xpm_map_t xpm, uint16_t x, uint16_t y){
  //struct com as definições da imagem(altura,largura)
  xpm_image_t img;

  // pointer para o array que define a imagem
  uint8_t *map = xpm_load(xpm, XPM_INDEXED, &img);

  for(int i=0; i<img.height; i++){
    for(int j=0; j<img.width; j++){

      unsigned int index = ( i * img.width) + j;
      uint8_t color = map[index]; 
      vg_draw_pixel(j+x, i+y, color); 
    }
  }

  return 0;

}

