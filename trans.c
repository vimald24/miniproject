#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// structure definition
struct clientData
{
    unsigned int acctNum;
    char lastName[15];
    char firstName[10];
    double balance;
};

// function prototypes
unsigned int enterChoice(void);
void textFile(FILE *readPtr);
void updateRecord(FILE *fPtr);
void newRecord(FILE *fPtr);
void deleteRecord(FILE *fPtr);
void searchAccount(FILE *fPtr);
void displayAllAccounts(FILE *fPtr);
void accountStatistics(FILE *fPtr);
int getValidInteger(int min, int max);

int main()
{
    FILE *cfPtr;
    unsigned int choice;

    // open existing file or create new file
    if ((cfPtr = fopen("credit.dat", "rb+")) == NULL)
    {
        cfPtr = fopen("credit.dat", "wb+");

        if (cfPtr == NULL)
        {
            printf("File could not be created.\n");
            exit(EXIT_FAILURE);
        }

        // create 100 blank records
        struct clientData blankClient = {0, "", "", 0.0};

        for (int i = 0; i < 100; i++)
        {
            fwrite(&blankClient, sizeof(struct clientData), 1, cfPtr);
        }

        rewind(cfPtr);
    }

    // menu loop
    while ((choice = enterChoice()) != 8)
    {
        switch (choice)
        {
        case 1:
            textFile(cfPtr);
            break;

        case 2:
            updateRecord(cfPtr);
            break;

        case 3:
            newRecord(cfPtr);
            break;

        case 4:
            deleteRecord(cfPtr);
            break;

        case 5:
            searchAccount(cfPtr);
            break;

        case 6:
            displayAllAccounts(cfPtr);
            break;

        case 7:
            accountStatistics(cfPtr);
            break;

        default:
            printf("Invalid choice.\n");
            break;
        }
    }

    fclose(cfPtr);

    return 0;
}

// menu
unsigned int enterChoice(void)
{
    unsigned int menuChoice;

    printf("\n========== BANK ACCOUNT SYSTEM ==========\n");
    printf("1 - Store accounts into text file\n");
    printf("2 - Update an account\n");
    printf("3 - Add a new account\n");
    printf("4 - Delete an account\n");
    printf("5 - Search account by last name\n");
    printf("6 - Display all accounts\n");
    printf("7 - View account statistics\n");
    printf("8 - Exit\n");
    printf("=========================================\n");
    printf("Enter your choice: ");

    scanf("%u", &menuChoice);

    return menuChoice;
}

// create text file
void textFile(FILE *readPtr)
{
    FILE *writePtr;

    struct clientData client = {0, "", "", 0.0};

    if ((writePtr = fopen("accounts.txt", "w")) == NULL)
    {
        printf("File could not be opened.\n");
    }
    else
    {
        rewind(readPtr);

        fprintf(writePtr,
                "%-6s%-16s%-11s%10s\n",
                "Acct",
                "Last Name",
                "First Name",
                "Balance");

        while (fread(&client,
                     sizeof(struct clientData),
                     1,
                     readPtr) == 1)
        {
            if (client.acctNum != 0)
            {
                fprintf(writePtr,
                        "%-6u%-16s%-11s%10.2f\n",
                        client.acctNum,
                        client.lastName,
                        client.firstName,
                        client.balance);
            }
        }

        fclose(writePtr);

        printf("accounts.txt created successfully.\n");
    }
}

// update account
void updateRecord(FILE *fPtr)
{
    unsigned int account;

    double transaction;

    struct clientData client = {0, "", "", 0.0};

    printf("Enter account to update (1 - 100): ");
    scanf("%u", &account);

    fseek(fPtr,
          (account - 1) * sizeof(struct clientData),
          SEEK_SET);

    fread(&client, sizeof(struct clientData), 1, fPtr);

    if (client.acctNum == 0)
    {
        printf("Account #%u has no information.\n", account);
    }
    else
    {
        printf("\n%-6u%-16s%-11s%10.2f\n",
               client.acctNum,
               client.lastName,
               client.firstName,
               client.balance);

        printf("Enter charge (+) or payment (-): ");
        scanf("%lf", &transaction);

        client.balance += transaction;

        fseek(fPtr,
              -((long)sizeof(struct clientData)),
              SEEK_CUR);

        fwrite(&client, sizeof(struct clientData), 1, fPtr);

        printf("Account updated successfully.\n");
    }
}

// add new account
void newRecord(FILE *fPtr)
{
    struct clientData client = {0, "", "", 0.0};

    unsigned int accountNum;

    printf("Enter new account number (1 - 100): ");
    scanf("%u", &accountNum);

    fseek(fPtr,
          (accountNum - 1) * sizeof(struct clientData),
          SEEK_SET);

    fread(&client, sizeof(struct clientData), 1, fPtr);

    if (client.acctNum != 0)
    {
        printf("Account already exists.\n");
    }
    else
    {
        printf("Enter lastname firstname balance:\n");

        scanf("%14s%9s%lf",
              client.lastName,
              client.firstName,
              &client.balance);

        client.acctNum = accountNum;

        fseek(fPtr,
              (accountNum - 1) * sizeof(struct clientData),
              SEEK_SET);

        fwrite(&client, sizeof(struct clientData), 1, fPtr);

        printf("Account added successfully.\n");
    }
}

// delete account
void deleteRecord(FILE *fPtr)
{
    struct clientData client;

    struct clientData blankClient = {0, "", "", 0.0};

    unsigned int accountNum;

    printf("Enter account number to delete (1 - 100): ");
    scanf("%u", &accountNum);

    fseek(fPtr,
          (accountNum - 1) * sizeof(struct clientData),
          SEEK_SET);

    fread(&client, sizeof(struct clientData), 1, fPtr);

    if (client.acctNum == 0)
    {
        printf("Account does not exist.\n");
    }
    else
    {
        fseek(fPtr,
              (accountNum - 1) * sizeof(struct clientData),
              SEEK_SET);

        fwrite(&blankClient, sizeof(struct clientData), 1, fPtr);

        printf("Account deleted successfully.\n");
    }
}

// search account
void searchAccount(FILE *fPtr)
{
    struct clientData client = {0, "", "", 0.0};

    char searchName[15];

    int found = 0;

    printf("Enter last name to search: ");
    scanf("%14s", searchName);

    rewind(fPtr);

    printf("\n%-6s%-16s%-11s%10s\n",
           "Acct",
           "Last Name",
           "First Name",
           "Balance");

    while (fread(&client,
                 sizeof(struct clientData),
                 1,
                 fPtr) == 1)
    {
        if (client.acctNum != 0)
        {
            if (strcmp(searchName, client.lastName) == 0)
            {
                printf("%-6u%-16s%-11s%10.2f\n",
                       client.acctNum,
                       client.lastName,
                       client.firstName,
                       client.balance);

                found = 1;
            }
        }
    }

    if (!found)
    {
        printf("No account found.\n");
    }
}

// display all accounts
void displayAllAccounts(FILE *fPtr)
{
    struct clientData client = {0, "", "", 0.0};

    int accountCount = 0;

    double totalBalance = 0.0;

    rewind(fPtr);

    printf("\n%-6s%-16s%-11s%10s\n",
           "Acct",
           "Last Name",
           "First Name",
           "Balance");

    printf("-----------------------------------------------\n");

    while (fread(&client,
                 sizeof(struct clientData),
                 1,
                 fPtr) == 1)
    {
        if (client.acctNum != 0)
        {
            printf("%-6u%-16s%-11s%10.2f\n",
                   client.acctNum,
                   client.lastName,
                   client.firstName,
                   client.balance);

            accountCount++;

            totalBalance += client.balance;
        }
    }

    if (accountCount == 0)
    {
        printf("No active accounts found.\n");
    }
    else
    {
        printf("-----------------------------------------------\n");

        printf("Total Accounts : %d\n", accountCount);

        printf("Total Balance  : %.2f\n", totalBalance);
    }
}

// account statistics
void accountStatistics(FILE *fPtr)
{
    struct clientData client = {0, "", "", 0.0};

    struct clientData richestClient = {0, "", "", 0.0};

    struct clientData poorestClient = {0, "", "", 0.0};

    int accountCount = 0;

    double totalBalance = 0.0;

    double highestBalance = -1.0;

    double lowestBalance = 9999999.0;

    rewind(fPtr);

    while (fread(&client,
                 sizeof(struct clientData),
                 1,
                 fPtr) == 1)
    {
        if (client.acctNum != 0)
        {
            accountCount++;

            totalBalance += client.balance;

            if (client.balance > highestBalance)
            {
                highestBalance = client.balance;

                richestClient = client;
            }

            if (client.balance < lowestBalance)
            {
                lowestBalance = client.balance;

                poorestClient = client;
            }
        }
    }

    printf("\n========== ACCOUNT STATISTICS ==========\n");

    if (accountCount == 0)
    {
        printf("No active accounts.\n");
    }
    else
    {
        printf("Total Active Accounts : %d\n", accountCount);

        printf("Total Balance         : %.2f\n", totalBalance);

        printf("Average Balance       : %.2f\n",
               totalBalance / accountCount);

        printf("Highest Balance       : %.2f\n",
               highestBalance);

        printf("Richest Client        : %s %s\n",
               richestClient.firstName,
               richestClient.lastName);

        printf("Lowest Balance        : %.2f\n",
               lowestBalance);

        printf("Poorest Client        : %s %s\n",
               poorestClient.firstName,
               poorestClient.lastName);
    }

    printf("========================================\n");
}

// input validation
int getValidInteger(int min, int max)
{
    int value;

    int result;

    char buffer[256];

    do
    {
        result = scanf("%d", &value);

        if (result != 1)
        {
            fgets(buffer, sizeof(buffer), stdin);

            printf("Invalid input. Enter integer between %d and %d: ",
                   min,
                   max);

            value = min - 1;
        }
        else if (value < min || value > max)
        {
            printf("Out of range. Enter value between %d and %d: ",
                   min,
                   max);
        }

    } while (value < min || value > max);

    return value;
}
