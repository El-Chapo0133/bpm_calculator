#ifndef ID3V2_TAG_TREE
#define ID3V2_TAG_TREE

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define TAG_COUNT 84
#define TAG_LENGTH 4

typedef struct id3v2_tag_tree_s {
        char c;
        struct id3v2_tag_tree_s *childs;
        struct id3v2_tag_tree_s *next;
} ID3v2_tag_tree;

/* return the head of the tree
 * the tree will have 5 layers, the head and 4 for each chars */
ID3v2_tag_tree *load_id3v2_tag_tree();
/* goes through the tree to check if the tag exists */
int check_tag_exists(ID3v2_tag_tree *node, char tag[4]);

/* free the whole tree */
void free_tag_tree(ID3v2_tag_tree *head);

/* create a new node with the given char and NULL next and childs */
ID3v2_tag_tree *create_new_node(char c);
/* crawls through the node childs to check if on of them has the char `c` */
ID3v2_tag_tree *node_has_char(ID3v2_tag_tree *node, char c);
/* happens a node `child` to the childs of the node `current` */
void append_node_to_childs(ID3v2_tag_tree *current, ID3v2_tag_tree *child);

#endif
