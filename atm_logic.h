#ifndef ATM_LOGIC_H
#define ATM_LOGIC_H

#include "storage.h"

int verify_pin(const AccountData *data, const char *pin);
int deposit(AccountData *data, double amount);
int withdraw(AccountData *data, double amount);
int transfer(AccountData *data, double amount, const char * recipient_pin);
int change_pin(AccountData *data, const char *old_pin, const char *new_pin);
#endif // ATM_LOGIC_H
