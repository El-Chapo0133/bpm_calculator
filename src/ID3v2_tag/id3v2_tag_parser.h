#ifndef ID3V2_TAG_PARSER
#define ID3V2_TAG_PARSER

#include "../mp3.h" 

#define ID3V2_TAG_HEADER_LENGTH 10

typedef struct ID3v2_tag_header {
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

char *prepare_id3v2_tag_buffer(ID3v2 id3v2, char *buffer);
ID3v2_tag *parse_id3v2_tags(char *buffer, int buffer_size);
ID3v2_tag *create_new_tag(ID3v2_tag_header header);
void print_tags(ID3v2_tag *tag_head);

#endif
