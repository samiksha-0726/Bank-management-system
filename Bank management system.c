#include<stdio.h>
#include<string.h>
#include<time.h>
#include<conio.h>

void create_acc();
void deposit_money();
void withdraw_money();
void balance();
void transaction_history();
void save_transaction(int acc_no, char type[], float amount, float after_balance);

typedef struct
{
    char name[50];
    int acc_no;
    float balance;

} account;


typedef struct
{
    int acc_no;
    char type[20];
    float amount;
    float balance_after;
    char date_time[30];

} transaction;


void main()
{
    int choice;

    clrscr();

    do
    {
        printf("\n====================================");
        printf("\n     BANK MANAGEMENT SYSTEM");
        printf("\n====================================");

        printf("\n1. Create Account");
        printf("\n2. Deposit Money");
        printf("\n3. Withdraw Money");
        printf("\n4. Check Balance");
        printf("\n5. Transaction History");
        printf("\n6. Exit");

        printf("\n\nEnter Your Choice : ");
        scanf("%d", &choice);

        switch(choice)
        {
            case 1:
                create_acc();
                break;

            case 2:
                deposit_money();
                break;

            case 3:
                withdraw_money();
                break;

            case 4:
                balance();
                break;

            case 5:
                transaction_history();
                break;

            case 6:
                printf("\nThank You For Visiting...");
                break;

            default:
                printf("\nInvalid Choice");
        }

    } while(choice != 6);

    getch();
}


/* --------------------------------------------------------- */

void create_acc()
{
    account acc;

    FILE *file;

    file = fopen("account.dat", "ab");

    if(file == NULL)
    {
        printf("\nFile Cannot Open");
        return;
    }

    fflush(stdin);

    printf("\nEnter Your Name : ");
    gets(acc.name);

    printf("Enter Account Number : ");
    scanf("%d", &acc.acc_no);

    acc.balance = 0;

    fwrite(&acc, sizeof(acc), 1, file);

    fclose(file);

    printf("\nAccount Created Successfully");
}


/* --------------------------------------------------------- */

void deposit_money()
{
    int acc_number;
    float deposit;

    int found = 0;

    account acc_read;

    FILE *file, *temp;

    file = fopen("account.dat", "rb");
    temp = fopen("temp.dat", "wb");

    if(file == NULL || temp == NULL)
    {
        printf("\nFile Error");
        return;
    }

    printf("\nEnter Account Number : ");
    scanf("%d", &acc_number);

    printf("Enter Deposit Amount : ");
    scanf("%f", &deposit);

    while(fread(&acc_read, sizeof(account), 1, file) == 1)
    {
	if(acc_read.acc_no == acc_number)
	{
    		acc_read.balance += deposit;

    		save_transaction(acc_number,
                     "Deposit",
                     deposit,
                     acc_read.balance);

    		found = 1;

    		printf("\nMoney Deposited Successfully");
	
                printf("\nUpdated Balance = %.2f",
                       acc_read.balance);
        }

        fwrite(&acc_read, sizeof(account), 1, temp);
    }

    fclose(file);
    fclose(temp);

    remove("account.dat");
    rename("temp.dat", "account.dat");

    if(found == 0)
    {
        printf("\nAccount Not Found");
    }
}

/* --------------------------------------------------------- */

void withdraw_money()
{
    int acc_number;
    float withdraw_amt;

    int found = 0;

    account acc_read;

    FILE *file, *temp;

    file = fopen("account.dat", "rb");
    temp = fopen("temp.dat", "wb");

    if(file == NULL || temp == NULL)
    {
        printf("\nFile Error");
        return;
    }

    printf("\nEnter Account Number : ");
    scanf("%d", &acc_number);

    printf("Enter Withdrawal Amount : ");
    scanf("%f", &withdraw_amt);

    while(fread(&acc_read, sizeof(account), 1, file) == 1)
    {
        if(acc_read.acc_no == acc_number)
        {
            found = 1;

            if(acc_read.balance >= withdraw_amt)
            {
                acc_read.balance -= withdraw_amt;

    		save_transaction(acc_number,
                     		"Withdrawal",
                     		withdraw_amt,
                     		acc_read.balance);

    		printf("\nWithdrawal Successful");
                printf("\nRemaining Balance = %.2f",
                        acc_read.balance);
            }
            else
            {
                printf("\nInsufficient Balance");
            }
        }

        fwrite(&acc_read, sizeof(account), 1, temp);
    }

    fclose(file);
    fclose(temp);

    remove("account.dat");
    rename("temp.dat", "account.dat");

    if(found == 0)
    {
        printf("\nAccount Not Found");
    }
}/* --------------------------------------------------------- */

void balance()
{
    int acc_number;

    account acc_read;

    FILE *file;

    file = fopen("account.dat", "rb");

    if(file == NULL)
    {
        printf("\nFile Cannot Open");
        return;
    }

    printf("\nEnter Account Number : ");
    scanf("%d", &acc_number);

    while(fread(&acc_read, sizeof(acc_read), 1, file))
    {
        if(acc_read.acc_no == acc_number)
        {
            printf("\nCurrent Balance = Rs. %.2f",
                   acc_read.balance);

            fclose(file);
            return;
        }
    }

    fclose(file);

    printf("\nAccount Not Found");
}


/* --------------------------------------------------------- */

void save_transaction(int acc_no,
                      char type[],
                      float amount,
                      float after_balance)
{
    transaction t;

    FILE *file;

    time_t now;

    struct tm *tm_info;

    t.acc_no = acc_no;

    strcpy(t.type, type);

    t.amount = amount;

    t.balance_after = after_balance;

    time(&now);

    tm_info = localtime(&now);

    strftime(t.date_time,
             sizeof(t.date_time),
             "%d-%m-%Y %H:%M:%S",
             tm_info);

    file = fopen("trans.dat", "ab");

    if(file == NULL)
    {
        printf("\nTransaction File Error");
        return;
    }

    fwrite(&t, sizeof(t), 1, file);

    fclose(file);
}


/* --------------------------------------------------------- */

void transaction_history()
{
    int acc_number;

    int found = 0;

    transaction t;

    FILE *file;

    printf("\nEnter Account Number : ");
    scanf("%d", &acc_number);

    file = fopen("trans.dat", "rb");

    if(file == NULL)
    {
        printf("\nNo Transaction File Found");
        return;
    }

    printf("\n==============================================");
    printf("\n         TRANSACTION HISTORY");
    printf("\n==============================================");

    printf("\n%-12s %-10s %-10s %-20s",
           "Type",
           "Amount",
           "Balance",
           "Date & Time");

    printf("\n----------------------------------------------");

    while(fread(&t, sizeof(t), 1, file))
    {
        if(t.acc_no == acc_number)
        {
            printf("\n%-12s %-10.2f %-10.2f %-20s",
                   t.type,
                   t.amount,
                   t.balance_after,
                   t.date_time);

            found++;
        }
    }

    fclose(file);

    if(found == 0)
    {
        printf("\nNo Transactions Found");
    }
    else
    {
        printf("\n----------------------------------------------");
        printf("\nTotal Transactions : %d", found);
    }
}