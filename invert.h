#ifndef INVERT_H
#define INVERT_H

#include <stdio.h>
#include <string.h>
#include <strings.h>
#include <stdlib.h>
#include <ctype.h>

#define SUCCESS		1
#define FAILURE		0
#define MAGIC_STRING "$@"

typedef struct s_node
{
    int w_count;
    char f_name[20];
    struct s_node *link;
}sub_node;

typedef struct m_node
{
    char word[20];
    int f_count;
    struct m_node *link;
    struct s_node *sub_link;
}main_node;

typedef struct node
{
    int index;
    struct m_node *link;
}hash_t;

typedef struct f_node
{
    char f_name[20];
    struct f_node *link;
}f_name;

int cla_validation(int argc, char *argv[], f_name **);
int duplicate(f_name *, char *);
int hash_function(char *);
void initialize_HT(hash_t *, int);
int empty_HT(hash_t *, int);
void destroy_HT(hash_t *, int);
int insert_word(hash_t *, char *, char *);

int create_HT(hash_t *, int, f_name *);
void display_HT(hash_t *, int);
void search_HT(hash_t *);
int save_HT(hash_t *, int);
int update_HT(hash_t *, int, f_name *);

int insert_first(f_name **, char *);
void print_list(f_name *);

#endif