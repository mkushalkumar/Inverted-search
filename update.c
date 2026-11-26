#include "main.h"

int update_database(hash_table *hash_t)
{
    char filename[50];

    printf("Enter saved file name : ");
    scanf("%s", filename);

    FILE *fp = fopen(filename, "r");

    if (fp == NULL)
    {
        printf("File not found\n");
        return FAILURE;
    }

    char str[500];

    while (fscanf(fp, "%s", str) != EOF)
    {
        if (str[0] != '#')
        {
            continue;
        }

        int index;
        char word[100];
        int file_count;

        char fname[50];
        int word_count;

        char *token;

        token = strtok(str, "#;");
        index = atoi(token);

        token = strtok(NULL, "#;");
        strcpy(word, token);

        token = strtok(NULL, "#;");
        file_count = atoi(token);

        /* Create main node */
        Main_node *new_main = malloc(sizeof(Main_node));

        if (new_main == NULL)
        {
            return FAILURE;
        }

        strcpy(new_main->word, word);
        new_main->file_count = file_count;
        new_main->mainlink = NULL;
        new_main->sublink = NULL;

        Sub_node *prev_sub = NULL;

        /* Remaining tokens are filename and wordcount */
        while (1)
        {
            token = strtok(NULL, "#;");

            if (token == NULL)
            {
                break;
            }

            strcpy(fname, token);

            token = strtok(NULL, "#;");

            if (token == NULL)
            {
                break;
            }

            word_count = atoi(token);

            Sub_node *new_sub = malloc(sizeof(Sub_node));

            if (new_sub == NULL)
            {
                return FAILURE;
            }

            strcpy(new_sub->fileanme, fname);
            new_sub->word_count = word_count;
            new_sub->sublink = NULL;

            if (new_main->sublink == NULL)
            {
                new_main->sublink = new_sub;
            }
            else
            {
                prev_sub->sublink = new_sub;
            }

            prev_sub = new_sub;
        }

        /* Insert main node */
        if (hash_t[index].hashlink == NULL)
        {
            hash_t[index].hashlink = new_main;
        }
        else
        {
            Main_node *mtemp = hash_t[index].hashlink;

            while (mtemp->mainlink != NULL)
            {
                mtemp = mtemp->mainlink;
            }

            mtemp->mainlink = new_main;
        }
    }

    fclose(fp);

    return SUCCESS;
}