/*******************************************************
 * This file describe utilitaries for the bpm_calculator
 * project
 *
 */

#include "mp3.h"

int id3v2_calc_size(char size[4]) {
        int result = 0, i;

        /* size field needs to be shifted to add weigth
         * first bit are the first 8, second the next 8 etc
         *
         * To be put simple, 3 chars becomes 1 int
         *
         * Exemple :
         * 00000000
         * 00000000
         * 00000001
         * 00000000
         * Becomes :
         * 00000000000000000000000100000000
         * Which is an int :)
         */
        for (i = 0; i < 4; i++) {
                result += size[3 - i] << (8 * i);
        }

        return result;
}

void print_id3v2(ID3v2 id3v2) {
        int i;

        printf("= ID3v2 Print ==========\n");
        printf(" %s - version %i.%i\n", id3v2.identifier, id3v2.major[0],
               id3v2.minor[0]);
        printf(" Flags: ");
        for (i = 0; i < 8; i++) { /* prints 8 bits of the flags char */
                printf("%i ", (id3v2.flags[0] >> i) && 1);
        }
        printf("\n size : %i\n========================\n",
               id3v2_calc_size(id3v2.size));
}

/**
 * Check if a character is in 0-9 or A-Z
 * This is used to determine if it's a valid id3v2 TAG char
 */
int id3v2_is_valid_char_tag(char c) {
        return ((c >= '0') && (c <= '9')) || ((c >= 'A') && (c <= 'Z'));
}

/**
 * Get the size of a given FILE
 * Will seek to the end, then ftell and seek back to 0
 */
int get_file_size(FILE *f) {
        int result;

        fseek(f, 0, SEEK_END);
        result = ftell(f);
        fseek(f, 0, SEEK_SET);

        return (result);
}

/**
 * Will get the file size and malloc this size into
 * a char* buffer
 * Then will fgets the file content into that buffer
 */
char *malloc_and_load_file(FILE *f) {
        int file_size;
        char *buffer;

        file_size = get_file_size(f);
        buffer = malloc(sizeof(char) * file_size);
        if (!buffer) {
                printf("Cannot malloc %i chars :(\n", file_size);
                return (NULL);
        }

        fgets(buffer, file_size, f);

        return (buffer);
}

/**
 * Open the file from the 1th arg in argv
 * Returns NULL if no arg found
 */
FILE *open_file_from_args(int argc, char **argv) {
        FILE *f;
        if (argc < 2)
                return (NULL);
        f = fopen(argv[1], "r");
        return (f);
}

/**
 * Process the first 10 bytes of the file buffer
 * into ID3v2 struct
 * Note: use this after checking has_id3v2()
 */
ID3v2 process_id3v2(char *buffer) {
        ID3v2 id3v2;

        memcpy(&id3v2, buffer, ID3v2_LENGTH);
        print_id3v2(id3v2);

        return (id3v2);
}

/**
 * Will check for ID3v2 "ID3" in the first 3 byte of the
 * file buffer
 * Note: ID3v2 is REQUIRED
 */
int has_id3v2(char *buffer, int buffer_size) {
        int i;
        char tag[4] = "ID3";
        if (buffer_size < 10) /* id3v2 is 10 bytes */
                return (false);

        for (i = 0; i < 3; i++) {
                if (buffer[i] != tag[i])
                        return (false);
        }
        return (true);
}

/**
 * Will check for ID3v1 "TAG" 128 bytes at the end of the
 * file buffer
 * Note: ID3v1 is NOT required
 */
int has_id3v1(char *buffer, int buffer_size) {
        int i;
        char tag[4] = "TAG";

        if (buffer_size < 128) /* id3v1 is 128 bytes */
                return (false);

        for (i = 0; i < 3; i++) {
                if (buffer[buffer_size - 128 + i] != tag[i])
                        return (false);
        }
        return (true);
}
