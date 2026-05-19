#include <lcom/lcf.h>
#include "video.h"
#include "vbe.h"

static uint8_t *video_mem;        // base pointer to the full mapped VRAM (2 pages)
static vbe_mode_info_t vmi;       // VBE mode info
static unsigned bytes_per_pixel;  // bytes per pixel
static unsigned page_size;        // bytes in one page = XRes * YRes * bpp
static uint8_t draw_page = 1;     // page currently being drawn into (0 or 1)

// ─── Mode setup ──────────────────────────────────────────────────────────────

int (set_graphic_mode)(uint16_t mode) {
    reg86_t r86;
    memset(&r86, 0, sizeof(r86));

    r86.intno = BIOS_VIDEO_SERV;
    r86.ah    = VBE_CALL;
    r86.al    = VBE_SET_MODE;
    r86.bx    = mode | VBE_LINEAR_FB;

    if (sys_int86(&r86) != OK) {
        printf("[Video] Error: set_graphic_mode failed.\n");
        return 1;
    }
    return 0;
}

int (video_exit)() {
    return vg_exit();
}

int (map_vram)(uint16_t mode) {
    int r;
    struct minix_mem_range mr;

    if (vbe_get_mode_info(mode, &vmi) != 0) {
        printf("[Video] Error: vbe_get_mode_info failed.\n");
        return 1;
    }

    bytes_per_pixel = (vmi.BitsPerPixel + 7) / 8;
    page_size = vmi.XResolution * vmi.YResolution * bytes_per_pixel;

    // Map TWO pages of VRAM for page flipping
    unsigned int vram_base = vmi.PhysBasePtr;
    unsigned int vram_size = page_size * 2;

    mr.mr_base  = (phys_bytes) vram_base;
    mr.mr_limit = mr.mr_base + vram_size;

    if (OK != (r = sys_privctl(SELF, SYS_PRIV_ADD_MEM, &mr))) {
        printf("[Video] Error: sys_privctl failed.\n");
        return 1;
    }

    video_mem = vm_map_phys(SELF, (void *) mr.mr_base, vram_size);
    if (video_mem == MAP_FAILED) {
        printf("[Video] Error: vm_map_phys failed.\n");
        return 1;
    }

    // Page 0 is displayed by default; start drawing into page 1
    draw_page = 1;
    return 0;
}


int (flip_page)() {
    reg86_t r86;
    memset(&r86, 0, sizeof(r86));

    r86.intno = BIOS_VIDEO_SERV;
    r86.ah    = VBE_CALL;
    r86.al    = VBE_SET_START;
    r86.bh    = 0;                                        // reserved
    r86.bl    = VBE_START_VSYNC;                          // wait for vertical retrace
    r86.cx    = 0;                                        // x pixel offset (always 0)
    r86.dx    = (uint16_t)(draw_page * vmi.YResolution);  // y scanline of target page

    if (sys_int86(&r86) != OK) {
        printf("[Video] Error: flip_page VBE call failed.\n");
        return 1;
    }

    // The drawn page is now visible; switch to the other one for next frame
    draw_page = (draw_page + 1) % 2;
    return 0;
}

uint8_t* (video_get_draw_buffer)() {
    return video_mem + draw_page * page_size;
}


uint16_t (get_h_res)()           { return vmi.XResolution; }
uint16_t (get_v_res)()           { return vmi.YResolution; }
unsigned (get_bytes_per_pixel)() { return bytes_per_pixel; }
unsigned (get_bits_per_pixel)()  { return vmi.BitsPerPixel; }


int (vg_draw_pixel)(uint16_t x, uint16_t y, uint32_t color) {
    if (x >= vmi.XResolution || y >= vmi.YResolution) return 1;

    uint8_t *buf = video_get_draw_buffer();
    unsigned int idx = (y * vmi.BytesPerScanLine) + (x * bytes_per_pixel);
    
    if(memcpy(&buf[idx], &color, bytes_per_pixel) == NULL){
        return 1;
    }

    return 0;
}

int (vg_draw_hline)(uint16_t x, uint16_t y, uint16_t len, uint32_t color) {
    for (uint16_t i = 0; i < len; i++) {
        if (vg_draw_pixel(x + i, y, color) != 0) return 1;
    }
    return 0;
}

int (vg_draw_rectangle)(uint16_t x, uint16_t y, uint16_t width, uint16_t height, uint32_t color) {
    for (uint16_t i = 0; i < height; i++) {
        if (vg_draw_hline(x, y + i, width, color) != 0) return 1;
    }
    return 0;
}
