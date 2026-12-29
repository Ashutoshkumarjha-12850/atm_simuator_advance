#ifndef STORAGE_H
#define STORAGE_H

#define MAX_HISTORY 50
#define ENTRY_LEN 80
#define DATA_FILE "data.bin"

typedef struct {
char pin [5];
double balance;
int history_count;
char history [MAX_HISTORY][ENTRY_LEN];
} AccountData;  

void load_data(AccountData *data);
void save_data(const AccountData *data);
#endif // Storage.h ends

