#include "invert.h"

int create_HT(hash_t *arr, int size, f_name *head_file)
{
    // loop of file names 
    while(head_file)
    {
        FILE *fp = fopen(head_file->f_name, "r");
        if(fp == NULL)
        {
            printf("ERROR : file not found\n");
            return FAILURE;
        }
        char word[20];

        // reading words from file
        while(fscanf(fp, "%s", word) != EOF)
        {
            // normalize word lowercase
            for(int i = 0; word[i]; i++)
                word[i] = tolower(word[i]);

            // core operation
            if(insert_word(arr, word, head_file->f_name) == FAILURE)
            {
                printf("ERROR : insertion failed\n");
                fclose(fp);
                return FAILURE;
            }
        }
        fclose(fp);
        head_file = head_file->link;
    }
    return SUCCESS;
}