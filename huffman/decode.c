#include "decode.h"
#include "tree.h"
#include "bitio.h"
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>

static int32_t read_i32_le(FILE *f) {
    uint8_t b[4];
    if (fread(b, 1, 4, f) != 4) return -1;
    return (int32_t)(b[0] | (b[1]<<8) | (b[2]<<16) | (b[3]<<24));
}

static int64_t read_i64_le(FILE *f) {
    uint8_t b[8];
    if (fread(b, 1, 8, f) != 8) return -1;
    int64_t v = 0;
    for (int i = 0; i < 8; i++)
        v |= (int64_t)b[i] << (8*i);
    return v;
}

int decode(const char *input_path, const char *output_path) {
    FILE *in = fopen(input_path, "rb");
    if (!in) { perror("decode: fopen input"); return -1; }

    /* ── 1. Read header ────────────────────────────────────────────── */
    int32_t count = read_i32_le(in);
    if (count <= 0) { fprintf(stderr, "decode: invalid header\n"); fclose(in); return -1; }

    long freq[ALPHABET] = {0};
    long total_symbols  = 0;

    for (int i = 0; i < count; i++) {
        int sym = fgetc(in);
        if (sym == EOF) { fprintf(stderr, "decode: truncated header\n"); fclose(in); return -1; }
        int64_t f = read_i64_le(in);
        freq[(uint8_t)sym] = (long)f;
        total_symbols += f;
    }

    int padding = fgetc(in);
    if (padding == EOF) { fprintf(stderr, "decode: missing padding byte\n"); fclose(in); return -1; }

    /* ── 2. Rebuild tree ───────────────────────────────────────────── */
    HNode *root = tree_build(freq);

    /* ── 3. Decode payload ─────────────────────────────────────────── */

    /*
     * Strategy: read all payload bytes into memory, then walk them bit
     * by bit — stopping early using total_symbols so we never emit
     * padding bits as bogus output.
     */
    long payload_start = ftell(in);
    fseek(in, 0, SEEK_END);
    long payload_size  = ftell(in) - payload_start;
    fseek(in, payload_start, SEEK_SET);

    if (payload_size <= 0) {
        fprintf(stderr, "decode: empty payload\n");
        hnode_free(root);
        fclose(in);
        return -1;
    }

    uint8_t *payload = malloc(payload_size);
    if (fread(payload, 1, payload_size, in) != (size_t)payload_size) {
        fprintf(stderr, "decode: payload read error\n");
        free(payload); hnode_free(root); fclose(in);
        return -1;
    }
    fclose(in);

    FILE *out = fopen(output_path, "wb");
    if (!out) { perror("decode: fopen output"); free(payload); hnode_free(root); return -1; }

    long total_bits  = payload_size * 8 - padding;
    long bits_read   = 0;
    long syms_written = 0;
    HNode *cur = root;

    while (bits_read < total_bits && syms_written < total_symbols) {
        long byte_idx = bits_read / 8;
        int  bit_pos  = 7 - (bits_read % 8);
        int  bit      = (payload[byte_idx] >> bit_pos) & 1;
        bits_read++;

        cur = bit ? cur->right : cur->left;

        if (!cur->left && !cur->right) {
            fputc(cur->symbol, out);
            syms_written++;
            cur = root;
        }
    }

    fclose(out);
    free(payload);
    hnode_free(root);
    return 0;
}
