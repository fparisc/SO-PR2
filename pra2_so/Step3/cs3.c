#include <unistd.h>
#include <stdio.h>
#include <stdbool.h>

#include "cs3.h"

#include <time.h>

#include "trans.h"
#include "errors.h"

/* Global variables */
bool SC_Locked[CMaxAccounts];
int  SC_pid_process[CMaxAccounts];
TFifoQueue PendingRequests;
int num_transactions=0;


/******************************************************************************/
/* Function name:	init_critical_section									  */
/* Description: 	Inicialize critical sections and global variables		  */
/* Parameters:		None.													  */
/* Returns:			Nothing. 												  */
/******************************************************************************/

void init_critical_sections()
{
	for (int i = 0; i < CMaxAccounts; i++)
	{
		SC_Locked[i] = false;
		SC_pid_process[i] = 0;
	}
	
	init_pending_request_fifo();
}


/******************************************************************************/
/* Function name:	free_critical_section									  */
/* Description: 	Frees the critical section (child process)                */
/* Parameters:		None.													  */
/* Returns:			Nothing. 												  */
/******************************************************************************/
void free_critical_sections()
{
	printDebugMsg("[CS:free_critical_section] Start.\n");

	for (int i = 0; i < CMaxAccounts; i++)
	{
		SC_Locked[i] = false;
		SC_pid_process[i] = 0;
	}

	printDebugMsg("[CS:free_critical_section] end.\n");
}

/********************************************************************************/
/* Function name:	lock_critical_section								  	    */
/* Description: 	Sends request to lock the critical section 					*/
/* Parameters:		None.														*/
/* Returns:			Nothing. 													*/
/********************************************************************************/

void lock_critical_section(int sc)
{
	TSincroRequest request;

	request.sc = sc;
	request.pid = getpid();
	request.type = ELock;
	lock(request);
}



/******************************************************************************/
/* Function name:	unlock_critical_section									  */
/* Description: 	Sends request to unlock the critical section 			  */
/* Parameters:		None.													  */
/* Returns:			Nothing. 												  */
/******************************************************************************/

void unlock_critical_section(int sc)
{
	TSincroRequest request;

	request.sc = sc;
	request.pid = getpid();
	request.type = EUnlock;
	unlock(request);
}



/******************************************************************************/
/* Function name:	lock													  */
/* Description: 	Implements critical section lock, changing status and     */
/*					and sends the confirmation message 						  */
/* Parameters:		Sincronization request and requested process pipe out     */
/* Returns:			Nothing. 												  */
/******************************************************************************/

void lock(TSincroRequest request)
{
	if (SC_Locked[request.sc-1]) {
		push_pending_request(request);

		// Wait until request is done
		while (SC_pid_process[request.sc-1]!=request.pid)
		{
			struct timespec pause_time, pause_remaining;
			pause_time.tv_sec = 0;
			pause_time.tv_nsec = 1000;

			nanosleep(&pause_time, &pause_remaining);
		}
	}
	else
	{
		// Change estate lock.
		SC_Locked[request.sc-1] = true;
		SC_pid_process[request.sc-1] = request.pid;
		num_transactions++;
	}
}
			 
			 

/******************************************************************************/
/* Function name:	unlock													  */
/* Description: 	Implements critical section unlock, changin status and.	  */
/*						and sending confirmation message         			  */
/* Parameters:		Synchronization request									  */
/* Returns:			Nothing. 												  */
/******************************************************************************/
			 
void unlock(TSincroRequest request)
{
	// Change estate lock.
	SC_Locked[request.sc-1] = false;
	SC_pid_process[request.sc-1] = 0;

	if (fifo_is_empty()==false)
	{
		TSincroRequest blocked_request;

		blocked_request = pop_pending_request();
		lock(blocked_request);
	}
}


/* Managment fifo queue for pending sincronization request. */

/******************************************************************************/
/* Function name:	init_pending_request_fifo								  */
/* Description: 	Init PendingRequests queue variables 					. */
/* Parameters:		None.													  */
/* Returns:			Nothing. 												  */
/******************************************************************************/

void init_pending_request_fifo()
{
	PendingRequests.Front = PendingRequests.Back = PendingRequests.Size = 0;
}



/******************************************************************************/
/* Function name:	push_pending_request									  */
/* Description: 	Insert a pending request to the front of the queue		  */
/* Parameters:		The pending sincronization request.						  */
/* Returns:			Nothing. 												  */
/******************************************************************************/

void push_pending_request(TSincroRequest request)
{
	if (fifo_is_full())
		Error("[cs3::push_pending_request] Error pending requests queue is full.");
	
	PendingRequests.Requests[PendingRequests.Front] = request;
	PendingRequests.Front = (PendingRequests.Front+1)%CMaxPendingRequests;
	PendingRequests.Size++;
	
}



/******************************************************************************/
/* Function name:	pop_pending_request										  */
/* Description: 	Removes a pending request from the back of the queue      */
/* Parameters:		None.													  */
/* Returns:			The pending sincronization request						  */
/******************************************************************************/

TSincroRequest pop_pending_request()
{
	TSincroRequest request;
	
	if (fifo_is_empty())
		Error("[cs3::pop_pending_request] Error pending requests queue is empty.");
	
	request = PendingRequests.Requests[PendingRequests.Back];
	PendingRequests.Back = (PendingRequests.Back+1)%CMaxPendingRequests;
	PendingRequests.Size--;
	
	return(request);
}
	
	

/******************************************************************************/
/* Function name:	fifo_is_full																*/
/* Description: 	¿Is the fifo queue full?									.			*/
/* Parameters:		None.																			*/
/* Returns:			True if the queue is full and false else							*/
/******************************************************************************/
	
bool fifo_is_full()
{
	if (PendingRequests.Size==CMaxPendingRequests)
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

