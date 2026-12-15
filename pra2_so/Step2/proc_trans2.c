#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <sys/types.h>
#include <fcntl.h>
#include <sys/time.h>
#include <unistd.h>

#include "proc_trans2.h"
#include "trans.h"
#include "shm_emul.h"
#include "cs.h"
#include "errors.h"


int main(int argc, char *argv[])
{
	char msg[DMAXSTR];
	int a, num_transactions=0, transactions=0;
	long int init_balance, end_balance, expected_balance, balance=0, total_balance=0;
	double total_time=0;
	
	if (argc<2)
	{
		show_help("proc_trans: Missing Arguments");
		exit(1);
	}

	sprintf(msg,"[proc_trans:main] Starting child process %d to proces %s transactions file.\n",getpid(),argv[1]);
	printDebugMsg(msg);
	
	// Init emulation for shared memory.
	init_shm_emulation();

	init_balance = get_accounts_balance();
	for (a=1;a<argc;a++)
	{
		struct timeval begin_time, end_time, slapsed_time;
		
		gettimeofday(&begin_time,NULL);
		
		transactions = process_transactions(argv[a], &balance);
		total_balance += balance;
		num_transactions += transactions;

		gettimeofday(&end_time,NULL);
		
		// Calculated time required for processing file.
		slapsed_time.tv_sec = end_time.tv_sec - begin_time.tv_sec;
		slapsed_time.tv_usec = end_time.tv_usec - begin_time.tv_usec;
		if (slapsed_time.tv_usec<0)
		{
			slapsed_time.tv_sec--;
			slapsed_time.tv_usec += 1000000;
		}
		sprintf(msg,"[%d]\tProcessed %d transactions from %s transaction file with a balance of %ld in %lf seconds.", getpid(), transactions, argv[a], balance, (double)slapsed_time.tv_sec + ((double)slapsed_time.tv_usec/1000000));
		printMessage(msg,COLOR_CYAN_B);
		
		// Calculate total required time.
		total_time += (double)slapsed_time.tv_sec + ((double)slapsed_time.tv_usec/1000000);
	}
	
	end_balance = get_accounts_balance();
	expected_balance = init_balance+total_balance;

	free_critical_section();
	end_shm_emulation();

	if (argc>2)
	{
		printMessage("+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++", COLOR_CYAN_B);
		sprintf(msg, "Summary processing of transations files for process %d.",getpid());
		printMessage(msg,"");
		printMessage("+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++", COLOR_CYAN_B);
		sprintf(msg, "[%d]\tInit accounts balance: %ld.",getpid(),init_balance);
		printMessage(msg, COLOR_CYAN_B);
	}
	sprintf(msg, "[%d]\tNumber of Transactions: %d  Total transactions: %ld.",getpid(), num_transactions, total_balance);
	printMessage(msg, COLOR_CYAN_B);
	if (argc>2)
	{
		sprintf(msg, "[%d]\tFinal accounts balance: %ld (expected: %ld).",getpid(),end_balance, expected_balance);
		printMessage(msg, COLOR_CYAN_B);
		sprintf(msg, "     \tTime Required %lf.",total_time);
		printMessage(msg, COLOR_CYAN_B);
		printMessage("+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++", COLOR_CYAN_B);
	}

	sprintf(msg,"[proc_trans:main] Finish child process %d to proces %s transactions file.\n",getpid(),argv[1]);
	printDebugMsg(msg);
	
	exit(EXIT_SUCCESS);
}


/******************************************************************************/
/* Function name:	process_transactions									  */
/* Description:	Reads and process all trasactions from the file				  */
/* Parameters:	The path of the transaction file						      */
/*				The total balance of file transactions operations (output par)*/
/******************************************************************************/

int process_transactions(char *filename, long int *local_balance)
{
	int opr_account, opr_amount; 
	TTransOperation opr_type;
	int trans_file;
	int noend, x, balance, local_transactions;
	char buffer[DMAXSTR], msg[DMAXSTR];

#ifdef DRandomTransactionTime
	srand(getpid());
#endif

	trans_file = open(filename, O_RDONLY, 0640);
	if (trans_file<0)
		Error("[proc_trans::process_transactions] Error open transactions file.");

	// Inicialize critical section protocol.
	init_critical_section();

	// Read Transactions file and process operations.
	(*local_balance) = 0;
	local_transactions = 0;
	do
	{
		// Read line.
		x=0;
		while((noend=read(trans_file,&buffer[x],1))!=0 && buffer[x++]!='\n');
		
		if (noend==0)
			break;
		
		buffer[x]='\n';
				
		if (sscanf(buffer,"%d %d %d",&opr_account, (int*) &opr_type, &opr_amount)<3)
			Error("[proc_trans::process_transactions] Error in format transactions file.");
		local_transactions++;

		sprintf(msg,"[proc_trans::process_transactions] Processing Transaction %d => Account: %d  Type: %d  Amount: %d.\n",local_transactions, opr_account, opr_type, opr_amount);
		printDebugMsg(msg);

		switch(opr_type)
		{
			case EQuery:
				// Read account balance
				if (opr_account<=CMaxAccounts)
				{
					lock_critical_section();
					balance = read_shm((opr_account-1)*CBalanceFieldSize);
					unlock_critical_section();
				}
				break;
			
			case EUpdate:
				// Update account 
				if (opr_account<=CMaxAccounts)
				{
					lock_critical_section();
					// read balance account.
					balance = read_shm((opr_account-1)*CBalanceFieldSize);
					// Update local balance account.
					balance += opr_amount;
					// Rewrite shm balance account.
					write_shm((opr_account-1)*CBalanceFieldSize, balance);
					unlock_critical_section();
					(*local_balance) += opr_amount;
				}
				break;
				
			default:
				Error("[proc_trans::process_transactions] Error in operation type.");
		}
		printDebugMsg("[proc_trans::process_transactions] Transaction Done.\n");

#ifdef DRandomTransactionTime
		usleep(rand()%100);
#endif

	}
	while(noend);

	close(trans_file);

	return local_transactions;
}


/******************************************************************************/
/* Function name:		show_help																*/
/* Description:     	Shows the Error message and the program usage 				*/
/*							instructions															*/
/* Parameters:    	The Error message.													*/
/******************************************************************************/

void show_help(char *err_message)
{
	printMessage(err_message, COLOR_YELLOW);
	printMessage("Usage: proc_trans Trans_filename1 { Trans_filename2 ... Trans_filenameN }", COLOR_YELLOW);
}
