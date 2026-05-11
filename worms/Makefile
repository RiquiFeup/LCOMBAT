# name of the program (Minix service)
PROG=proj

.PATH: ${.CURDIR}/src
.PATH: ${.CURDIR}/src/drivers
.PATH: ${.CURDIR}/src/engine
.PATH: ${.CURDIR}/src/game
.PATH: ${.CURDIR}/src/assets

# source code files to be compiled
SRCS = main.c 

# additional compilation flags
# "-Wall -Wextra -Werror -I . -std=c11 -Wno-unused-parameter" are already set
CFLAGS += -pedantic -D _LCOM_OPTIMIZED_ -I${.CURDIR}/src

DPADD += ${LIBLCF} #${LIB_NAME}
LDADD += -llcf -L.

# include LCOM's makefile that does all the "heavy lifting"
.include <minix.lcom.mk>
