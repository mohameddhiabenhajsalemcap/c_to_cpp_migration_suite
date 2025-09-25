#ifndef PACKET_H
#define PACKET_H

#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef struct HeaderBits {
    unsigned version:4;
    unsigned type:3;
    unsigned flags:5;
    unsigned length:20;
} HeaderBits;

typedef union Header {
    HeaderBits bits;
    uint32_t   raw;
} Header;

#ifdef __cplusplus
}
#endif

#endif /* PACKET_H */