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
        int i, early_end = false;
        char tag_temp[5];
        ID3v2_tag *tag_head = NULL, *current;
        ID3v2_tag_header current_header;
        int offset = 0, tag_data_size;

        tag_tree_head = load_id3v2_tag_tree();

        while (offset < buffer_size) {
                /* checks if the next tag is a valid tag */
                memcpy(&tag_temp, buffer + offset, 4);
                if (!check_tag_exists(tag_tree_head, tag_temp)) {
                        /* checks for 4 `\0` which indicate the end of tag list */
                        early_end = true;
                        for (i = 0; i < 4; i++) {
                                if (tag_temp[i] != 0) {
                                        early_end = false;
                                        break;
                                }
                        }
                        /* TODO: try to find a size */
                        if (early_end) {
                                /* this should return the offset */
                                break;
                        }
                }
                
                /* memcpy the header of the tag (tag, flags and size) */
                memcpy(&current_header, buffer + offset, ID3V2_TAG_HEADER_LENGTH);
                tag_data_size = id3v2_calc_size(current_header.size);
                if (!tag_head) { /* first tag */
                        tag_head = create_new_tag(current_header);
                        current = tag_head;
                }
                else {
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
ID3v2_tag *create_new_tag(ID3v2_tag_header header) {
        ID3v2_tag *tag;
        char *buffer;

        tag = malloc(sizeof(ID3v2_tag));
        assert(tag);
        buffer = malloc(id3v2_calc_size(header.size));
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
                        }
                        else {
                                printf("%c", current->data[i]);
                        }
                }

                printf("\n========================\n");

                current = current->next;
        }
}
