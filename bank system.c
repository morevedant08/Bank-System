#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <conio.h>
#include <time.h>

const char *ACCOUNT_FILE     = "account.txt";
const char *TRANSACTION_FILE = "transaction.txt";
#define ADMIN_USERNAME "admin"
#define ADMIN_PASSWORD "admin123"

typedef struct {
    int   acc_no;
    char  name[50];
    int   age;
    char  dob[15];      
    char  password[20];
    float balance;
    int   deposit_count;
    char  created_on[30];
} Account;

typedef struct {
    int   acc_no;
    char  action[20];
    float amount;
    float balance_after;
    char  trans_time[30];
} Transaction;

void  getPassword(char *password);
void  GetCurrentDateTime(char *buffer);
void  LogTransaction(int acc_no, const char *action, float amount, float balance);
int   GenerateAccountNumber(void);
int   ValidateDOB(const char *dob, int entered_age);
void  CreateAccount(void);
void  DepositeMoney(void);
void  WithdrawMoney(void);
void  CheckBalance(void);
void  DeleteAccount(void);
void  TransferMoney(void);
void  GiveReward(void);
void  ViewAllAccounts(void);
void  SearchAccountByNumber(void);
void  ViewAllTransactions(void);
int   AdminLogin(void);
void  AdminPortal(void);
void  UserPortal(void);

void getPassword(char *password) {
    char ch;
    int i = 0;
    while (1) {
        ch = getch();
        if (ch == 13) {                
            password[i] = '\0';
            printf("\n");
            break;
        } else if (ch == 8) {          
            if (i > 0) { i--; printf("\b \b"); }
        } else if (i < 19) {
            password[i++] = ch;
            printf("*");
        }
    }
}

void GetCurrentDateTime(char *buffer) {
    time_t t = time(NULL);
    struct tm *tm_info = localtime(&t);
    strftime(buffer, 30, "%a %d-%m-%Y %H:%M:%S", tm_info);
}

void LogTransaction(int acc_no, const char *action, float amount, float balance) {
    if (strcmp(action, "Account Created") == 0) return;

    FILE *file = fopen(TRANSACTION_FILE, "a");
    if (!file) { printf("\nWarning: could not open transaction file."); return; }

    char datetime[30];
    GetCurrentDateTime(datetime);
    fprintf(file, "%d|%s|%.2f|%.2f|%s\n", acc_no, action, amount, balance, datetime);
    fclose(file);
}

int GenerateAccountNumber(void) {
    FILE *file = fopen(ACCOUNT_FILE, "r");
    if (!file) return 1001;

    int last_acc = 1000;
    Account acc;
    while (fscanf(file,
        "%d|%49[^|]|%d|%14[^|]|%19[^|]|%f|%d|%29[^\n]\n",
        &acc.acc_no, acc.name, &acc.age, acc.dob,
        acc.password, &acc.balance, &acc.deposit_count, acc.created_on) == 8)
    {
        last_acc = acc.acc_no;
    }
    fclose(file);
    return last_acc + 1;
}


int ValidateDOB(const char *dob, int entered_age) {
    int day, month, year;

    if (sscanf(dob, "%d/%d/%d", &day, &month, &year) != 3) {
        printf("\nInvalid format. Use DD/MM/YYYY.");
        return 0;
    }


    if (month < 1 || month > 12) { printf("\nInvalid month."); return 0; }
    if (day < 1 || day > 31)     { printf("\nInvalid day.");   return 0; }
    if (year < 1900 || year > 9999) { printf("\nInvalid year."); return 0; }

    int days_in_month[] = {0,31,28,31,30,31,30,31,31,30,31,30,31};

    if ((year % 4 == 0 && year % 100 != 0) || (year % 400 == 0))
        days_in_month[2] = 29;
    if (day > days_in_month[month]) { printf("\nInvalid day for that month."); return 0; }

    time_t t = time(NULL);
    struct tm *today = localtime(&t);
    int cur_year  = today->tm_year + 1900;
    int cur_month = today->tm_mon  + 1;
    int cur_day   = today->tm_mday;

    int derived_age = cur_year - year;
    if (cur_month < month || (cur_month == month && cur_day < day))
        derived_age--;  

    if (derived_age < 18) {
        printf("\nAge derived from DOB is %d. Must be 18 or older.", derived_age);
        return 0;
    }

    if (derived_age != entered_age) {
        printf("\nEntered age (%d) does not match DOB-derived age (%d).",
               entered_age, derived_age);
        return 0;
    }

    return 1;
}

void GiveReward(void) {
    const char *rewards[] = {
        "Amazon Voucher Rs.200",
        "McDonald's Meal Voucher",
        "Flipkart Voucher Rs.150",
        "Domino's Pizza Voucher",
        "Starbucks Coffee Voucher"
    };
    int n = (int)(sizeof(rewards) / sizeof(rewards[0]));
    printf("\n*** Congratulations! You received: %s ***\n", rewards[rand() % n]);
}


void ViewAllAccounts(void) {
    FILE *file = fopen(ACCOUNT_FILE, "r");
    if (!file) { printf("\nNo account records found."); return; }

    Account acc;
    printf("\n--- ALL CREATED ACCOUNTS ---\n");
    printf("\n%-10s %-22s %-5s %-12s %-12s %-30s\n",
           "ACC NO", "NAME", "AGE", "DOB", "BALANCE", "CREATED ON");

    while (fscanf(file,
        "%d|%49[^|]|%d|%14[^|]|%19[^|]|%f|%d|%29[^\n]\n",
        &acc.acc_no, acc.name, &acc.age, acc.dob,
        acc.password, &acc.balance, &acc.deposit_count, acc.created_on) == 8)
    {
        printf("%-10d %-22s %-5d %-12s Rs.%-9.2f %-30s\n",
               acc.acc_no, acc.name, acc.age,
               acc.dob, acc.balance, acc.created_on);
    }
    fclose(file);
}

void SearchAccountByNumber(void) {
    FILE *file = fopen(ACCOUNT_FILE, "r");
    if (!file) { printf("\nNo account records found."); return; }

    int target, found = 0;
    Account acc;
    printf("\nEnter account number to search: ");
    scanf("%d", &target);

    while (fscanf(file,
        "%d|%49[^|]|%d|%14[^|]|%19[^|]|%f|%d|%29[^\n]\n",
        &acc.acc_no, acc.name, &acc.age, acc.dob,
        acc.password, &acc.balance, &acc.deposit_count, acc.created_on) == 8)
    {
        if (acc.acc_no == target) {
            printf("\n--- Account Details ---");
            printf("\n  Account No : %d",      acc.acc_no);
            printf("\n  Name       : %s",      acc.name);
            printf("\n  Age        : %d",      acc.age);
            printf("\n  DOB        : %s",      acc.dob);
            printf("\n  Balance    : Rs. %.2f", acc.balance);
            printf("\n  Deposits   : %d",      acc.deposit_count);
            printf("\n  Created on : %s",      acc.created_on);
            found = 1;
            break;
        }
    }
    fclose(file);
    if (!found) printf("\nNo account found with number %d.", target);
}

void ViewAllTransactions(void) {
    FILE *file = fopen(TRANSACTION_FILE, "r");
    if (!file) { printf("\nNo transaction history available."); return; }

    int   acc_no;
    char  action[20], datetime[30];
    float amount, balance;

    printf("\n--- BANK TRANSACTION HISTORY ---\n");
    printf("\n%-8s %-15s %-12s %-12s %-25s\n",
           "ACC NO", "ACTION", "AMOUNT", "BALANCE", "DATE & TIME");

    while (fscanf(file, "%d|%19[^|]|%f|%f|%29[^\n]\n",
                  &acc_no, action, &amount, &balance, datetime) == 5)
    {
        printf("%-8d %-15s Rs.%-9.2f Rs.%-9.2f %-25s\n",
               acc_no, action, amount, balance, datetime);
    }
    fclose(file);
}

int AdminLogin(void) {
    char username[20], password[20];
    printf("\n--- Admin Login ---");
    printf("\nEnter admin username: ");
    scanf("%s", username);
    printf("Enter admin password: ");
    getPassword(password);

    if (strcmp(username, ADMIN_USERNAME) == 0 &&
        strcmp(password, ADMIN_PASSWORD) == 0) {
        printf("\nAdmin login successful!");
        return 1;
    }
    printf("\nInvalid admin credentials!");
    return 0;
}

void AdminPortal(void) {
    int choice;
    while (1) {
        printf("\n\n--- Admin Portal ---");
        printf("\n1. View All Transactions");
        printf("\n2. View All Accounts");
        printf("\n3. Search Account by Number");
        printf("\n4. Logout");
        printf("\nEnter your choice: ");
        scanf("%d", &choice);
        switch (choice) {
            case 1: ViewAllTransactions();   break;
            case 2: ViewAllAccounts();       break;
            case 3: SearchAccountByNumber(); break;
            case 4:
                printf("\nLogging out from Admin Portal...");
                return;
            default:
                printf("\nInvalid choice!");
        }
    }
}


void CreateAccount(void) {
    Account acc;
    int will_deposit;
    char dob_input[15];

    printf("Enter your age: ");
    scanf("%d", &acc.age);
    if (acc.age < 18) {
        printf("\nNot eligible. Must be 18 or older.");
        return;
    }

    printf("Enter DOB (DD/MM/YYYY): ");
    scanf("%s", dob_input);
    if (!ValidateDOB(dob_input, acc.age)) return;
    strncpy(acc.dob, dob_input, sizeof(acc.dob) - 1);
    acc.dob[sizeof(acc.dob) - 1] = '\0';

    printf("Enter your name: ");
    scanf(" %[^\n]", acc.name);

    printf("Will you deposit Rs.500 or more? (1=Yes, 0=No): ");
    scanf("%d", &will_deposit);
    if (will_deposit != 1) {
        printf("Account cannot be created — minimum deposit required.");
        return;
    }

    acc.acc_no      = GenerateAccountNumber();
    acc.balance     = 0;
    acc.deposit_count = 0;

    printf("Your Account Number: %d\n", acc.acc_no);

    printf("Create password: ");
    getPassword(acc.password);

    GetCurrentDateTime(acc.created_on);

    FILE *file = fopen(ACCOUNT_FILE, "a");
    if (!file) { printf("\nError: could not open account file."); return; }
    fprintf(file, "%d|%s|%d|%s|%s|%.2f|%d|%s\n",
            acc.acc_no, acc.name, acc.age, acc.dob,
            acc.password, acc.balance, acc.deposit_count, acc.created_on);
    fclose(file);

    printf("Account created successfully.");
}

void DepositeMoney(void) {
    FILE *file = fopen(ACCOUNT_FILE, "r");
    FILE *temp = fopen("temp.txt", "w");
    if (!file || !temp) { printf("\nFile error."); return; }

    int   acc_no, found = 0;
    char  password[20];
    float money;
    Account acc;

    printf("Enter account number: "); scanf("%d", &acc_no);
    printf("Enter password: ");       getPassword(password);
    printf("Enter amount to deposit: Rs. "); scanf("%f", &money);

    if (money <= 0) { printf("\nAmount must be positive."); fclose(file); fclose(temp); remove("temp.txt"); return; }

    while (fscanf(file,
        "%d|%49[^|]|%d|%14[^|]|%19[^|]|%f|%d|%29[^\n]\n",
        &acc.acc_no, acc.name, &acc.age, acc.dob,
        acc.password, &acc.balance, &acc.deposit_count, acc.created_on) == 8)
    {
        if (acc.acc_no == acc_no && strcmp(acc.password, password) == 0) {
            acc.balance += money;
            acc.deposit_count++;
            found = 1;
            LogTransaction(acc.acc_no, "Deposit", money, acc.balance);
            printf("Deposited Rs.%.2f. New balance: Rs.%.2f", money, acc.balance);
            if (acc.deposit_count % 3 == 0) GiveReward();
        }
        fprintf(temp, "%d|%s|%d|%s|%s|%.2f|%d|%s\n",
                acc.acc_no, acc.name, acc.age, acc.dob,
                acc.password, acc.balance, acc.deposit_count, acc.created_on);
    }

    fclose(file); fclose(temp);
    remove(ACCOUNT_FILE);
    rename("temp.txt", ACCOUNT_FILE);
    if (!found) printf("\nInvalid account number or password.");
}

void WithdrawMoney(void) {
    FILE *file = fopen(ACCOUNT_FILE, "r");
    FILE *temp = fopen("temp.txt", "w");
    if (!file || !temp) { printf("\nFile error."); return; }

    int   acc_no, found = 0;
    char  password[20];
    float money;
    Account acc;

    printf("Enter account number: ");     scanf("%d", &acc_no);
    printf("Enter password: ");           getPassword(password);
    printf("Enter withdrawal amount: Rs. "); scanf("%f", &money);

    if (money <= 0) { printf("\nAmount must be positive."); fclose(file); fclose(temp); remove("temp.txt"); return; }

    while (fscanf(file,
        "%d|%49[^|]|%d|%14[^|]|%19[^|]|%f|%d|%29[^\n]\n",
        &acc.acc_no, acc.name, &acc.age, acc.dob,
        acc.password, &acc.balance, &acc.deposit_count, acc.created_on) == 8)
    {
        if (acc.acc_no == acc_no && strcmp(acc.password, password) == 0) {
            found = 1;
            if (acc.balance >= money) {
                acc.balance -= money;
                LogTransaction(acc.acc_no, "Withdraw", money, acc.balance);
                printf("Withdrawal of Rs.%.2f successful. Balance: Rs.%.2f", money, acc.balance);
            } else {
                printf("\nInsufficient balance. Available: Rs.%.2f", acc.balance);
            }
        }
        fprintf(temp, "%d|%s|%d|%s|%s|%.2f|%d|%s\n",
                acc.acc_no, acc.name, acc.age, acc.dob,
                acc.password, acc.balance, acc.deposit_count, acc.created_on);
    }

    fclose(file); fclose(temp);
    remove(ACCOUNT_FILE);
    rename("temp.txt", ACCOUNT_FILE);
    if (!found) printf("\nInvalid account number or password.");
}

void CheckBalance(void) {
    FILE *file = fopen(ACCOUNT_FILE, "r");
    if (!file) { printf("\nUnable to open account file."); return; }

    int  acc_no, found = 0;
    char password[20];
    Account acc;

    printf("Enter account number: "); scanf("%d", &acc_no);
    printf("Enter password: ");       getPassword(password);

    while (fscanf(file,
        "%d|%49[^|]|%d|%14[^|]|%19[^|]|%f|%d|%29[^\n]\n",
        &acc.acc_no, acc.name, &acc.age, acc.dob,
        acc.password, &acc.balance, &acc.deposit_count, acc.created_on) == 8)
    {
        if (acc.acc_no == acc_no && strcmp(acc.password, password) == 0) {
            printf("\nName    : %s",    acc.name);
            printf("\nBalance : Rs. %.2f", acc.balance);
            found = 1;
            break;
        }
    }
    fclose(file);
    if (!found) printf("\nInvalid account number or password.");
}

void DeleteAccount(void) {
    FILE *file = fopen(ACCOUNT_FILE, "r");
    FILE *temp = fopen("temp.txt", "w");
    if (!file || !temp) { printf("\nFile error."); return; }

    int  acc_no, found = 0;
    char password[20];
    Account acc;

    printf("Enter account number: "); scanf("%d", &acc_no);
    printf("Enter password: ");       getPassword(password);

    while (fscanf(file,
        "%d|%49[^|]|%d|%14[^|]|%19[^|]|%f|%d|%29[^\n]\n",
        &acc.acc_no, acc.name, &acc.age, acc.dob,
        acc.password, &acc.balance, &acc.deposit_count, acc.created_on) == 8)
    {
        if (acc.acc_no == acc_no && strcmp(acc.password, password) == 0) {
            found = 1;
            printf("Account %d deleted successfully.", acc.acc_no);
            if (acc.balance > 0)
                printf("\nRefund issued: Rs. %.2f", acc.balance);
            LogTransaction(acc.acc_no, "Account Deleted", acc.balance, 0);
            continue; /* skip writing this record to temp */
        }
        fprintf(temp, "%d|%s|%d|%s|%s|%.2f|%d|%s\n",
                acc.acc_no, acc.name, acc.age, acc.dob,
                acc.password, acc.balance, acc.deposit_count, acc.created_on);
    }

    fclose(file); fclose(temp);
    remove(ACCOUNT_FILE);
    rename("temp.txt", ACCOUNT_FILE);
    if (!found) printf("\nInvalid account number or password.");
}

void TransferMoney(void) {
    FILE *file = fopen(ACCOUNT_FILE, "r");
    FILE *temp = fopen("temp.txt", "w");
    if (!file || !temp) { printf("\nFile error."); return; }

    int   from_acc, to_acc;
    char  password[20];
    float amount;
    Account acc;

    printf("Enter YOUR account number (sender): ");  scanf("%d", &from_acc);
    printf("Enter recipient account number: ");       scanf("%d", &to_acc);

    if (from_acc == to_acc) {
        printf("\nCannot transfer to the same account.");
        fclose(file); fclose(temp); remove("temp.txt");
        return;
    }

    printf("Enter YOUR password: ");   getPassword(password);
    printf("Enter amount to transfer: Rs. "); scanf("%f", &amount);

    if (amount <= 0) {
        printf("\nAmount must be positive.");
        fclose(file); fclose(temp); remove("temp.txt");
        return;
    }

    int sender_found = 0, receiver_found = 0;
    float sender_balance = 0;

    while (fscanf(file,
        "%d|%49[^|]|%d|%14[^|]|%19[^|]|%f|%d|%29[^\n]\n",
        &acc.acc_no, acc.name, &acc.age, acc.dob,
        acc.password, &acc.balance, &acc.deposit_count, acc.created_on) == 8)
    {
        if (acc.acc_no == from_acc && strcmp(acc.password, password) == 0) {
            sender_found  = 1;
            sender_balance = acc.balance;
        }
        if (acc.acc_no == to_acc) receiver_found = 1;
    }

    rewind(file);

    if (!sender_found) {
        printf("\nInvalid sender account number or password.");
        fclose(file); fclose(temp); remove("temp.txt");
        return;
    }
    if (!receiver_found) {
        printf("\nRecipient account %d not found.", to_acc);
        fclose(file); fclose(temp); remove("temp.txt");
        return;
    }
    if (sender_balance < amount) {
        printf("\nInsufficient balance. Available: Rs.%.2f", sender_balance);
        fclose(file); fclose(temp); remove("temp.txt");
        return;
    }

    float new_sender_balance = 0, new_receiver_balance = 0;

    while (fscanf(file,
        "%d|%49[^|]|%d|%14[^|]|%19[^|]|%f|%d|%29[^\n]\n",
        &acc.acc_no, acc.name, &acc.age, acc.dob,
        acc.password, &acc.balance, &acc.deposit_count, acc.created_on) == 8)
    {
        if (acc.acc_no == from_acc && strcmp(acc.password, password) == 0) {
            acc.balance -= amount;
            new_sender_balance = acc.balance;
        }
        if (acc.acc_no == to_acc) {
            acc.balance += amount;
            new_receiver_balance = acc.balance;
        }
        fprintf(temp, "%d|%s|%d|%s|%s|%.2f|%d|%s\n",
                acc.acc_no, acc.name, acc.age, acc.dob,
                acc.password, acc.balance, acc.deposit_count, acc.created_on);
    }

    fclose(file); fclose(temp);
    remove(ACCOUNT_FILE);
    rename("temp.txt", ACCOUNT_FILE);

    /* Log both sides */
    LogTransaction(from_acc, "Transfer Out", amount, new_sender_balance);
    LogTransaction(to_acc,   "Transfer In",  amount, new_receiver_balance);

    printf("\nRs.%.2f transferred successfully from account %d to account %d.",
           amount, from_acc, to_acc);
    printf("\nYour new balance: Rs.%.2f", new_sender_balance);
}


void UserPortal(void) {
    int choice;
    while (1) {
        printf("\n\n*** Bank Management System — User Portal ***");
        printf("\n1. Create Account");
        printf("\n2. Deposit Money");
        printf("\n3. Withdraw Money");
        printf("\n4. Transfer Money");
        printf("\n5. Check Balance");
        printf("\n6. Delete Account");
        printf("\n7. Exit");
        printf("\nEnter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1: CreateAccount();  break;
            case 2: DepositeMoney();  break;
            case 3: WithdrawMoney();  break;
            case 4: TransferMoney();  break;
            case 5: CheckBalance();   break;
            case 6: DeleteAccount();  break;
            case 7:
                printf("\nLogging out...");
                return;
            default:
                printf("\nInvalid choice!");
        }
    }
}

int main(void) {
    srand((unsigned int)time(NULL));
    int choice;

    while (1) {
        printf("\n\n=== Welcome to the Bank System ===");
        printf("\n1. Admin Portal");
        printf("\n2. User Portal");
        printf("\n3. Exit");
        printf("\nEnter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                if (AdminLogin()) AdminPortal();
                break;
            case 2:
                UserPortal();
                break;
            case 3:
                printf("\nThank you for using the Bank System. Goodbye!\n");
                return 0;
            default:
                printf("\nInvalid option!");
        }
    }
}