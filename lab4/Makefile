# name of the program (Minix service)
PROG=lab4

.PATH: ${.CURDIR}/../lab2

# source code files to be compiled
SRCS = lab4.c mouse.c timer.c utils.c

# additional compilation flags
# "-Wall -Wextra -Werror -I . -std=c11 -Wno-missing-field-initializers"
# are already set
CFLAGS += -pedantic -DLAB4
CPPFLAGS += -I../lab2

# list of library dependencies (for Lab 4, only LCF library)
DPADD += ${LIBLCF}
LDADD += -llcf

# include LCOM's makefile that does all the "heavy lifting"
.include <minix.lcom.mk>
