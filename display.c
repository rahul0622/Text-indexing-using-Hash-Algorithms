#include "invert.h"

void display_HT(hash_t *arr, int size)
{
    printf("\n---------------------- DATABASE --------------------------\n");
    printf("INDEX | WORD       | FILE COUNT | FILE NAME     | WORD COUNT\n");
    printf("------------------------------------------------------------\n");
    for(int i = 0; i < size; i++)
    {
        main_node *mtemp = arr[i].link;

        if(mtemp != NULL)  // check if index contains any words
        {
            printf("[%d]\n", i);  // print index
            while(mtemp)
            {
                sub_node *stemp = mtemp->sub_link;
                int first = 1;
                while(stemp)
                {
                    if(first)
                    {
                        printf("      | %-10s | %-10d | %-13s | %-10d\n",mtemp->word,mtemp->f_count,stemp->f_name,stemp->w_count);
                        first = 0;
                    }
                    else
                    {
                        printf("      | %-10s | %-10s | %-13s | %-10d\n","","",stemp->f_name,stemp->w_count);
                    }
                    stemp = stemp->link;
                }
                mtemp = mtemp->link;
            }
            printf("\n");
        }
    }
    printf("------------------------------------------------------------\n");
}