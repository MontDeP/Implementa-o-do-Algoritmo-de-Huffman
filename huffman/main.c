#include <stdio.h>
#include <string.h>
#include "encode.h"
#include "decode.h"

static void usage(const char *prog) {
    fprintf(stderr,
        "Usage:\n"
        "  %s -c <input>  <output.huff>   compress\n"
        "  %s -d <input.huff> <output>    decompress\n",
        prog, prog);
}

int main(int argc, char *argv[]) {
    if (argc != 4) { usage(argv[0]); return 1; }

    const char *mode = argv[1];
    const char *src  = argv[2];
    const char *dst  = argv[3];

    if (strcmp(mode, "-c") == 0) {
        if (encode(src, dst) != 0) return 1;
        printf("Compressed: %s -> %s\n", src, dst);

        /* Show compression ratio */
        FILE *a = fopen(src, "rb");
        FILE *b = fopen(dst, "rb");
        if (a && b) {
            fseek(a, 0, SEEK_END); long orig = ftell(a);
            fseek(b, 0, SEEK_END); long comp = ftell(b);
            fclose(a); fclose(b);
            printf("Original : %ld bytes\n", orig);
            printf("Compressed: %ld bytes\n", comp);
            printf("Ratio    : %.2f%%\n", 100.0 * comp / orig);
        }
        return 0;
    }

    if (strcmp(mode, "-d") == 0) {
        if (decode(src, dst) != 0) return 1;
        printf("Decompressed: %s -> %s\n", src, dst);
        return 0;
    }

    usage(argv[0]);
    return 1;
}
