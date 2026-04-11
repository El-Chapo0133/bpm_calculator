#include "id3v2_tag_parser.h"
#include "../mp3.h"
#include <assert.h>

char *prepare_id3v2_tag_buffer(ID3v2 id3v2, char *buffer) {
        int size;
        char *tags_buffer;

        size = id3v2_calc_size(id3v2.size);
        tags_buffer = malloc(size);
        assert(tags_buffer);
        memcpy(tags_buffer, buffer + ID3v2_LENGTH, size);

        return (tags_buffer);
}
ID3v2_tag *parse_id3v2_tags(char *buffer, int buffer_size) {
        ID3v2_tag_tree *tag_tree_head;
        int i;
        char tag_temp[5];
        ID3v2_tag *tag_head = NULL, *current;
        ID3v2_tag_header current_header;
        int offset = 0, tag_data_size;

        tag_tree_head = load_id3v2_tag_tree();

        while (offset < buffer_size) {
                /* checks if the next tag is a valid tag */
                memcpy(&tag_temp, buffer + offset, 4);
                if (!check_tag_exists(tag_tree_head, tag_temp)) {
                        /* checks for 4 `\0` which indicate the end of tag list
                         * if not, check for id3v2 valid chars for a custom
                         * tag_tree_head
                         */
                        if (is_tag_only_null(tag_temp) &&
                            !is_tag_chars_valid(tag_temp))
                                break;
                        /* here we expect a custom tag
                         * lookup for a size in expected place
                         * memcpy the 4 bytes of size */
                        memcpy(&tag_temp, buffer + offset + 4, 4);
                        if (is_tag_only_null(tag_temp))
                                break;
                        /* if the 4 bytes are not null,
                         * proceed as if it's a normal TAG */
                }

                /* memcpy the header of the tag (tag, flags and size) */
                memcpy(&current_header, buffer + offset,
                       ID3V2_TAG_HEADER_LENGTH);
                tag_data_size = id3v2_calc_size(current_header.size);
                if (tag_data_size == 0) /* incorrect tag, early end */
                        break;
                if (!tag_head) { /* first tag */
                        tag_head = create_new_tag(current_header);
                        current = tag_head;
                } else {
                        current->next = create_new_tag(current_header);
                        current = current->next;
                }
                /* memcpy the tag value into tag->data */
                memcpy(current->data, buffer + offset + 10, tag_data_size);
                /* increased offset by tag size */
                offset += ID3V2_TAG_HEADER_LENGTH + tag_data_size;
        }

        free_tag_tree(tag_tree_head);
        return (tag_head);
}

int is_tag_chars_valid(char tag[4]) {
        int i;
        for (i = 0; i < 4; i++) {
                if (!id3v2_is_valid_char_tag(tag[i])) {
                        return (false);
                }
        }
        return (true);
}
int is_tag_only_null(char tag[4]) {
        int i;

        for (i = 0; i < 4; i++) {
                if (tag[i] != 0) {
                        return (false);
                }
        }
        return (true);
}

ID3v2_tag *create_new_tag(ID3v2_tag_header header) {
        ID3v2_tag *tag;
        char *buffer;

        tag = malloc(sizeof(ID3v2_tag));
        buffer = malloc(id3v2_calc_size(header.size));
        assert(tag);
        assert(buffer);

        /* can't memcpy(&tag, &header, sizeof(ID3v2_tag_header)); */
        memcpy(&tag->tag, &header.tag, 4);
        memcpy(&tag->size, &header.size, 4);
        memcpy(&tag->flags, &header.flags, 2);
        tag->data = buffer;
        tag->next = NULL;
        return (tag);
}

void free_id3v2_tags(ID3v2_tag *head) {
        ID3v2_tag *current, *temp;

        current = head;
        while (current) {
                temp = current->next;
                free(current->data);
                free(current);

                current = temp;
        }
}

void print_tags(ID3v2_tag *tag_head) {
        ID3v2_tag *current = tag_head;
        int i, tag_data_size;

        printf("= ID3v2 Tag Printer ====\n");
        while (current) {
                tag_data_size = id3v2_calc_size(current->size);
                printf(" Identifier: %s\n", current->tag);
                printf(" Data Size : %i\n", tag_data_size);
                printf(" Flags     : ");
                for (i = 0; i < 8; i++) { /* prints 8 bits of the flags char */
                        printf("%i ", (current->flags[0] >> i) && 1);
                }
                for (i = 0; i < 8; i++) { /* prints 8 bits of the flags char */
                        printf("%i ", (current->flags[1] >> i) && 1);
                }
                printf("\n Tag Value : ");
                for (i = 0; i < tag_data_size; i++) {
                        if (current->data[i] == 0) { /* NULL char */
                                printf("\\0");
                        } else {
                                printf("%c", current->data[i]);
                        }
                }

                printf("\n========================\n");

                current = current->next;
        }
}
