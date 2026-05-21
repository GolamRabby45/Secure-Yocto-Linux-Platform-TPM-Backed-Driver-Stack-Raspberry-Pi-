#include "secureio_common.h"

#include <assert.h>
#include <stdint.h>
#include <stdio.h>

int main(void)
{
    uint8_t out[8] = {0};
    size_t out_len = 0;

    int rc = secureio_parse_hex_bytes("aa,bb,0C", out, sizeof(out), &out_len);
    assert(rc == 0);
    assert(out_len == 3);
    assert(out[0] == 0xAA);
    assert(out[1] == 0xBB);
    assert(out[2] == 0x0C);

    rc = secureio_parse_hex_bytes("", out, sizeof(out), &out_len);
    assert(rc != 0);

    printf("secureio_common tests passed\n");
    return 0;
}
