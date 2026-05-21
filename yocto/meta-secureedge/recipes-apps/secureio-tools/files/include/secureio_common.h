#ifndef SECUREIO_COMMON_H_
#define SECUREIO_COMMON_H_

#include <stddef.h>
#include <stdint.h>

int secureio_parse_hex_bytes(const char* in, uint8_t* out, size_t out_capacity, size_t* out_len);

#endif
