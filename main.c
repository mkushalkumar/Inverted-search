/*documentation :-

Name :- kushal kumar.
start date :- 27/04/2025.
description :-  The purpose of storing an index is to optimize speed and performance in finding relevant documents for a search query.
 Without an index, the search engine would 
 scan every document in the corpus, which would require considerable time and computing power

*/

#include "main.h"

int main(int argc, char *argv[])
{
    FILE *fp;

    File_name *fhead = NULL;
    File_name *temp;
    File_name *newnode;
    int create_flag = 0;
    int update_flag = 0;

    /* Hash table */
    hash_table hash_t[28];

    /* Initialize hash table */
    for (int i = 0; i < 28; i++)
    {
        hash_t[i].index = i;
        hash_t[i].hashlink = NULL;
    }

    /* Check arguments */
    if (argc < 2)
    {
        printf("ERROR : Insufficient arguments\n");
        return FAILURE;
    }

    /* Validate files and store filenames */
    for (int i = 1; i < argc; i++)
    {
        /* Check extension */
        char *ext = strrchr(argv[i], '.');

        if (ext == NULL || strcmp(ext, ".txt") != 0)
        {
            printf("ERROR : %s is not a txt file\n", argv[i]);
            continue;
        }

        /* Open file */
        fp = fopen(argv[i], "r");

        if (fp == NULL)
        {
            printf("ERROR : %s file does not exist\n", argv[i]);
            continue;
        }

        fclose(fp);

        /* Duplicate file check */
        temp = fhead;

        int duplicate = 0;

        while (temp != NULL)
        {
            if (strcmp(temp->file_name, argv[i]) == 0)
            {
                duplicate = 1;
                break;
            }

            temp = temp->filelink;
        }

        if (duplicate)
        {
            printf("INFO : %s already added\n", argv[i]);
            continue;
        }

        /* Create new filename node */
        newnode = malloc(sizeof(File_name));

        if (newnode == NULL)
        {
            printf("ERROR : Memory allocation failed\n");
            return FAILURE;
        }

        strcpy(newnode->file_name, argv[i]);
        newnode->filelink = NULL;

        /* Insert node */
        if (fhead == NULL)
        {
            fhead = newnode;
        }
        else
        {
            temp = fhead;

            while (temp->filelink != NULL)
            {
                temp = temp->filelink;
            }

            temp->filelink = newnode;
        }
    }

    /* No valid files */
    if (fhead == NULL)
    {
        printf("ERROR : No valid files available\n");
        return FAILURE;
    }

    int choice = 0;

    while (choice != 6)
    {
        printf("\n1. Create Database\n");
        printf("2. Display Database\n");
        printf("3. Search Database\n");
        printf("4. Save Database\n");
        printf("5. Update Database\n");
        printf("6. Exit\n");

        printf("Enter your choice : ");
        scanf("%d", &choice);

        switch (choice)
        {
        case 1:

            if (create_flag == 1)
            {
                if (create_database(hash_t, fhead) == SUCCESS)
                {
                    printf("Database created successfully\n");
                    create_flag=1;
                }
                else
                {
                    printf("Database creation failed\n");
                }
            }
            else
            {
                printf("not possible to create\n");
            }

                break;

            case 2:

                display_database(hash_t);

                break;

            case 3:

                search_database(hash_t);

                break;

            case 4:

                save_database(hash_t);

                printf("Database saved successfully\n");

                break;

            case 5:

            if(update_flag==0)
            {

                update_database(hash_t);

                printf("Database updated successfully\n");
                update_flag=1;
            }
            else
            {
                printf("error ! not possible to update again\n");
            }

                break;

            case 6:

                printf("Exiting program...\n");

                break;

            default:

                printf("Invalid choice\n");
            }
        }

        return SUCCESS;
    }