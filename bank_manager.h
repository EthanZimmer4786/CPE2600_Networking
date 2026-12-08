/**********************************************
*  Filename: bank_manager.h
*  Author: Ethan Zimmer
*  Date: 12/3/2026
***********************************************/

#ifndef CPE2600_BANK_MANAGER_H
#define CPE2600_BANK_MANAGER_H

typedef struct
{
    int acc_num;
    float balance;
} account_t;

extern int init_accounts(void);

extern int save_accounts(void);

extern int deposit(int acc_num, float amount, float* new_balance);

extern int withdraw(int acc_num, float amount, float* new_balance);

extern int balance(int acc_num, float* balance);

extern int query_account(int acc_num);

extern int add_account(int acc_num);

#endif //CPE2600_BANK_MANAGER_H
