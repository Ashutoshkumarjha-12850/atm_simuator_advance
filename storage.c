#include <stdio.h>
#include <string.h>
#include "storage.h"

void load_data(AccountData *data) {
    FILE *file = fopen(DATA_FILE, "rb");
    if (file == NULL) {
        strcpy(data->pin, "0000");
        data->balance = 1000.0;
        data->history_count = 0;
        fclose(file);
        return;
        
    }
    fread(data, sizeof(AccountData), 1, file);
    fclose(file);

}
void save_data(const AccountData *data) {
    FILE *file = fopen(DATA_FILE, "wb");
    fwrite(data, sizeof(AccountData), 1, file);
    fclose(file);
}