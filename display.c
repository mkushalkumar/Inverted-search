#include "main.h"

int display_database(hash_table *hash_t)
{
    Main_node *mtemp;
    Sub_node *stemp;

    printf("\n------------------------------------------------------------\n");
    printf("Index\tWord\t\tFile Count\tFile Name\tWord Count\n");
    printf("------------------------------------------------------------\n");

    for (int i = 0; i < 28; i++)
    {
        mtemp = hash_t[i].hashlink;

        while (mtemp != NULL)
        {
            stemp = mtemp->sublink;

            while (stemp != NULL)
            {
                printf("%d\t%-15s\t%d\t\t%-15s\t%d\n",i,mtemp->word,mtemp->file_count,stemp->fileanme,stemp->word_count);
                stemp = stemp->sublink;
            }

            mtemp = mtemp->mainlink;
        }
    }

    printf("------------------------------------------------------------\n");

    return SUCCESS;
}