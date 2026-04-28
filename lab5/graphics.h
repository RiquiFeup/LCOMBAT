#ifndef _LCOM_GRAPHICS_H_
#define _LCOM_GRAPHICS_H_

#include <lcom/lcf.h>
#include <stdint.h>

/**
 * @brief Mapeia a VRAM física para o espaço de memória virtual do processo.
 * Deve ser SEMPRE chamada antes de set_graphic_mode() para passar no LCF.
 * @param mode O modo VBE cujas informações (base address, tamanho) serão usadas.
 * @return 0 em caso de sucesso, 1 caso contrário.
 */
int (map_vram)(uint16_t mode);

/**
 * @brief Invoca a BIOS para alterar o modo de vídeo da placa gráfica.
 * @param mode O modo VBE a ser ativado (ex: 0x105).
 * @return 0 em caso de sucesso, 1 caso contrário.
 */
int (set_graphic_mode)(uint16_t mode);

// Permitem que o lab5.c saiba as dimensões do ecrã sem aceder diretamente 
// às variáveis globais (que devem ser 'static' no graphics.c).

uint16_t (get_h_res)();
uint16_t (get_v_res)();
unsigned (get_bytes_per_pixel)();
unsigned (get_bits_per_pixel)();


/**
 * @brief Desenha um único píxel na VRAM. É a ÚNICA função que manipula o buffer.
 * Contém verificação de limites (boundary check) para evitar segmentation faults.
 * @param x Coordenada Horizontal.
 * @param y Coordenada Vertical.
 * @param color Cor do píxel (formatada de acordo com o modo escolhido).
 * @return 0 em caso de sucesso, 1 se o píxel estiver fora do ecrã.
 */
int (vg_draw_pixel)(uint16_t x, uint16_t y, uint32_t color);

/**
 * @brief Desenha uma linha horizontal iterando chamadas seguras a vg_draw_pixel.
 * @param x Coordenada X inicial.
 * @param y Coordenada Y da linha.
 * @param len Comprimento da linha em píxeis.
 * @param color Cor a preencher.
 * @return 0 em caso de sucesso.
 */
int (vg_draw_hline)(uint16_t x, uint16_t y, uint16_t len, uint32_t color);

/**
 * @brief Desenha um retângulo preenchido iterando chamadas a vg_draw_hline.
 * @param x Coordenada X do canto superior esquerdo.
 * @param y Coordenada Y do canto superior esquerdo.
 * @param width Largura do retângulo.
 * @param height Altura do retângulo.
 * @param color Cor a preencher.
 * @return 0 em caso de sucesso.
 */
int (vg_draw_rectangle)(uint16_t x, uint16_t y, uint16_t width, uint16_t height, uint32_t color);




/**
 * @brief Desenha no ecrã a imagem representada no XPM
 * @param xpm xpm array 
 * @param x coordenada x para desenhar 
 * @param y coordernada y para desenhar
 * @return 0 em caso de sucesso.
 */
int (vg_draw_xpm)(xpm_map_t xpm, uint16_t x, uint16_t y);

#endif /* _LCOM_GRAPHICS_H_ */
