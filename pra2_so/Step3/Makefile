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

NAME = proc_trans_conc_3Ok
PROGS= proc_trans_conc_3Ok proc_trans3

MODULES = errors.o shm_emul.o cs3.o trans.o
HEADERS = proc_trans3.h errors.h shm_emul.h cs3.h trans.h

all: $(PROGS)

proc_trans_conc_3Ok: 	proc_trans_conc_3Ok.c $(MODULES) $(HEADERS) proc_trans_conc_3Ok.h
	$(CC) $(CFLAGS) proc_trans_conc_3Ok.c $(MODULES) -o proc_trans_conc_3Ok $(EXTRALIBS)

proc_trans3: 	proc_trans3.c $(MODULES) $(HEADERS)
	$(CC) $(CFLAGS) proc_trans3.c $(MODULES) -o proc_trans3 $(EXTRALIBS)

clean:
		$(DEL) $(MODULES)
		$(DEL) $(PROGS)