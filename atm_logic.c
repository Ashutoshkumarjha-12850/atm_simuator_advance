#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include "atm_logic.h"

static void log_transection(AccountData *data, const char *transaction, double amount) {
    char entry[ENTRY_LEN];
    snprintf(entry, ENTRY_LEN, "%s | %.2f | Balance: %.2f", transaction, amount, data->balance);

    if(data->history_count < MAX_HISTORY) {
        strcpy(data->history[data->history_count], entry);
        data->history_count++;

    }else {
        for(int i=1; i < MAX_HISTORY; i++) {
            strcpy(data->history[i-1], data->history[i]);
        }
        strcpy(data->history[MAX_HISTORY-1], entry);
    }
}
int verify_pin(const AccountData *data, const char *pin)
{
    return strcmp(data->pin, pin) == 0;
}
int deposit(AccountData *data, double amount)
{
    if(amount <= 0) {
        return 0;
    }
    data->balance += amount;
    log_transection(data, "deposit", amount);
    save_data(data);
    return 1;
}
int withdraw(AccountData *data, double amount)
{
    if(amount <= 0 || amount > data->balance) {
        return 0;

    }
    data->balance -= amount;
    log_transection(data, "withdraw", amount);
    save_data(data);
    return 1;

}
int transfer(AccountData *data, double amount, const char * recipient_pin)
{
    if(amount <= 0 || amount > data->balance) {
        return 0;
    }
    data->balance -= amount;
    log_transection(data, "transfer", amount);
    save_data(data);
    return 1;
}

int get_transaction_history(const AccountData *data, char history[][ENTRY_LEN], int max_entries)
{
    int entries_to_copy = data->history_count < max_entries ? data->history_count : max_entries;
    for(int i = 0; i < entries_to_copy; i++) {
        strcpy(history[i], data->history[i]);
    }
    return entries_to_copy;

}
int change_pin(AccountData *data, const char *old_pin, const char *new_pin)
{
    if(strcmp(data->pin, old_pin) != 0) {
        return 0;
    }
    if(strlen(new_pin) != 4 || !isdigit(new_pin[0]) || !isdigit(new_pin[1]) || !isdigit(new_pin[2]) || !isdigit(new_pin[3])) {
        return 0;
    }
    strcpy(data->pin, new_pin);
    save_data(data);
    return 1;
}