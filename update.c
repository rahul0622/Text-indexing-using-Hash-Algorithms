#include "invert.h"

int update_HT(hash_t *arr, int size, f_name *file_head)
{
    char file_name[20];
    printf("Enter the filename:");
    scanf(" %s",file_name);

    //  validate the backup-file
    char *ext = strrchr(file_name,'.'), buffer[256];
    if(ext == NULL || strcmp(ext,".txt") != 0)
    {
        printf("ERROR: file type invalid\n");
        return FAILURE;
    }

    // open the file
    FILE *fp = fopen(file_name,"r");
    if(fp == NULL)
    {
        printf("ERROR: file access interrupted\n");
        return FAILURE;
    }

    //  vaildate MAGIC_STRING
    if(fgets(buffer,sizeof(buffer),fp) == NULL)
    {
        printf("ERROR: File is empty\n");
        fclose(fp);
        return FAILURE;
    }

    buffer[strcspn(buffer, "\n")] = '\0';
    if(strcmp(buffer,MAGIC_STRING) != 0)
    {
        printf("ERROR: not backup file\n");
        fclose(fp);
        return FAILURE;
    }

    //  read the file line by line
    while(fgets(buffer,sizeof(buffer),fp))
    {
        //  remove starting '#'
        char *line = buffer + 1;

        //  remove ending '#'
        int len = strlen(line);
        if(len > 0 && line[len - 1] == '\n')
            line[len - 1] = '\0';

        //  token creation
        char *token = strtok(line,";");
        if(token == NULL) continue;

        //  read index
        int index = atoi(token);
        if(index < 0 || index >= size) continue;
        while(1)
        {
            //  read word
            char *word_token = strtok(NULL, ";");
            if(word_token == NULL) break;
            char word[50];
            strcpy(word,word_token);

            //  read file_count
            char *fcount_token = strtok(NULL,";");
            if(fcount_token == NULL) break;
            int f_count = atoi(fcount_token);

            // loop files
            for(int i = 0; i < f_count; i++)
            {
                char *f_name = strtok(NULL,";");
                char *w_cnt  = strtok(NULL,";");

                if(f_name == NULL || w_cnt == NULL)
                    break;

                int count = atoi(w_cnt);

                // insert count times
                for(int j = 0; j < count; j++)
                {
                    insert_word(arr, word, f_name);
                }
            }
        }
    }
    fclose(fp);
    return SUCCESS;
}