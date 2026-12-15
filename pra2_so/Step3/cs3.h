/* Critical Section:
 * cs.h
 */

#ifndef SC_H_
#define SC_H_

#include <stdbool.h>

#include "trans.h"
#include "errors.h"

/* Constants Definitions */
#define 	CMaxBlockingTime 10
#define 	CMaxPendingRequests 100
#define		CMaxConcurrentProcesses 100
 
/* Structures and types */

typedef enum {EError, EOK, ELock, EUnlock} TSicroType;

struct TSincroRequest {
	int 		pid;
	TSicroType 	type;
	int			sc;
};
typedef struct TSincroRequest TSincroRequest, *PSincroRequest;


struct TFifoQueue { 
	TSincroRequest Requests[CMaxPendingRequests];
	int Front;
	int Back;
	int Size;
};
typedef struct TFifoQueue TFifoQueue, *PFifoQueue;


/* Extern variables */
extern bool SC_Locked[CMaxAccounts];
extern int  SC_pid_process[CMaxAccounts];
extern TFifoQueue PendingRequests;

extern int num_transactions;


/* Functions prototypes*/
/* API */
void init_critical_sections();
void free_critical_sections();
void lock_critical_section(int cs);
void unlock_critical_section(int cs);

/* Critical Section Implementation */
void lock(TSincroRequest request);
void unlock(TSincroRequest request);

/* Fifo Implementation */
void init_pending_request_fifo();
void push_pending_request(TSincroRequest request);
TSincroRequest pop_pending_request();
bool fifo_is_full();
bool fifo_is_empty();

#endif /* SC_H_ */