/*
 * trans.h
 */

#ifndef TRANS_H_
#define TRANS_H_


/* Constant Definitions */
#define  CMaxAccounts 10
#define  CMaxAmount 100


/* Constant Definitions */
#define 	CBalanceFieldSize sizeof(int)


/* Structures and types */
typedef enum { EQuery, EUpdate } TTransOperation;


/* Functions prototypes*/
void reset_accounts();
long int get_accounts_balance();
void print_accounts();

#endif /* TRANS_H_ */
