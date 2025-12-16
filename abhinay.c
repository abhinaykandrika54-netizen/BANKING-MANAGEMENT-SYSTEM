
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

typedef struct {                         
    int accountID;
    char name[50];
    float balance;
    int pin;   
} Account;

Account *users = NULL;
int n = 0;
int nextAccNo = 1000;

void menu();
void loanMenu(int id);
int searchID(int acc);
int verifyPin(int id);
void personall(int id);
void goldl(int id);
void educl(int id);
void houl(int id);
void carl(int id);
void depositMenu(int id);
void savingsDep(int id);
void fixedDep(int id);
void recurringDep(int id);
void withdrawMoney(int id);
void changePin(int id);
void showPin(int id);
void viewPin(int id);

void saveToCSV() {
    FILE *fp = fopen("accounts.csv", "w");
    if (!fp) return;

    fprintf(fp, "accountID,name,balance,pin\n");
    for (int i = 0; i < n; i++) {
        fprintf(fp, "%d,%s,%.2f,%d\n",
                users[i].accountID,
                users[i].name,
                users[i].balance,
                users[i].pin);
    }

    fclose(fp);
}




void loadFromCSV() {
    FILE *fp = fopen("accounts.csv", "r");
    if (!fp) return;

    char line[200];
    fgets(line, sizeof(line), fp); 

    users = malloc(1000 * sizeof(Account));
    n = 0;

    while (fgets(line, sizeof(line), fp)) {
        Account a;
        sscanf(line, "%d,%49[^,],%f,%d",
               &a.accountID,
               a.name,
               &a.balance,
               &a.pin);

        users[n++] = a;
    }

    if (n > 0)
        nextAccNo = users[n-1].accountID + 2;
    else
        nextAccNo = 1000;

    fclose(fp);
}

int main() {
    srand(time(NULL));
    loadFromCSV();   
    menu();
    saveToCSV();    
    return 0;
}

int verifyPin(int id) {
    int enteredPin;
    printf("Enter PIN: ");
    scanf("%d", &enteredPin);

    if (enteredPin == users[id].pin)
        return 1;

    printf("Incorrect PIN\n");
    return 0;
}

void menu() {
    int choice, acc, id;

    while (1) {
        printf("\n===== MAIN MENU =====\n");
        printf("1. View All Customers\n");
        printf("2. Search Customer\n");
        printf("3. Apply for Loan\n");
        printf("4. Deposit Money\n");
        printf("5. Create a New Customer\n");
        printf("6. Withdraw Money\n");
        printf("7. Exit\n");
        printf("8. View PIN\n");
        printf("Enter choice(only integer values): ");
        scanf("%d", &choice);

        if (choice == 1) {
            for (int i = 0; i < n; i++) {
                printf("\nCustomer %d\n", i + 1);
                printf("Account ID: %d\n", users[i].accountID);
                printf("Name: %s\n", users[i].name);
                printf("Balance: %.2f\n", users[i].balance);
            }
        }

        else if (choice == 2) {
            printf("Enter Account ID: ");
            scanf("%d", &acc);

            id = searchID(acc);
            if (id == -1) {
                printf("Account not found\n");
                continue;
            }

            if (!verifyPin(id)) continue;

            int opt;
            printf("\n1. View Profile\n2. Show PIN\n3. Change PIN\nEnter choice: ");
            scanf("%d", &opt);

            if (opt == 1) {
                printf("\n--- Customer Information ---\n");
                printf("Account ID: %d\n", users[id].accountID);
                printf("Name: %s\n", users[id].name);
                printf("Balance: %.2f\n", users[id].balance);
            } 
            else if (opt == 2) {
                showPin(id);
            } 
            else if (opt == 3) {
                changePin(id);
                saveToCSV();
            }
        }

        else if (choice == 3) {
            printf("Enter Account ID: ");
            scanf("%d", &acc);

            id = searchID(acc);
            if (id == -1)
                printf("No such account\n");
            else if (verifyPin(id)) {
                loanMenu(id);
                saveToCSV();
            }
        }

        else if (choice == 4) {
            printf("Enter Account ID: ");
            scanf("%d", &acc);

            id = searchID(acc);
            if (id == -1)
                printf("No such account\n");
            else {
                depositMenu(id);
                saveToCSV();
            }
        }

        else if (choice == 5) {
            printf("How many new customers to add? ");
            int add;
            scanf("%d", &add);

            users = realloc(users, (n + add) * sizeof(Account));

            for (int i = n; i < n + add; i++) {
                printf("\nEnter Name: ");
                scanf(" %[^\n]", users[i].name);

                printf("Enter Initial Balance: ");
                scanf("%f", &users[i].balance);
                if(users[i].balance < 0)
                    printf("Enter valid balance");

                else {
                    users[i].accountID = nextAccNo;
                    nextAccNo += 2;

                    users[i].pin = rand() % 9000 + 1000;

                    printf("Customer created successfully!\n");
                    printf("Account ID: %d\n", users[i].accountID);
                    printf("(PIN is securely generated and hidden)\n");
                }
            }

            n += add;
            saveToCSV();
        }

        else if (choice == 6) {
            printf("Enter Account ID: ");
            scanf("%d", &acc);
            id = searchID(acc);

            if (id == -1) printf("No such account\n");
            else if (verifyPin(id)) {
                withdrawMoney(id);
                saveToCSV();
            }
        }

        else if (choice == 7) {
            saveToCSV();
            exit(0);
        }

        else if (choice == 8) {
            printf("Enter Account ID: ");
            scanf("%d", &acc);

            id = searchID(acc);

            if (id == -1)
                printf("Account not found\n");
            else 
                showPin(id);
        }

        else
            printf("Invalid choice\n");
    }
}

int searchID(int acc) {
    for (int i = 0; i < n; i++) {
        if (users[i].accountID == acc) 
            return i;
    }
    return -1;
}

void showPin(int id)    {
    printf("\nYour PIN is: %d\n", users[id].pin);
}

void changePin(int id) {
    int oldPIN, newPIN;

    printf("Enter old PIN: ");
    scanf("%d", &oldPIN);

    if (oldPIN != users[id].pin) {
        printf("Incorrect old PIN\n");
        return;
    }

    printf("Enter new PIN (4 digits): ");
    scanf("%d", &newPIN);

    if (newPIN < 1000 || newPIN > 9999) {
        printf("PIN must be 4 digits\n");
        return;
    }

    users[id].pin = newPIN;
    printf("PIN changed successfully!\n");
}

void viewPin(int id) {
    printf("\n--- PIN DETAILS ---\n");
    printf("Account ID: %d\n", users[id].accountID);
    printf("PIN: %d\n", users[id].pin);
}

void withdrawMoney(int id) {
    float amt;
    printf("Enter amount to withdraw: ");
    scanf("%f", &amt);

    if (amt <= 0) {
        printf("Invalid amount\n");
        return;
    }

    if (amt > users[id].balance) {
        printf("Insufficient balance!\n");
        return;
    }

    users[id].balance -= amt;
    printf("Withdrawal successful!\nNew Balance: %.2f\n", users[id].balance);
}

void depositMenu(int id) {
    int ch;

    printf("\n===== DEPOSIT MENU =====\n");
    printf("1. Savings Deposit\n");
    printf("2. Fixed Deposit (FD)\n");
    printf("3. Recurring Deposit (RD)\n");
    printf("Enter choice: ");
    scanf("%d", &ch);

    if (ch == 1) savingsDep(id);
    else if (ch == 2) fixedDep(id);
    else if (ch == 3) recurringDep(id);
    else printf("Invalid deposit type\n");
}

void savingsDep(int id) {
    float amt;

    printf("Enter amount to deposit: ");
    scanf("%f", &amt);

    if (amt <= 0) {
        printf("Invalid amount\n");
        return;
    }

    users[id].balance += amt;

    printf("\n--- Savings Deposit Successful ---\n");
    printf("Customer: %s\n", users[id].name);
    printf("Deposited: %.2f\n", amt);
    printf("New Balance: %.2f\n", users[id].balance);
}

void fixedDep(int id) {
    float amt, total;
    int years;
    float rate;

    printf("FD Amount: ");
    scanf("%f", &amt);

    if (amt <= 0) {
        printf("Invalid amount\n");
        return;
    }

    printf("Years (1-3): ");
    scanf("%d", &years);
    
    if (years == 1) rate = 0.05;
    else if (years == 2) rate = 0.06;
    else if (years == 3) rate = 0.07;
    else {
        printf("Invalid years\n");
        return;
    }

    total = amt + amt * rate;
    users[id].balance += amt;

    printf("\n--- Fixed Deposit Created ---\n");
    printf("Customer: %s\n", users[id].name);
    printf("Amount Deposited: %.2f\n", amt);
    printf("New Balance: %.2f\n", users[id].balance);
}

void recurringDep(int id) {
    float monthly, total;
    int months;

    printf("Monthly RD Amount: ");
    scanf("%f", &monthly);

    if (monthly <= 0) {
        printf("Invalid amount\n");
        return;
    }

    printf("Number of months: ");
    scanf("%d", &months);
    if(months < 0)
        printf("Enter valid months");

    else {
        total = monthly * months;
        float interest = total * 0.06;

        users[id].balance += monthly;

        printf("\n--- Recurring Deposit Started ---\n");
    }
}

void loanMenu(int id) {
    int ch;

    printf("\n===== LOAN MENU =====\n");
    printf("1. Personal Loan\n");
    printf("2. Gold Loan\n");
    printf("3. Education Loan\n");
    printf("4. House Loan\n");
    printf("5. Car Loan\n");
    printf("Enter choice: ");
    scanf("%d", &ch);

    if (ch == 1) personall(id);
    else if (ch == 2) goldl(id);
    else if (ch == 3) educl(id);
    else if (ch == 4) houl(id);
    else if (ch == 5) carl(id);
    else printf("Invalid type\n");
}

void personall(int id) {
    float loanAmt, totalpay, emi;
    int months;

    if (users[id].balance < 50000) {
        printf("Not eligible\n");
        return;
    }

    printf("Loan Amount: ");
    scanf("%f", &loanAmt);

    if (loanAmt <= 0) {
        printf("Enter valid loan amount\n");
        return;
    }

    if (loanAmt > users[id].balance * 2) {
        printf("Loan denied\n");
        return;
    }

    printf("Months: ");
    scanf("%d", &months);

    totalpay = loanAmt + loanAmt * 0.10;
    emi = totalpay / months;
    users[id].balance += loanAmt;

    printf("\n--- Loan Approved ---\n");
    printf("Customer: %s\n", users[id].name);
    printf("Loan: %.2f\n", loanAmt);
    printf("Interest: 10%%\n");
    printf("Total Payable: %.2f\n", totalpay);
    printf("EMI: %.2f\n", emi);
}

void goldl(int id) {
    float loanAmt, totalpay, emi;
    int months;

    if (users[id].balance < 30000) {
        printf("Not eligible\n");
        return;
    }

    printf("Loan Amount: ");
    scanf("%f", &loanAmt);

    if (loanAmt <= 0) {
        printf("Enter valid loan amount\n");
        return;
    }

    if (loanAmt > users[id].balance * 1.5) {
        printf("Loan denied\n");
        return;
    }

    printf("Months: ");
    scanf("%d", &months);

    totalpay = loanAmt + loanAmt * 0.08;
    emi = totalpay / months;
    users[id].balance += loanAmt;

    printf("\n--- Loan Approved ---\n");
    printf("Customer: %s\n", users[id].name);
    printf("Loan: %.2f\n", loanAmt);
    printf("Interest: 8%%\n");
    printf("Total Payable: %.2f\n", totalpay);
    printf("EMI: %.2f\n", emi);
}

void educl(int id) {
    float loanAmt, totalpay, emi;
    int months;

    if (users[id].balance < 20000) {
        printf("Not eligible\n");
        return;
    }

    printf("Loan Amount: ");
    scanf("%f", &loanAmt);

    if (loanAmt <= 0) {
        printf("Enter valid loan amount\n");
        return;
    }

    if (loanAmt > users[id].balance * 3) {
        printf("Loan denied\n");
        return;
    }

    printf("Months: ");
    scanf("%d", &months);

    totalpay = loanAmt + loanAmt * 0.06;
    emi = totalpay / months;
    users[id].balance += loanAmt;

    printf("\n--- Loan Approved ---\n");
    printf("Customer: %s\n", users[id].name);
    printf("Loan: %.2f\n", loanAmt);
    printf("Interest: 6%%\n");
    printf("Total Payable: %.2f\n", totalpay);
    printf("EMI: %.2f\n", emi);
}

void houl(int id) {
    float loanAmt, totalpay, emi;
    int months;

    if (users[id].balance < 100000) {
        printf("Not eligible\n");
        return;
    }

    printf("Loan Amount: ");
    scanf("%f", &loanAmt);

    if (loanAmt <= 0) {
        printf("Enter valid loan amount\n");
        return;
    }

    if (loanAmt > users[id].balance * 5) {
        printf("Loan denied\n");
        return;
    }

    printf("Months: ");
    scanf("%d", &months);

    totalpay = loanAmt + loanAmt * 0.075;
    emi = totalpay / months;
    users[id].balance += loanAmt;

    printf("\n--- Loan Approved ---\n");
    printf("Customer: %s\n", users[id].name);
    printf("Loan: %.2f\n", loanAmt);
    printf("Interest: 7.5%%\n");
    printf("Total Payable: %.2f\n", totalpay);
    printf("EMI: %.2f\n", emi);
}

void carl(int id) {
    float loanAmt, totalpay, emi;
    int months;

    if (users[id].balance < 40000) {
        printf("Not eligible\n");
        return;
    }

    printf("Loan Amount: ");
    scanf("%f", &loanAmt);

    if (loanAmt <= 0) {
        printf("Enter valid loan amount\n");
        return;
    }

    if (loanAmt > users[id].balance * 2.5) {
        printf("Loan denied\n");
        return;
    }

    printf("Months: ");
    scanf("%d", &months);

    totalpay = loanAmt + loanAmt * 0.09;
    emi = totalpay / months;
    users[id].balance += loanAmt;

    printf("\n--- Loan Approved ---\n");
    printf("Customer: %s\n", users[id].name);
    printf("Loan: %.2f\n", loanAmt);
    printf("Interest: 9%%\n");
    printf("Total Payable: %.2f\n", totalpay);
    printf("EMI: %.2f\n", emi);
}





