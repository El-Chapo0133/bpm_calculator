#ifndef MP3
#define MP3

#include "ID3v2_tag/id3v2_tag_tree.h"

#define ID3v1_LENGTH 128
#define ID3v2_LENGTH 10
#define true 1
#define false 0

typedef struct {
        char header[3];
        char title[30];
        char artist[30];
        char album[30];
        char year[4];
        char comment[30];
        char genre[1];
} ID3v1;

typedef struct {
        char identifier[3];
        char major[1];
        char minor[1];
        char flags[1];
        char size[4];
} ID3v2;

#include "ID3v2_tag/id3v2_tag_parser.h"

/* ID3v2 functions utils */
int id3v2_calc_size(char size[4]);
int id3v2_is_valid_char_tag(char c);
void print_id3v2(ID3v2 id3v2);
int has_id3v2(char *buffer, int buffer_size);
ID3v2 process_id3v2(char *buffer);
int has_id3v1(char *buffer, int buffer_size);

/* FILE function utils */
int get_file_size(FILE *f);
FILE *open_file_from_args(int argc, char **argv);
char *malloc_and_load_file(FILE *f);


#endif
