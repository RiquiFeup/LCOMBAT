PROG=proj

.PATH: ${.CURDIR}/src
.PATH: ${.CURDIR}/src/drivers/keyboard
.PATH: ${.CURDIR}/src/drivers/mouse
.PATH: ${.CURDIR}/src/drivers/timer
.PATH: ${.CURDIR}/src/drivers/rtc
.PATH: ${.CURDIR}/src/drivers/video
.PATH: ${.CURDIR}/src/drivers/utils
.PATH: ${.CURDIR}/src/game
.PATH: ${.CURDIR}/src/game/physics
.PATH: ${.CURDIR}/src/engine/renderer
.PATH: ${.CURDIR}/src/engine/sprite
.PATH: ${.CURDIR}/src/engine/input
.PATH: ${.CURDIR}/src/assets
.PATH: ${.CURDIR}/src/assets/xpm

SRCS = main.c \
       hitbox.c \
       projectile.c \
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
       input.c

CFLAGS += -pedantic -D_LCOM_OPTIMIZED_ -O2 -Wall -Wextra \
          -I${.CURDIR}/src \
          -I${.CURDIR}/src/drivers/keyboard \
          -I${.CURDIR}/src/drivers/mouse \
          -I${.CURDIR}/src/drivers/timer \
          -I${.CURDIR}/src/drivers/rtc \
          -I${.CURDIR}/src/drivers/video \
          -I${.CURDIR}/src/drivers/utils \
          -I${.CURDIR}/src/game \
          -I${.CURDIR}/src/game/physics \
          -I${.CURDIR}/src/engine/renderer \
          -I${.CURDIR}/src/engine/sprite \
          -I${.CURDIR}/src/engine/input \
          -I${.CURDIR}/src/assets \
          -I${.CURDIR}/src/assets/xpm

DPADD += ${LIBLCF}
LDADD += -llcf -L.

.include <minix.lcom.mk>
