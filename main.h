#ifndef MAIN_H
#define MAIN_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define SUCCESS 0
#define FAILURE -1

typedef struct file_name
{
    char file_name[50];
    struct file_name *filelink;

} File_name;

typedef struct sub_node
{
    char fileanme[50];
    int word_count;
    struct sub_node *sublink;

} Sub_node;

typedef struct main_node
{
    char word[100];
    int file_count;
    struct main_node *mainlink;
    Sub_node *sublink;
} Main_node;

typedef struct hashtable
{
    int index;
    Main_node *hashlink;

} hash_table;

int create_database(hash_table *, File_name *);
int display_database(hash_table* );
int display_database(hash_table *);
int search_database(hash_table *);
int save_database(hash_table *);
int update_database(hash_table *);


#endif