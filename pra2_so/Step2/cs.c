
#include <stdio.h>
#include <time.h>
#include <signal.h>
#include <unistd.h>
#include <strings.h>
#include <sys/wait.h>
#include <stdbool.h>

#include "cs.h"
#include "errors.h"

/* Global variables */
int num_transactions=0;
bool SC_Locked;					// ¿Is the critical section locked?
int  SC_pid_process;	 		// Process pid who is inside the critical section
TFifoQueue PendingRequests;

/******************************************************************************/
/* Function name:	init_critical_section									  */
/* Description: 	Initialize child critical section and resets global		  */
/*					variables (child process)								  */
/* Parameters:		None.													  */
/* Returns:			Nothing. 												  */
/******************************************************************************/

void init_critical_section()
{
	printDebugMsg("[CS:init_critical_section] Start.\n");

	SC_Locked = false;

	printDebugMsg("[CS:init_critical_section] End.\n");
}

/******************************************************************************/
/* Function name:	free_critical_section									  */
/* Description: 	Frees the critical section (child process)                */
/* Parameters:		None.													  */
/* Returns:			Nothing. 												  */
/******************************************************************************/
void free_critical_section()
{
	printDebugMsg("[CS:free_critical_section] Start.\n");


	printDebugMsg("[CS:free_critical_section] end.\n");
}



/********************************************************************************/
/* Function name:	lock_critical_section									    */
/* Description: 	Chils process sends request to lock the critical section    */
/*					and waits until it receives the operation done confirmation */
/* Parameters:		None.													    */
/* Returns:			Nothing. 												    */
/********************************************************************************/
void lock_critical_section()
{
	printDebugMsg("[CS:lock_critical_section] Start.\n");

	lock(getpid());

	printDebugMsg("[CS:lock_critical_section] End.\n");
}


/********************************************************************************/
/* Function name:	unlock_critical_section									    */
/* Description: 	Child process request to unlock the critical section		*/
/* Parameters:		None.													    */
/* Returns:			Nothing. 												    */
/********************************************************************************/
void unlock_critical_section()
{
	printDebugMsg("[CS:unlock_critical_section] Start.\n");

	unlock(getpid());

	printDebugMsg("[CS:unlock_critical_section] End.\n");
}



/********************************************************************************/
/* Function name:	lock													    */
/* Description: 	Implements main process critical section lock, changing CS  */
/*					state													    */
/* Parameters:		Process (pid) requesting the lock operation  			    */
/* Returns:			Error code. 											    */
/********************************************************************************/

TError lock(pid_t requested_pid)
{
	printDebugMsg("[CS:lock] Start.\n");

	if (SC_Locked)
	{	// CS is busy --> Push process in Pending Queue
		TSincroRequest request;

		if (SC_pid_process==requested_pid)
			return ErrorCode(TErrorUnlockCS, "[cs::lock] Error the process requesting the locking of the critical section it has locked. Shutdown the aplication.");

		/* Push process request in Pending Queue  */
		request.type = ELock;
		request.pid = requested_pid;
		push_pending_request(request);

		// Wait until request is done
		while (SC_pid_process!=requested_pid)
		{
			struct timespec pause_time, pause_remaining;
			pause_time.tv_sec = 0;
			pause_time.tv_nsec = 1000;

			nanosleep(&pause_time, &pause_remaining);
		}

	}
	else
	{	// CS is free --> Lock it

		// Change estate lock.
		SC_Locked = true;
		SC_pid_process = requested_pid;
		num_transactions++;
	}

	printDebugMsg("[CS:lock] End.\n");

	return(TOk);
}
			 


/********************************************************************************/
/* Function name:	unlock														*/
/* Description: 	Implements main processs critical section unlock, changing  */
/*					CS state												    */
/* Parameters:		Process (pid) requesting the lock operation  			    */
/* Returns:			Error code. 											    */
/********************************************************************************/
			 
TError unlock(pid_t requested_pid)
{
	printDebugMsg("[CS:unlock] Start.\n");

	if (SC_pid_process!=requested_pid)
		return ErrorCode(TErrorUnlockCS, "[cs::unlock] Error the process requesting the unlocking of the critical section is not its owner. Shutdown the aplicatiom.");

	// Change estate lock.
	SC_Locked = false;
	SC_pid_process = 0;

	// Check if there are a process waiting to enter in the SC
	if (fifo_is_empty()==false)
	{
		TSincroRequest pending_request = pop_pending_request();

		// Lock SC and send request Done notification.
		// Change estate lock.
		SC_Locked = true;
		SC_pid_process = pending_request.pid;
		num_transactions++;
	}

	printDebugMsg("[CS:unlock] End.\n");

	return(TOk);
}



/****************************************************************************************/
/* Function name:	init_sc_sincronization												*/
/* Description: 	Initializes the critical section synchronization management system. */
/* Parameters:		None													            */
/* Returns:			Nothing. 															*/
/****************************************************************************************/
void init_sc_sincronization()
{
	printDebugMsg("[CS:init_sc_sincronization] Start.\n");

	/* Initializes CS state */
	SC_Locked = false;		// Critical section free
	SC_pid_process = 0;		// Process pid who is inside the critical section

	/* Initializes Fifo pending request structure */
	init_pending_request_fifo();

	printDebugMsg("[CS:init_sc_sincronization] End.\n");

}



/* Management fifo queue for pending sincronization request. */

/******************************************************************************/
/* Function name:	init_pending_request_fifo												*/
/* Description: 	Init PendingRequests queue variables 					.			*/
/* Parameters:		None.																			*/
/* Returns:			Nothing. 																	*/
/******************************************************************************/

void init_pending_request_fifo()
{
	printDebugMsg("[CS:init_pending_request_fifo] Start.\n");

	PendingRequests.Front = PendingRequests.Back = PendingRequests.Size = 0;

	printDebugMsg("[CS:init_pending_request_fifo] End.\n");
}



/******************************************************************************/
/* Function name:	push_pending_request									  */
/* Description: 	Insert a pending request to the front of the queue.       */
/* Parameters:		The pending sincronization request.						  */
/* Returns:			Nothing. 												  */
/******************************************************************************/

void push_pending_request(TSincroRequest request)
{
	printDebugMsg("[CS:push_pending_request] Start.\n");

	if (fifo_is_full())
		Error("[cs::push_pending_request] Error pending requests queue is full.");

	char Msg[256];
	sprintf(Msg,"[cs::push_pending_request] Push on %d (%d)-> Process: %d Type: %d.\n", PendingRequests.Front, PendingRequests.Size+1, request.pid, request.type);
	printDebugMsg(Msg);

	PendingRequests.Requests[PendingRequests.Front] = request;
	PendingRequests.Front = (PendingRequests.Front+1)%DMaxPendingRequests;
	PendingRequests.Size++;

	printDebugMsg("[CS:push_pending_request] End.\n");
}



/******************************************************************************/
/* Function name:	pop_pending_request										*/
/* Description: 	Removes a pending request from the back of the queue			*/
/* Parameters:		None.																			*/
/* Returns:			The pending sincronization request									*/
/******************************************************************************/

TSincroRequest pop_pending_request()
{
	TSincroRequest request;

	printDebugMsg("[CS:pop_pending_request] Start.\n");

	if (fifo_is_empty())
		Error("[cs::pop_pending_request] Error pending requests queue is empty.");

	char Msg[256];
	sprintf(Msg,"[cs::pop_pending_request] Pop from %d (%d)-> Process: %d Type: %d.\n", PendingRequests.Back , PendingRequests.Size, PendingRequests.Requests[PendingRequests.Back].pid, PendingRequests.Requests[PendingRequests.Back].type);
	printDebugMsg(Msg);

	request = PendingRequests.Requests[PendingRequests.Back];
	PendingRequests.Back = (PendingRequests.Back+1)%DMaxPendingRequests;
	PendingRequests.Size--;

	printDebugMsg("[CS:pop_pending_request] End.\n");
	
	return(request);
}
/******************************************************************************/
/* Function name:	remove_pending_request							   		  */
/* Description: 	Removes a pending request from the queue			      */
/* Parameters:		removed_pid: pid of the pending request to be removed	  */
/* Returns:			TErrorRequestNotFound error if request not found          */
/******************************************************************************/
TError remove_pending_request(pid_t removed_pid)
{
	printDebugMsg("[CS:remove_pending_request] Start.\n");

	/* Search for a pending request for the process. */
	int next = PendingRequests.Back;
	while (PendingRequests.Requests[next].pid!=removed_pid && next!=(PendingRequests.Front+1))
		next = (next+1)%DMaxPendingRequests;

	/* Remove the request, compacting the stack */
	if (next!=(PendingRequests.Front+1)) {
		// Request found -> Remove it.
		while (next!=(PendingRequests.Front+1)) {
			PendingRequests.Requests[next] = PendingRequests.Requests[next+1];
			next = (next+1)%DMaxPendingRequests;
		}
		PendingRequests.Front--;
		PendingRequests.Size--;

		return TOk;
	}

	printDebugMsg("[CS:remove_pending_request] End.\n");

	return TErrorRequestNotFound;
}
	


/******************************************************************************/
/* Function name:	fifo_is_full																*/
/* Description: 	¿Is the fifo queue full?									.			*/
/* Parameters:		None.																			*/
/* Returns:			True if the queue is full and false else							*/
/******************************************************************************/
	
bool fifo_is_full()
{
	if (PendingRequests.Size==DMaxPendingRequests)
		return true;
	else 
		return false;
}



/******************************************************************************/
/* Function name:	fifo_is_empty																*/
/* Description: 	¿Is the fifo queue empty?									.			*/
/* Parameters:		None.																			*/
/* Returns:			True if the queue is empty and false else							*/
/******************************************************************************/

bool fifo_is_empty()
{
	if (PendingRequests.Size==0)
		return true;
	else 
		return false;
}

