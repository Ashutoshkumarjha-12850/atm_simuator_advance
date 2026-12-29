#include <stdio.h>
#include "storage.h"
#include "atm_logic.h"

void clear_buffer(void) {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

int login(const AccountData *data) {
    char pin[10];
    for (int attempt = 1; attempt <= 3; attempt++) {
        printf("Enter 4-digit PIN (Attempt %d/3): ", attempt);
        scanf("%9s", pin);
        clear_buffer();

        if (verify_pin(data, pin)) {
            return 1;
        }
        printf("Incorrect PIN.\n");
    }
    return 0;
}

void show_menu(void) {
    printf("\n--- ATM MENU ---\n");
    printf("1. Check Balance\n");
    printf("2. Deposit\n");
    printf("3. Withdraw\n");
    printf("4. Mini-Statement (Last 5)\n");
    printf("5. Change PIN\n");
    printf("6. Exit\n");
}

int main(void) {
    AccountData data;
    load_data(&data);

    if (!login(&data)) {
        printf("Too many failed attempts. Exiting.\n");
        return 1;
    }

    int choice;
    double amount;

    while (1) {
        show_menu();
        printf("Choose an option (1-6): ");

        if (scanf("%d", &choice) != 1) {
            printf("Invalid input. Please enter a number.\n");
            clear_buffer();
            continue;
        }
        clear_buffer();

        if (choice == 1) {
            printf("Current balance: %.2f\n", data.balance);
        } else if (choice == 2) {
            printf("Enter deposit amount: ");
            if (scanf("%lf", &amount) == 1 && deposit(&data, amount)) {
                printf("Deposited %.2f. New balance: %.2f\n", amount, data.balance);
            } else {
                printf("Invalid deposit amount.\n");
            }
            clear_buffer();
        } else if (choice == 3) {
            printf("Enter withdrawal amount: ");
            if (scanf("%lf", &amount) == 1 && withdraw(&data, amount)) {
                printf("Withdrew %.2f. New balance: %.2f\n", amount, data.balance);
            } else {
                printf("Invalid amount or insufficient balance.\n");
            }
            clear_buffer();
        } else if (choice == 4) {
            if (data.history_count == 0) {
                printf("No transactions yet.\n");
            } else {
                int start = data.history_count > 5 ? data.history_count - 5 : 0;
                printf("\n--- Last 5 Transactions ---\n");
                for (int i = start; i < data.history_count; i++) {
                    printf("%s\n", data.history[i]);
                }
            }
        } else if (choice == 5) {
            char old_pin[10], new_pin[10];
            printf("Enter current PIN: ");
            scanf("%9s", old_pin);
            clear_buffer();
            printf("Enter new 4-digit PIN: ");
            scanf("%9s", new_pin);
            clear_buffer();

            if (change_pin(&data, old_pin, new_pin)) {
                printf("PIN changed successfully.\n");
            } else {
                printf("Failed to change PIN (check current PIN and use 4 digits).\n");
            }
        } else if (choice == 6) {
            printf("Thank you for using the ATM. Goodbye!\n");
            break;
        } else {
            printf("Invalid choice. Please enter 1 to 6.\n");
        }
    }

    return 0;
}