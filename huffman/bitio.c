#include "bitio.h"
#include <stdlib.h>

/* ── BitWriter ────────────────────────────────────────────────────── */

BitWriter *bw_open(const char *path) {
    BitWriter *bw = malloc(sizeof *bw);
    bw->file      = fopen(path, "wb");
    bw->buf       = 0;
    bw->bit_count = 0;
    return bw;
}

void bw_write_bit(BitWriter *bw, int bit) {
    bw->buf = (bw->buf << 1) | (bit & 1);
    if (++bw->bit_count == 8) {
        fputc(bw->buf, bw->file);
        bw->buf       = 0;
        bw->bit_count = 0;
    }
}

void bw_write_byte(BitWriter *bw, uint8_t byte) {
    for (int i = 7; i >= 0; i--)
        bw_write_bit(bw, (byte >> i) & 1);
}

/* Returns how many padding bits were added (0–7). */
int bw_flush(BitWriter *bw) {
    if (bw->bit_count == 0) return 0;
    int padding = 8 - bw->bit_count;
    bw->buf <<= padding;
    fputc(bw->buf, bw->file);
    bw->buf       = 0;
    bw->bit_count = 0;
    return padding;
}

void bw_close(BitWriter *bw) {
    fclose(bw->file);
    free(bw);
}

/* ── BitReader ────────────────────────────────────────────────────── */

BitReader *br_open(const char *path) {
    BitReader *br = malloc(sizeof *br);
    br->file      = fopen(path, "rb");
    br->buf       = 0;
    br->bits_left = 0;
    return br;
}

int br_read_bit(BitReader *br) {
    if (br->bits_left == 0) {
        int c = fgetc(br->file);
        if (c == EOF) return -1;
        br->buf       = (uint8_t)c;
        br->bits_left = 8;
    }
    br->bits_left--;
    return (br->buf >> br->bits_left) & 1;
}

int br_read_byte(BitReader *br) {
    int byte = 0;
    for (int i = 0; i < 8; i++) {
        int bit = br_read_bit(br);
        if (bit == -1) return -1;
        byte = (byte << 1) | bit;
    }
    return byte;
}

void br_close(BitReader *br) {
    fclose(br->file);
    free(br);
}
