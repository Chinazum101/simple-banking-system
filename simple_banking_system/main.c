#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_TRANSACTIONS 50  /* Maximum number of transactions we can store */

/* --- Transaction Structure ---
   Stores info about a single transaction (deposit or withdrawal) */
typedef struct
{
    char type[20];        /* Type of transaction: "Deposit" or "Withdrawal" */
    double amount;        /* How much money was involved */
    double balanceAfter;  /* What the balance was after this transaction */
} Transaction;

/* --- Account Structure ---
   Stores all information about the user's bank account */
typedef struct
{
    long long accountNumber;          /* 10-digit account number */
    char accountHolder[100];          /* Full name of the account owner */
    double balance;                   /* Current account balance */
    int pin;                          /* 4-digit security PIN */
    Transaction history[MAX_TRANSACTIONS]; /* Array of past transactions */
    int transactionCount;             /* How many transactions have been made */
} Account;

/* --- Function Declarations (Prototypes) ---
   Telling the compiler about all our functions before we define them */
void displayMenu();
void depositMoney(Account *acc);
void withdrawMoney(Account *acc);
void checkBalance(const Account *acc);
void createAccount(Account *acc);
void clearInputBuffer();
int verifyPIN(const Account *acc);
void addTransaction(Account *acc, const char *type, double amount);
void viewTransactionHistory(const Account *acc);

/* ============================================================
   MAIN FUNCTION - Entry point of the program
   ============================================================ */
int main()
{
    char secretCode[20]="*1111#";
    Account userAccount;
    int choice;

    printf("To use our banking system, enter our bank's USSD code:.\n");
    /*Banking Code Query*/

    fgets(secretCode, sizeof(secretCode), stdin);
    secretCode[strcspn(secretCode, "\n")] = 0;
    printf("==================================================\n");
    if(strcmp(secretCode, "*1111#")==0)
    {
        printf("WELCOME TO SIMPLE BANKING SYSTEM BY GROUP 4\n");
        printf("=================================================="
               "\n\n");

    }
    else
    {
        printf("Incorrect Secret Code");
        return 0;
    }

    /* Set up the account before anything else */
    printf("Let's set up your account first.\n");
    createAccount(&userAccount);

    /* Main program loop - keeps running until user chooses Exit */
    while (1)
    {
        displayMenu();
        printf("Enter your choice (1-5): ");
        scanf("%d", &choice);
        clearInputBuffer();

        /* PIN verification required for options 1-4 (not Exit) */
        if (choice >= 1 && choice <= 4)
        {
            int pinAttempts = 0;       /* Track how many times user has tried */
            int pinVerified = 0;       /* Flag: 1 = correct PIN, 0 = wrong */

            /* Allow up to 3 PIN attempts */
            while (pinAttempts < 3)
            {
                printf("\nEnter PIN to continue: ");

                if (verifyPIN(&userAccount))
                {
                    pinVerified = 1;   /* Correct PIN - set flag and exit loop */
                    break;
                }
                else
                {
                    pinAttempts++;
                    if (pinAttempts < 3)
                    {
                        /* Still has attempts left - show how many remain */
                        printf("Incorrect PIN! Try again. (%d attempt(s) left)\n", 3 - pinAttempts);
                    }
                    else
                    {
                        /* Used all 3 attempts */
                        printf("Incorrect PIN! Access denied. Too many failed attempts.\n");
                    }
                }
            }

            /* If PIN was never verified, go back to menu */
            if (!pinVerified)
            {
                printf("\nPress Enter to continue...");
                getchar();
                continue;
            }
        }

        /* Execute the chosen menu option */
        switch (choice)
        {
        case 1:
            depositMoney(&userAccount);
            break;
        case 2:
            withdrawMoney(&userAccount);
            break;
        case 3:
            checkBalance(&userAccount);
            break;
        case 4:
            viewTransactionHistory(&userAccount);
            break;
        case 5:
            /* Exit the program */
            printf("\n========================================\n");
            printf("Thank you for using our banking system!\n");
            printf("Goodbye!\n");
            printf("========================================\n");
            return 0;
        default:
            printf("\nInvalid choice! Please select 1-5.\n");
        }

        printf("\nPress Enter to continue...");
        getchar();
    }

    return 0;
}

/* ============================================================
   clearInputBuffer - Clears leftover characters from input
   Called after scanf() to prevent input bugs
   ============================================================ */
void clearInputBuffer()
{
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

/* ============================================================
   displayMenu - Prints the main menu options to the screen
   ============================================================ */
void displayMenu()
{
    printf("\n----------------------------------------\n");
    printf("              MAIN MENU\n");
    printf("----------------------------------------\n");
    printf("1. Deposit Money\n");
    printf("2. Withdraw Money\n");
    printf("3. Check Account Balance\n");
    printf("4. View Transaction History\n");
    printf("5. Exit\n");
    printf("----------------------------------------\n");
}

/* ============================================================
   createAccount - Sets up a brand new bank account
   Takes a pointer to an Account so it can fill in the details
   ============================================================ */
void createAccount(Account *acc)
{
    int pin1, pin2;  /* Used to collect and confirm the PIN */

    printf("\n--- Account Setup ---\n");

    /* Get a valid 10-digit account number */
    printf("Enter Account Number: ");
    scanf("%lld", &acc->accountNumber);

    /* Keep asking until a valid 10-digit number is entered */
    while (acc->accountNumber < 1000000000 || acc->accountNumber > 9999999999)
    {
        printf("All account numbers must be 10 digits.\n");
        printf("Please enter Account Number again: ");
        scanf("%lld", &acc->accountNumber);
    }

    printf("Account number created!\n");
    clearInputBuffer();  /* Clear buffer before using fgets */

    /* Get the account holder's full name */
    printf("Enter Account Holder Name: ");
    fgets(acc->accountHolder, sizeof(acc->accountHolder), stdin);
    acc->accountHolder[strcspn(acc->accountHolder, "\n")] = 0; /* Remove newline */

    /* PIN setup loop - keeps going until a valid, confirmed PIN is set */
    while (1)
    {
        printf("Set a 4-digit PIN: ");
        scanf("%d", &pin1);
        clearInputBuffer();

        /* Validate that PIN is exactly 4 digits */
        if (pin1 < 1000 || pin1 > 9999)
        {
            printf("PIN must be exactly 4 digits. Try again.\n");
            continue;
        }

        /* Ask user to confirm the PIN */
        printf("Confirm PIN: ");
        scanf("%d", &pin2);
        clearInputBuffer();

        if (pin1 != pin2)
        {
            printf("PINs do not match! Try again.\n");
        }
        else
        {
            acc->pin = pin1;  /* Save the PIN to the account */
            printf("PIN set successfully!\n");
            break;
        }
    }

    /* Initialize balance and transaction count to zero */
    acc->balance = 0.0;
    acc->transactionCount = 0;

    /* Confirm account creation with a summary */
    printf("\nAccount created successfully!\n");
    printf("  Account Number: %lld\n", acc->accountNumber);
    printf("  Account Holder: %s\n", acc->accountHolder);
    printf("  Initial Balance: $%.2f\n", acc->balance);
}

/* ============================================================
   verifyPIN - Checks if the entered PIN matches the account PIN
   Returns 1 if correct, 0 if wrong
   ============================================================ */
int verifyPIN(const Account *acc)
{
    int enteredPIN;
    scanf("%d", &enteredPIN);
    clearInputBuffer();
    return enteredPIN == acc->pin;  /* Returns 1 (true) if match, 0 (false) if not */
}

/* ============================================================
   addTransaction - Records a transaction in the account history
   If history is full, it shifts old records and adds the new one
   ============================================================ */
void addTransaction(Account *acc, const char *type, double amount)
{
    if (acc->transactionCount < MAX_TRANSACTIONS)
    {
        /* Space available - add transaction at the next open slot */
        Transaction *t = &acc->history[acc->transactionCount];
        strncpy(t->type, type, sizeof(t->type) - 1);
        t->type[sizeof(t->type) - 1] = '\0';  /* Ensure null termination */
        t->amount = amount;
        t->balanceAfter = acc->balance;
        acc->transactionCount++;
    }
    else
    {
        /* History is full - shift all records left by 1 to make room */
        for (int i = 0; i < MAX_TRANSACTIONS - 1; i++)
        {
            acc->history[i] = acc->history[i + 1];
        }
        /* Add the new transaction at the last slot */
        Transaction *t = &acc->history[MAX_TRANSACTIONS - 1];
        strncpy(t->type, type, sizeof(t->type) - 1);
        t->type[sizeof(t->type) - 1] = '\0';
        t->amount = amount;
        t->balanceAfter = acc->balance;
    }
}

/* ============================================================
   depositMoney - Handles depositing money into the account
   ============================================================ */
void depositMoney(Account *acc)
{
    double amount;

    printf("\n--- Deposit Money ---\n");
    printf("Current Balance: $%.2f\n", acc->balance);
    printf("Enter amount to deposit: $");

    /* Validate that input is actually a number */
    if (scanf("%lf", &amount) != 1)
    {
        printf("\nInvalid input! Deposit failed.\n");
        clearInputBuffer();
        return;
    }
    clearInputBuffer();

    if (amount <= 0)
    {
        /* Reject zero or negative deposits */
        printf("\nInvalid amount! Please enter a positive value.\n");
    }
    else
    {
        /* Add the amount to balance and record the transaction */
        acc->balance += amount;
        addTransaction(acc, "Deposit", amount);
        printf("\nDeposit successful!\n");
        printf("  Amount Deposited: $%.2f\n", amount);
        printf("  New Balance:      $%.2f\n", acc->balance);
    }
}

/* ============================================================
   withdrawMoney - Handles withdrawing money from the account
   ============================================================ */
void withdrawMoney(Account *acc)
{
    double amount;

    printf("\n--- Withdraw Money ---\n");
    printf("Current Balance: $%.2f\n", acc->balance);
    printf("Enter amount to withdraw: $");

    /* Validate that input is actually a number */
    if (scanf("%lf", &amount) != 1)
    {
        printf("\nInvalid input! Withdrawal failed.\n");
        clearInputBuffer();
        return;
    }
    clearInputBuffer();

    if (amount <= 0)
    {
        /* Reject zero or negative withdrawals */
        printf("\nInvalid amount! Please enter a positive value.\n");
    }
    else if (amount > acc->balance)
    {
        /* Reject if user doesn't have enough funds */
        printf("\nInsufficient funds!\n");
        printf("  Your balance: $%.2f\n", acc->balance);
        printf("  Requested:    $%.2f\n", amount);
    }
    else
    {
        /* Deduct amount from balance and record the transaction */
        acc->balance -= amount;
        addTransaction(acc, "Withdrawal", amount);
        printf("\nWithdrawal successful!\n");
        printf("  Amount Withdrawn:  $%.2f\n", amount);
        printf("  Remaining Balance: $%.2f\n", acc->balance);
    }
}

/* ============================================================
   checkBalance - Displays the current account balance
   ============================================================ */
void checkBalance(const Account *acc)
{
    printf("\n--- Account Balance ---\n");
    printf("Account Number: %lld\n", acc->accountNumber);
    printf("Account Holder: %s\n", acc->accountHolder);
    printf("----------------------------------------\n");
    printf("Current Balance: $%.2f\n", acc->balance);
    printf("----------------------------------------\n");
}

/* ============================================================
   viewTransactionHistory - Shows all past transactions
   ============================================================ */
void viewTransactionHistory(const Account *acc)
{
    printf("\n--- Transaction History ---\n");
    printf("Account: %s (#%lld)\n", acc->accountHolder, acc->accountNumber);
    printf("----------------------------------------\n");

    if (acc->transactionCount == 0)
    {
        /* No transactions have been made yet */
        printf("No transactions yet.\n");
    }
    else
    {
        /* Print table header */
        printf("%-5s %-12s %-12s %-12s\n", "#", "Type", "Amount", "Balance");
        printf("----------------------------------------\n");

        /* Loop through and print each transaction */
        for (int i = 0; i < acc->transactionCount; i++)
        {
            const Transaction *t = &acc->history[i];
            printf("%-5d %-12s $%-11.2f $%-11.2f\n",
                   i + 1, t->type, t->amount, t->balanceAfter);
        }
    }

    printf("----------------------------------------\n");
    printf("Total Transactions: %d\n", acc->transactionCount);
}
