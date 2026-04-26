# name of the program (Minix service)
PROG=lab5

# Paths to the previous labs to reuse code without duplicating files
.PATH: ${.CURDIR}/../lab2
.PATH: ${.CURDIR}/../lab3

# source code files to be compiled
# Confirma se o teu ficheiro do Lab 3 se chama 'keyboard.c', 'kbd.c' ou 'kbc.c' e altera abaixo se necessário.
SRCS = lab5.c graphics.c kbc.c timer.c utils.c

# additional compilation flags
# "-Wall -Wextra -Werror -I . -std=c11 -Wno-missing-field-initializers" are already set by LCF
CFLAGS += -pedantic -DLAB5

# Add include paths so the compiler can find "timer.h", "keyboard.h", etc.
CPPFLAGS += -I../lab2 -I../lab3

# list of library dependencies (for Lab 5, only LCF library)
DPADD += ${LIBLCF}
LDADD += -llcf

# include LCOM's makefile that does all the "heavy lifting"
.include <minix.lcom.mk>