/*
 * shm_emul.h
 */

#ifndef SHM_EMUL_H_
#define SHM_EMUL_H_

/* Structures and types */
#define CSharedMemoryFile "shm.txt"

/* Functions prototypes*/
void init_shm_emulation();
void reset_shm(int size);
int read_shm(int pos);
void write_shm(int pos, int value);
void end_shm_emulation();

#endif /* SHM_EMUL_H_ */