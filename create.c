#include "main.h"

int create_database(hash_table *hash_t, File_name *file)
{
    FILE *fptr;
    char word[100];

    File_name *ftemp = file;

    while (ftemp != NULL)
    {
        fptr = fopen(ftemp->file_name, "r");

        if (fptr == NULL)
        {
            printf("Unable to open file %s\n", ftemp->file_name);
            return FAILURE;
        }

        while (fscanf(fptr, "%s", word) != EOF)
        {
            int index;

            /* Find index */
            if (word[0] >= 'A' && word[0] <= 'Z')
            {
                index = word[0] - 'A';
            }
            else if (word[0] >= 'a' && word[0] <= 'z')
            {
                index = word[0] - 'a';
            }
            else if (word[0] >= '0' && word[0] <= '9')
            {
                index = 26;
            }
            else
            {
                index = 27;
            }

            Main_node *mtemp = hash_t[index].hashlink;
            Main_node *mprev = NULL;

            int word_found = 0;

            /* Search word in main node */
            while (mtemp != NULL)
            {
                if (strcmp(mtemp->word, word) == 0)
                {
                    word_found = 1;

                    Sub_node *stemp = mtemp->sublink;
                    Sub_node *sprev = NULL;

                    int file_found = 0;

                    /* Search file in sub node */
                    while (stemp != NULL)
                    {
                        if (strcmp(stemp->fileanme, ftemp->file_name) == 0)
                        {
                            stemp->word_count++;
                            file_found = 1;
                            break;
                        }

                        sprev = stemp;
                        stemp = stemp->sublink;
                    }

                    /* File not found */
                    if (file_found == 0)
                    {
                        Sub_node *new_sub = malloc(sizeof(Sub_node));

                        if (new_sub == NULL)
                        {
                            return FAILURE;
                        }

                        strcpy(new_sub->fileanme, ftemp->file_name);
                        new_sub->word_count = 1;
                        new_sub->sublink = NULL;

                        sprev->sublink = new_sub;

                        mtemp->file_count++;
                    }

                    break;
                }

                mprev = mtemp;
                mtemp = mtemp->mainlink;
            }

            /* Word not found -> create new main node */
            if (word_found == 0)
            {
                Main_node *new_main = malloc(sizeof(Main_node));

                if (new_main == NULL)
                {
                    return FAILURE;
                }

                strcpy(new_main->word, word);
                new_main->file_count = 1;
                new_main->mainlink = NULL;

                Sub_node *new_sub = malloc(sizeof(Sub_node));

                if (new_sub == NULL)
                {
                    return FAILURE;
                }

                strcpy(new_sub->fileanme, ftemp->file_name);
                new_sub->word_count = 1;
                new_sub->sublink = NULL;

                new_main->sublink = new_sub;

                /* Empty bucket */
                if (hash_t[index].hashlink == NULL)
                {
                    hash_t[index].hashlink = new_main;
                }
                else
                {
                    mprev->mainlink = new_main;
                }
            }
        }

        fclose(fptr);

        ftemp = ftemp->filelink;
    }

    return SUCCESS;
}