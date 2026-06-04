PROG=proj

.PATH: ${.CURDIR}/src
.PATH: ${.CURDIR}/src/drivers/keyboard
.PATH: ${.CURDIR}/src/drivers/mouse
.PATH: ${.CURDIR}/src/drivers/timer
.PATH: ${.CURDIR}/src/drivers/rtc
.PATH: ${.CURDIR}/src/drivers/video
.PATH: ${.CURDIR}/src/drivers/utils
.PATH: ${.CURDIR}/src/game
.PATH: ${.CURDIR}/src/game/cursor
.PATH: ${.CURDIR}/src/game/physics
.PATH: ${.CURDIR}/src/game/worm
.PATH: ${.CURDIR}/src/game/projectile
.PATH: ${.CURDIR}/src/game/state
.PATH: ${.CURDIR}/src/game/terrain
.PATH: ${.CURDIR}/src/game/explosion
.PATH: ${.CURDIR}/src/game/water
.PATH: ${.CURDIR}/src/engine/event
.PATH: ${.CURDIR}/src/engine/graphics
.PATH: ${.CURDIR}/src/engine/input
.PATH: ${.CURDIR}/src/engine/physics
.PATH: ${.CURDIR}/src/assets
.PATH: ${.CURDIR}/src/assets/xpm
.PATH: ${.CURDIR}/src/menu

SRCS = main.c \
       game.c \
       game_viewer.c \
       game_controller.c \
       physics_controller.c \
       state_machine.c \
       event_queue.c \
       hitbox.c \
       projectile.c \
       cursor.c \
       cursor_controller.c \
       cursor_viewer.c \
       worm.c \
       worm_viewer.c \
       worm_controller.c \
       keyboard.c kbc.c \
       mouse.c \
       timer.c \
       rtc.c \
       video.c \
       renderer.c \
       sprite.c \
       animated_sprite.c \
       assets.c \
       utils.c \
       terrain.c \
       terrain_viewer.c \
       terrain_controller.c \
       explosion.c \
       explosion_viewer.c \
       explosion_controller.c \
       water.c \
       water_viewer.c \
       water_controller.c \
       input.c \
       menu.c

CFLAGS += -pedantic -D_LCOM_OPTIMIZED_ -O2 -Wall -Wextra \
          -I${.CURDIR}/src \
          -I${.CURDIR}/src/drivers/keyboard \
          -I${.CURDIR}/src/drivers/mouse \
          -I${.CURDIR}/src/drivers/timer \
          -I${.CURDIR}/src/drivers/rtc \
          -I${.CURDIR}/src/drivers/video \
          -I${.CURDIR}/src/drivers/utils \
          -I${.CURDIR}/src/game \
          -I${.CURDIR}/src/game/cursor \
          -I${.CURDIR}/src/game/physics \
          -I${.CURDIR}/src/game/worm \
          -I${.CURDIR}/src/game/projectile \
          -I${.CURDIR}/src/game/state \
          -I${.CURDIR}/src/game/terrain \
          -I${.CURDIR}/src/game/explosion \
          -I${.CURDIR}/src/game/water \
          -I${.CURDIR}/src/engine/event \
          -I${.CURDIR}/src/engine/graphics \
          -I${.CURDIR}/src/engine/input \
          -I${.CURDIR}/src/engine/physics \
          -I${.CURDIR}/src/menu \
          -I${.CURDIR}/src/assets \
          -I${.CURDIR}/src/assets/xpm

DPADD += ${LIBLCF}
LDADD += -llcf -L.

.include <minix.lcom.mk>
