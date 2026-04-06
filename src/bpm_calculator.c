#include "mp3.h"

int main(int argc, char **argv) {
        FILE *f;
        char *buffer, *tag_buffer;
        int buffer_size;
        ID3v2 id3v2;
        ID3v2_tag *tag_head;

        f = open_file_from_args(argc, argv);
        if (!f) {
                printf("No mp3 file given :(\n");
                return EXIT_FAILURE;
        }

        buffer = malloc_and_load_file(f);
        buffer_size = get_file_size(f);

        if (!has_id3v2(buffer, buffer_size)) {
                printf("No ID3v2 found, file is ICORRECT!\n");
                return EXIT_FAILURE;
        }

        id3v2 = process_id3v2(buffer);

        if (!has_id3v1(buffer, buffer_size)) {
                printf("No ID3v1 found :(\n");
        }


        tag_buffer = prepare_id3v2_tag_buffer(id3v2, buffer);
        tag_head = parse_id3v2_tags(tag_buffer, id3v2_calc_size(id3v2.size));
        print_tags(tag_head);

        return EXIT_SUCCESS;
}

