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

NAME = proc_trans_conc_2Ok
PROGS= proc_trans_conc_2Ok proc_trans2

MODULES = errors.o shm_emul.o cs.o trans.o
HEADERS = errors.h shm_emul.h cs.h trans.h

all: $(PROGS)

proc_trans_conc_2Ok: 	proc_trans_conc_2Ok.c $(MODULES) $(HEADERS)
	$(CC) $(CFLAGS) proc_trans_conc_2Ok.c $(MODULES) -o proc_trans_conc_2Ok $(EXTRALIBS)

proc_trans2: 	proc_trans2.c $(MODULES) $(HEADERS)
	$(CC) $(CFLAGS) proc_trans2.c $(MODULES) -o proc_trans2 $(EXTRALIBS)

clean:
		$(DEL) $(MODULES)
		$(DEL) $(PROGS)