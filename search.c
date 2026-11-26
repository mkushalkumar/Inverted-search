#include "main.h"

int search_database(hash_table *hash_t)
{
    char word[100];

    printf("Enter the word to search : ");
    scanf("%s", word);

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

    while (mtemp != NULL)
    {
        if (strcmp(mtemp->word, word) == 0)
        {
            printf("\nWord Found\n");
            printf("Word : %s\n", mtemp->word);
            printf("File Count : %d\n", mtemp->file_count);

            Sub_node *stemp = mtemp->sublink;

            while (stemp != NULL)
            {
                printf("File Name : %s\tWord Count : %d\n",
                       stemp->fileanme,
                       stemp->word_count);

                stemp = stemp->sublink;
            }

            return SUCCESS;
        }

        mtemp = mtemp->mainlink;
    }

    printf("Word not found\n");

    return FAILURE;
}