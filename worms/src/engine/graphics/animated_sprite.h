#ifndef ANIMATED_SPRITE_H
#define ANIMATED_SPRITE_H

#include <stdint.h>
#include <stdbool.h>
#include "sprite.h"

typedef struct AnimatedSprite AnimatedSprite;

/**
 * @brief Cria uma sprite animada.
 * 
 * @param frames Array de ponteiros para as Sprites que compõem a animação.
 * @param frame_count Números de frames na animação.
 * @param ticks_per_frame Velocidade da animação 
 * @param loop True se a animação dá ciclo infinito, False se pára no fim.
 */
AnimatedSprite* animated_sprite_create(Sprite *const *frames, uint8_t frame_count, uint8_t ticks_per_frame, bool loop);

/**
 * @brief Liberta a memória da AnimatedSprite
 */
void animated_sprite_destroy(AnimatedSprite *as);

/**
 * @brief Avança a animação de 1 "tick", devendo ser chamada no game loop.
 */
void animated_sprite_tick(AnimatedSprite *as);

/**
 * @brief Reinicia a animação para o frame 0
 */
void animated_sprite_reset(AnimatedSprite *as);

/**
 * @brief Retorna a Sprite estática que corresponde ao frame iterado neste exato momento.
 */
const Sprite* animated_sprite_get_current_frame(const AnimatedSprite *as);

/**
 * @brief Retorna se a animação chegou ao último frame.
 */
bool animated_sprite_is_done(const AnimatedSprite *as);

#endif // ANIMATED_SPRITE_H
