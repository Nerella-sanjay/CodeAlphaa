#include <stdio.h>
#include <stdlib.h>
#define FILE_NAME "account.dat"

struct Account {
    int number;
    char name[50];
    double balance;
};

double readNumber(const char *msg) {
    double x;
    printf("%s", msg);
    if (scanf("%lf", &x) != 1) {
        printf("Invalid input\n");
        exit(1);
    }
    return x;
}

void saveAccount(struct Account a) {
    FILE *fp = fopen(FILE_NAME, "wb");
    if (fp == NULL) {
        printf("Cannot save data\n");
        exit(1);
    }
    fwrite(&a, sizeof(a), 1, fp);
    fclose(fp);
}

/* Loads the saved account, or creates one on the first run */
struct Account loadAccount(void) {
    struct Account a = {0};
    FILE *fp = fopen(FILE_NAME, "rb");
    if (fp != NULL) {
        size_t n = fread(&a, sizeof(a), 1, fp);
        fclose(fp);
        if (n == 1)
            return a;
    }
    printf("Create a new account\n");
    a.number = (int)readNumber("Account number: ");
    printf("Name: ");
    scanf(" %49[^\n]", a.name);
    a.balance = 0;
    saveAccount(a);
    return a;
}

void deposit(struct Account *a) {
    double amount = readNumber("Amount to deposit: ");
    if (amount <= 0) {
        printf("Amount must be positive\n");
        return;
    }
    a->balance += amount;
    saveAccount(*a);
    printf("Deposit successful\n");
}

void withdraw(struct Account *a) {
    double amount = readNumber("Amount to withdraw: ");
    if (amount <= 0 || amount > a->balance) {
        printf("Invalid amount or insufficient balance\n");
        return;
    }
    a->balance -= amount;
    saveAccount(*a);
    printf("Withdrawal successful\n");
}

void balanceEnquiry(struct Account a) {
    printf("Account: %d | Name: %s | Balance: %.2f\n",
           a.number, a.name, a.balance);
}

int main(void) {
    struct Account acc = loadAccount();

    while (1) {
        printf("\n1.Deposit  2.Withdraw  3.Balance Enquiry  4.Exit\n");
        switch ((int)readNumber("Choice: ")) {
            case 1: deposit(&acc); break;
            case 2: withdraw(&acc); break;
            case 3: balanceEnquiry(acc); break;
            case 4: return 0;
            default: printf("Invalid choice\n");
        }
    }
}
