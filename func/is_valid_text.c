#include <string.h>
#include "function.h"


int is_valid_text(const char *str) {
    int len = strlen(str);

    if (len == 0 || len >= MAX_STR) {
        return 0;
    }
    for (int i = 0; i < len; i++) {
        if (str[i] == '|' || str[i] == '\n' || str[i] == '\r') {
            return 0;
        }
    }
    return 1;
}
