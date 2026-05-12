#include "invert.h"

int save_HT(hash_t *arr, int size)
{
    char file_name[20];
    printf("Enter the filename:");
    scanf(" %s",file_name);

    //  validate the backup-file
    char *ext = strrchr(file_name,'.');
    if(ext == NULL || strcmp(ext,".txt") != 0)
    {
        printf("ERROR: file type invalid\n");
        return FAILURE;
    }
    // open the file
    FILE *fp = fopen(file_name,"w");
    if(fp == NULL)
    {
        printf("ERROR: file access interuppted\n");
        return FAILURE;
    }
    //  write magic_string at beginning
    fprintf(fp,"%s\n",MAGIC_STRING);

    for(int i = 0; i < size; i++)
    {
        if(arr[i].link != NULL)
        {
            main_node *mtemp = arr[i].link;
            fprintf(fp,"#%d",i);
            while(mtemp)
            {
                fprintf(fp,";%s;%d",mtemp->word,mtemp->f_count);
                sub_node *stemp = mtemp->sub_link;
                while(stemp)
                {
                    fprintf(fp,";%s;%d",stemp->f_name,stemp->w_count);
                    stemp = stemp->link;
                }
                mtemp = mtemp->link;
            }
            fprintf(fp,"#\n");
        }
    }
    fclose(fp);
    return SUCCESS;
}