# name of the program (Minix service)
PROG=proj

.PATH: ${.CURDIR}/src
.PATH: ${.CURDIR}/src/drivers
.PATH: ${.CURDIR}/src/drivers/keyboard
.PATH: ${.CURDIR}/src/drivers/mouse
.PATH: ${.CURDIR}/src/drivers/timer
.PATH: ${.CURDIR}/src/drivers/rtc
.PATH: ${.CURDIR}/src/drivers/video
.PATH: ${.CURDIR}/src/drivers/utils
.PATH: ${.CURDIR}/src/engine
.PATH: ${.CURDIR}/src/game
.PATH: ${.CURDIR}/src/game/physics
.PATH: ${.CURDIR}/src/assets

# source code files to be compiled
SRCS = main.c \
       hitbox.c \
       keyboard.c kbc.c \
       mouse.c \
       timer.c \
       rtc.c \
       video.c \
       utils.c

# additional compilation flags
# "-Wall -Wextra -Werror -I . -std=c11 -Wno-unused-parameter" are already set
CFLAGS += -pedantic -D_LCOM_OPTIMIZED_ -O2 -Wall -Wextra \
          -I${.CURDIR}/src \
          -I${.CURDIR}/src/drivers/keyboard \
          -I${.CURDIR}/src/drivers/mouse \
          -I${.CURDIR}/src/drivers/timer \
          -I${.CURDIR}/src/drivers/rtc \
          -I${.CURDIR}/src/drivers/video \
          -I${.CURDIR}/src/drivers/utils

DPADD += ${LIBLCF}
LDADD += -llcf -L.

# include LCOM's makefile that does all the "heavy lifting"
.include <minix.lcom.mk>
