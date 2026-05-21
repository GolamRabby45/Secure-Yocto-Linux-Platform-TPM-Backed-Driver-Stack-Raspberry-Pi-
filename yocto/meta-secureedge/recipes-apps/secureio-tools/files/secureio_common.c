#include "secureio_common.h"

#include <ctype.h>
#include <errno.h>
#include <stdlib.h>
#include <string.h>

int secureio_parse_hex_bytes(const char* in, uint8_t* out, size_t out_capacity, size_t* out_len)
{
    if (!in || !out || !out_len || out_capacity == 0) {
        return -EINVAL;
    }

    const size_t in_len = strlen(in);
    char* copy = malloc(in_len + 1);
    if (!copy) {
        return -ENOMEM;
    }
    memcpy(copy, in, in_len + 1);

    size_t count = 0;
    char* saveptr = NULL;
    char* token = strtok_r(copy, ",", &saveptr);

    while (token) {
        while (isspace((unsigned char)*token)) {
            token++;
        }

        if (*token == '\0') {
            free(copy);
            return -EINVAL;
        }

        if (count >= out_capacity) {
            free(copy);
            return -E2BIG;
        }

        errno = 0;
        char* endptr = NULL;
        long value = strtol(token, &endptr, 16);

        if (errno != 0 || endptr == token || value < 0 || value > 0xFF) {
            free(copy);
            return -EINVAL;
        }

        out[count++] = (uint8_t)value;
        token = strtok_r(NULL, ",", &saveptr);
    }

    free(copy);
    if (count == 0) {
        return -EINVAL;
    }

    *out_len = count;
    return 0;
}
