/**********************************************
*  Filename: bank_manager.c
*  Author: Ethan Zimmer
*  Date: 12/3/2026
***********************************************/

#include "bank_manager.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_BUF 128
#define MAX_ACCOUNTS 10

static account_t accounts[MAX_ACCOUNTS];

static char buffer[MAX_BUF];

static int num_accounts = 0;


static account_t* get_account(const int acc_num)
{
    for (int i = 0; i < MAX_ACCOUNTS; i++)
    {
        if (accounts[i].acc_num == acc_num)
        {
            return &accounts[i];
        }
    }
    return NULL;
}


extern int query_account(const int acc_num)
{
    if (get_account(acc_num) != NULL)
    {
        return 0;
    }
    return 1;
}


extern int add_account(const int acc_num)
{
    if (num_accounts == MAX_ACCOUNTS)
    {
        printf("Maximum number of accounts reached.\n");
        return 1;
    }

    const account_t acc = {
        .acc_num = acc_num,
        .balance = 0
    };

    accounts[num_accounts] = acc;

    num_accounts++;

    return 0;
}


extern int init_accounts()
{
    // Open accounts file
    FILE* f = fopen("accounts.csv", "r");
    if (f == NULL)
    {
        printf("No accounts file found. No accounts will be loaded\n");
        return 0;
    }

    // Iterate over file
    int n = 0;
    while (fgets(buffer, sizeof(buffer), f) != NULL)
    {
        if (n == MAX_ACCOUNTS)
        {
            printf("Maximum number of accounts reached. File read stopping.\n");
            break;
        }

        // Strip return and new line
        buffer[strcspn(buffer, "\r\n")] = '\0';

        // Reset cursor
        char* cursor = buffer;

        // Get values from csv
        const char* acc_num = strsep(&cursor, ",");
        const char* bal = strsep(&cursor, ",");
        if (acc_num == NULL || bal == NULL)
        {
            perror("bad csv");
            continue;
        }

        // Check if empty acco
        if (*acc_num == '0')
        {
            continue;
        }

        // Create account struct
        const account_t acc = {
            .acc_num = atoi(acc_num),
            .balance = atof(bal)
        };

        accounts[n] = acc;

        n++;
    }
    num_accounts = n;

    fclose(f);
    return 0;
}


extern int save_accounts()
{
    // Open accounts file
    FILE* f = fopen("accounts.csv", "w");
    if (f == NULL)
    {
        perror("accounts file");
        return 1;
    }

    // Write accounts to file
    for (int i = 0; i < MAX_ACCOUNTS; i++)
    {
        fprintf(f, "%d,%f\n", accounts[i].acc_num, accounts[i].balance);
    }

    fclose(f);
    return 0;
}


extern int deposit(const int acc_num, const float amount, float* new_balance)
{
    account_t* acc = get_account(acc_num);
    if (acc == NULL) return 1;

    acc->balance += amount;

    *new_balance = acc->balance;

    return 0;
}

extern int withdraw(const int acc_num, const float amount, float* new_balance)
{
    account_t* acc = get_account(acc_num);
    if (acc == NULL) return 1;

    if (acc->balance < amount)
    {
        *new_balance = acc->balance;
        return 1;
    }

    acc->balance -= amount;

    *new_balance = acc->balance;

    return 0;
}


extern int balance(const int acc_num, float* balance)
{
    const account_t* acc = get_account(acc_num);
    if (acc == NULL) return 1;

    *balance = acc->balance;

    return 0;
}