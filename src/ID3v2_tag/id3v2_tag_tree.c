#include "id3v2_tag_tree.h"
#include "../mp3.h"

ID3v2_tag_tree *load_id3v2_tag_tree() {
        char possible_tags[TAG_COUNT][TAG_LENGTH] = {
            "AENC", "APIC", "ASPI", "COMM", "COMR", "ENCR", "EQU2", "ETCO",
            "GEOB", "GRID", "LINK", "MCDI", "MLLT", "OWNE", "PRIV", "PCNT",
            "POPM", "POSS", "RBUF", "RVA2", "RVRB", "SEEK", "SIGN", "SYLT",
            "SYTC", "TALB", "TBPM", "TCOM", "TCON", "TCOP", "TDEN", "TDLY",
            "TDOR", "TDRC", "TDRL", "TDTG", "TENC", "TEXT", "TFLT", "TIPL",
            "TIT1", "TIT2", "TIT3", "TKEY", "TLAN", "TLEN", "TMCL", "TMED",
            "TMOO", "TOAL", "TOFN", "TOLY", "TOPE", "TOWN", "TPE1", "TPE2",
            "TPE3", "TPE4", "TPOS", "TPRO", "TPUB", "TRCK", "TRSN", "TRSO",
            "TSOA", "TSOP", "TSOT", "TSRC", "TSSE", "TSST", "TYER", "TXXX",
            "UFID", "USER", "USLT", "WCOM", "WCOP", "WOAF", "WOAR", "WOAS",
            "WORS", "WPAY", "WPUB", "WXXX"};
        int i, j;
        char char_to_push;
        ID3v2_tag_tree *head, *current, *next;

        head = create_new_node(NULL); /* head of the tree */
        current = head;

        for (i = 0; i < TAG_COUNT; i++) {
                for (j = 0; j < TAG_LENGTH; j++) {
                        char_to_push = possible_tags[i][j];
                        /* tries to find the next character */
                        next = node_has_char(current, char_to_push);
                        /* if not found, create it and append to childs */
                        if (!next) {
                                next = create_new_node(char_to_push);
                                append_node_to_childs(current, next);
                        }
                        current = next;
                }
                current = head;
        }
        return (head);
}

/**
 * checks if a tag exists in the given id3v2_tag_tree
 * @head: head of the id3v2_tag_tree
 * Returns true or false
 */
int check_tag_exists(ID3v2_tag_tree *head, char tag[4]) {
        ID3v2_tag_tree *temp = head;
        int i;

        for (i = 0; i < TAG_LENGTH; i++) {
                if (!id3v2_is_valid_char_tag(tag[i]))
                        return (false);
                temp = node_has_char(temp, tag[i]);
                if (!temp)
                        return (false);
        }

        return (true);
}
/**
 * Frees the whole tree under the given node
 * @node: node used as the head of the tree to free
 * Note: currently only a char is used and freed
 */
void free_tag_tree(ID3v2_tag_tree *node) {
        ID3v2_tag_tree *temp;

        if (!node)
                return;

        /* recursivly free the nodes starting from the bottom */
        /* A
         * B C
         * D E F G
         *
         * Will free D>E>F>G>B>C>A
         */
        while (node->childs) {
                temp = node->childs;
                node->childs = node->childs->next;
                free_tag_tree(temp);
        }
        free(node->childs);
        free(node);
}
/**
 * Create a new id3v2_tag_tree node with the given char
 * @c: char to use as content
 * Note: childs and next are NULL at creation
 */
ID3v2_tag_tree *create_new_node(char c) {
        ID3v2_tag_tree *node;

        node = malloc(sizeof(ID3v2_tag_tree));
        if (!node)
                return NULL;

        node->c = c;
        node->childs = NULL;
        node->next = NULL;

        return (node);
}
/**
 * append the given id3v2_tag_tree node to his childs
 * @current: node to append to
 * @child: child to be appened to the list of childs
 */
void append_node_to_childs(ID3v2_tag_tree *current, ID3v2_tag_tree *child) {
        ID3v2_tag_tree *temp = current->childs;

        if (!temp) { /* first child of `current` */
                current->childs = child;
                return;
        }
        /* move ptr to the last of the childs in the list */
        while (temp->next != NULL) {
                temp = temp->next;
        }

        temp->next = child; /* append the child at the end */
}
/**
 * Checks if a given node has the given char in it's childs
 * It will go through his childs in 1 layer only
 * @node: node to check his childs
 * Returns the node that has the wanted char or NULL
 */
ID3v2_tag_tree *node_has_char(ID3v2_tag_tree *node, char c) {
        ID3v2_tag_tree *temp = node->childs;

        while (temp != NULL) {
                if (temp->c == c)
                        return temp;
                temp = temp->next;
        }

        return NULL;
}
