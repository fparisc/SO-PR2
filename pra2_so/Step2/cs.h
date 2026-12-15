/* Critical Section:
 * cs.h
 */

#ifndef SC_H_
#define SC_H_

#include <sys/signal.h>
#include <stdbool.h>

#include "errors.h"


/* Constants Definitions */
#define		DShowSignals false
#define 	DMaxPendingRequests 100
#define		DTimeOut 1					// 1 second time out.
 
 
/* Structures and types */
typedef enum {ENone, ELock, EUnlock} TSincroType;

struct TSincroRequest {
	int 		pid;
	TSincroType type;
};
typedef struct TSincroRequest TSincroRequest, *PtrSincroRequest;


struct TFifoQueue { 
	TSincroRequest Requests[DMaxPendingRequests];
	int Front;
	int Back;
	int Size;
};
typedef struct TFifoQueue TFifoQueue, *PFifoQueue;


/* Extern variables */
extern int num_transactions;

// Main Proces
extern bool SC_Locked;
extern int  SC_pid_process;
extern int  ChildRunningProcesses;
extern TFifoQueue PendingRequests;

/* Functions prototypes*/

/* API */
void init_critical_section();
void free_critical_section();
void lock_critical_section();
void unlock_critical_section();

/* Critical Section Implementation */
TError lock(pid_t requested_pid);
TError unlock(pid_t requested_pid);

/* Critical Section Signals management */
void init_sc_sincronization();

/* Fifo Implementation */
void init_pending_request_fifo();
void push_pending_request(TSincroRequest request);
TSincroRequest pop_pending_request();
TError remove_pending_request(pid_t requested_pid);
bool fifo_is_full();
bool fifo_is_empty();

#endif /* SC_H_ */