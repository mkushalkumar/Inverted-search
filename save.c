#include "main.h"

int save_database(hash_table *hash_t)
{
    char filename[50];

    printf("Enter file name to save database : ");
    scanf("%s", filename);

    FILE *fp = fopen(filename, "w");

    if (fp == NULL)
    {
        printf("Unable to open file\n");
        return FAILURE;
    }

    Main_node *mtemp;
    Sub_node *stemp;

    for (int i = 0; i < 28; i++)
    {
        mtemp = hash_t[i].hashlink;

        while (mtemp != NULL)
        {
            fprintf(fp, "#%d;%s;%d;",i,mtemp->word,mtemp->file_count);

            stemp = mtemp->sublink;

            while (stemp != NULL)
            {
                fprintf(fp, "%s;%d;",stemp->fileanme,stemp->word_count);

                stemp = stemp->sublink;
            }

            fprintf(fp, "#\n");

            mtemp = mtemp->mainlink;
        }
    }

    fclose(fp);

    return SUCCESS;
}