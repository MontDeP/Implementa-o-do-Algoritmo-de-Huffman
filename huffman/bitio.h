#ifndef BITIO_H
#define BITIO_H

#include <stdio.h>
#include <stdint.h>

typedef struct {
    FILE   *file;
    uint8_t buf;
    int     bit_count;  /* bits used in buf (write) or bits remaining (read) */
} BitWriter;

typedef struct {
    FILE   *file;
    uint8_t buf;
    int     bits_left;
} BitReader;

BitWriter *bw_open(const char *path);
void       bw_write_bit(BitWriter *bw, int bit);
void       bw_write_byte(BitWriter *bw, uint8_t byte);
int        bw_flush(BitWriter *bw);   /* returns number of padding bits written */
void       bw_close(BitWriter *bw);

BitReader *br_open(const char *path);
int        br_read_bit(BitReader *br);   /* returns 0/1, or -1 on EOF */
int        br_read_byte(BitReader *br);  /* returns byte value, or -1 on EOF */
void       br_close(BitReader *br);

#endif
