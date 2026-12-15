//
// Created by Nando on 02/10/2026.
//

#ifndef PROC_TRANS_H
#define PROC_TRANS_H

/* Constants Definitions */
#define		DRandomTransactionTime true

/* Global variables */

/* Functions prototypes*/
int process_transactions(char *filename, long int *local_balance);
void show_help(char *err_message);

#endif //PROC_TRANS_H
