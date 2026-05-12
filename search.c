#include "invert.h"

void search_HT(hash_t *arr)
{
    char word[20];

    printf("Enter the word: ");
    scanf(" %s",word);
    //  normalize the word
    for(int i = 0; word[i]; i++)
        word[i] = tolower(word[i]);

    //  finding index
    int index = hash_function(word);
    main_node *mtemp = arr[index].link;

    //  traverse through main_node
    while(mtemp)
    {
        if(strcmp(mtemp->word, word) == 0)
        {
            printf("[%d]\n", index);
            printf("   └── %s (%d files)\n",mtemp->word, mtemp->f_count);
            sub_node *stemp = mtemp->sub_link;
            //  traverse through sub_node
            while(stemp)
            {
                printf("        └── %s (%d)\n",stemp->f_name, stemp->w_count);
                stemp = stemp->link;
            }
            printf("\n");
            return;
        }
        mtemp = mtemp->link;
    }
    //  if word not found
    if(mtemp == NULL)
    {
        printf("[%s] word not found\n",word);
        return;
    }
}