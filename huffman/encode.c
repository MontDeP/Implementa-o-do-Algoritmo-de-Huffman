#include "encode.h"
#include "tree.h"
#include "bitio.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>

/*
 * .huff layout:
 *   [4 bytes]       count of distinct symbols (int32, little-endian)
 *   [count * 9]     pairs: [symbol u8][frequency int64-le]
 *   [1 byte]        padding bits in last payload byte (0–7)
 *   [N bytes]       bit-packed encoded payload
 */

static void write_i32_le(FILE *f, int32_t v) {
    fputc( v        & 0xFF, f);
    fputc((v >>  8) & 0xFF, f);
    fputc((v >> 16) & 0xFF, f);
    fputc((v >> 24) & 0xFF, f);
}

static void write_i64_le(FILE *f, int64_t v) {
    for (int i = 0; i < 8; i++)
        fputc((v >> (8*i)) & 0xFF, f);
}

int encode(const char *input_path, const char *output_path) {
    FILE *in = fopen(input_path, "rb");
    if (!in) { perror("encode: fopen input"); return -1; }

    /* ── 1. Count frequencies ──────────────────────────────────────── */
    long freq[ALPHABET] = {0};
    int  c;
    while ((c = fgetc(in)) != EOF)
        freq[(uint8_t)c]++;

    int32_t count = 0;
    for (int i = 0; i < ALPHABET; i++)
        if (freq[i] > 0) count++;

    if (count == 0) {
        fprintf(stderr, "encode: input file is empty\n");
        fclose(in);
        return -1;
    }

    /* ── 2. Build tree and generate codes ──────────────────────────── */
    HNode *root = tree_build(freq);
    char  *codes[ALPHABET];
    tree_generate_codes(root, codes);
    hnode_free(root);

    /* ── 3. Open output, write header, leave placeholder for padding ── */
    FILE *out = fopen(output_path, "wb");
    if (!out) { perror("encode: fopen output"); fclose(in); return -1; }

    write_i32_le(out, count);
    for (int i = 0; i < ALPHABET; i++) {
        if (freq[i] > 0) {
            fputc((uint8_t)i, out);
            write_i64_le(out, (int64_t)freq[i]);
        }
    }

    long padding_pos = ftell(out);   /* remember where to patch */
    fputc(0, out);                   /* placeholder padding byte */

    /* ── 4. Write payload bit by bit ───────────────────────────────── */
    uint8_t buf       = 0;
    int     bit_count = 0;

    rewind(in);
    while ((c = fgetc(in)) != EOF) {
        const char *code = codes[(uint8_t)c];
        for (int i = 0; code[i]; i++) {
            buf = (buf << 1) | (code[i] - '0');
            if (++bit_count == 8) {
                fputc(buf, out);
                buf       = 0;
                bit_count = 0;
            }
        }
    }

    /* Flush remaining bits */
    int padding = 0;
    if (bit_count > 0) {
        padding = 8 - bit_count;
        buf <<= padding;
        fputc(buf, out);
    }

    /* ── 5. Patch the padding byte ─────────────────────────────────── */
    fseek(out, padding_pos, SEEK_SET);
    fputc((uint8_t)padding, out);

    fclose(out);
    fclose(in);
    for (int i = 0; i < ALPHABET; i++) free(codes[i]);
    return 0;
}
