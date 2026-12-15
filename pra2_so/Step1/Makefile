CC = gcc
LD = gcc
CFLAGS = -O3 -pg -Wall -g
#CFLAGS = -O3 -pg -g
LDFLAGS = -O3 -pg -g

# libraries
LIBS = -L.
INCLUDES = -I.

# Treat NT and non-NT windows the same
ifeq ($(OS),Windows_NT)
	OS = Windows
endif

ifeq ($(OS),Windows)
	EXE = .exe
	DEL = del
else	#assume Linux/Unix
	EXE =
	DEL = rm
endif

NAME = proc_trans_conc_1Ok
PROGS= proc_trans_conc_1Ok proc_trans

MODULES = errors.o shm_emul.o trans.o
HEADERS = errors.h shm_emul.h trans.h

all: $(PROGS)

proc_trans_conc_1Ok: proc_trans_conc_1Ok.c $(MODULES) $(HEADERS)
	$(CC) $(CFLAGS) proc_trans_conc_1Ok.c $(MODULES) -o proc_trans_conc_1Ok $(EXTRALIBS)

proc_trans: proc_trans.c $(MODULES) $(HEADERS)
	$(CC) $(CFLAGS) proc_trans.c $(MODULES) -o proc_trans $(EXTRALIBS)

gen_trans:	gen_trans.c $(MODULES) 
	$(CC) $(CFLAGS) gen_trans.c $(MODULES) -o gen_trans $(EXTRALIBS)

clean:
		$(DEL) $(MODULES)
		$(DEL) $(PROGS)