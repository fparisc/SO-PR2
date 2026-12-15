#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <sys/time.h>

#include "trans.h"
#include "shm_emul.h"
#include "errors.h"



/******************************************************************************/
/* Function name:	reset_accounts																*/
/* Description:	Reset accounts shm to 0 												*/
/* Parameters:		None.																			*/
/******************************************************************************/

void reset_accounts()
{
	reset_shm(CMaxAccounts*CBalanceFieldSize);
}


/******************************************************************************/
/* Function name:	get_accounts_balance														*/
/* Description:	Calculates the total balance of all accounts. 					*/
/* Parameters:		None.																			*/
/* Returns:			Accounts total balance													*/
/******************************************************************************/

long int get_accounts_balance()
{
	int x;
	long int balance=0;
	
	for (x=0;x<CMaxAccounts;x++)
		balance += read_shm(x*CBalanceFieldSize);
			
	return balance;
}



/******************************************************************************/
/* Function name:	print_accounts																*/
/* Description:	Prints the all the accounts from shm			 					*/
/* Parameters:		None.																			*/
/* Returns:			Nothing. 																	*/
/******************************************************************************/

void print_accounts()
{
	int x;
	long int balance;
	char msg[DMAXSTR];
	
	for (x=0;x<CMaxAccounts;x++)
	{
		balance = read_shm(x*CBalanceFieldSize);
		sprintf(msg, "Account %d -> %ld.",x+1,balance);
		printMessage(msg, COLOR_BLUE);
	}	
}

