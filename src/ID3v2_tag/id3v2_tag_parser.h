#ifndef ID3V2_TAG_PARSER
#define ID3V2_TAG_PARSER

#include "../mp3.h"

#define ID3V2_TAG_HEADER_LENGTH 10

typedef struct {
        char tag[4];
        char size[4];
        char flags[2];
} ID3v2_tag_header;
typedef struct ID3v2_tag {
        char tag[4];
        char size[4];
        char flags[2];
        char *data;
        struct ID3v2_tag *next;
} ID3v2_tag;

/* memcpy the mp3 buffer at the right size for tag parsing */
char *prepare_id3v2_tag_buffer(ID3v2 id3v2, char *buffer);
/* parse the given buffer into a list of ID3v2_tag */
ID3v2_tag *parse_id3v2_tags(char *buffer, int buffer_size);
/* create a new ID3v2_tag from the given tag header */
ID3v2_tag *create_new_tag(ID3v2_tag_header header);
/* print the tags in a nice way */
void print_tags(ID3v2_tag *tag_head);
/* crawls through the list to free the buffers and the tags */
void free_id3v2_tags(ID3v2_tag *head);
/* checks if 4 chars are \0 */
int is_tag_only_null(char tag[4]);
/* checks if all 4 chars are valid id3v2 tag chars */
int is_tag_chars_valid(char tag[4]);

#endif
