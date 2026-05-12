#include "invert.h"

int main(int argc, char *argv[])
{
    char choice;
    int size = 28, db_created_via_create = 0, db_created = 0;
    hash_t arr[size];
    f_name *file_head = NULL;

    if(cla_validation(argc, argv, &file_head) == FAILURE)
    {
        printf("Invalid Command Line Input\n");
		exit(0);
    }

    do
    {
        printf("1. Create DATABASE\n2. Display DATABASE\n3. Update DATABASE\n4. Search\n5. Save DATABASE\n6. Exit\nEnter your choice: ");
        scanf(" %c",&choice);
        switch(choice)
        {
            case '1':
            if(file_head == NULL)
            {
                printf("ERROR: NO valid files to create\n");
                break;
            }
            
            if(db_created_via_create == 1)
            {
                printf("ERROR: DATABASE already created\n");
                break;
            }

            if(db_created == 0)
                initialize_HT(arr,size);
            
            if(create_HT(arr, size, file_head) == FAILURE)
                printf("ERROR : database creation failed\n");
            else
            {
                db_created = 1;
                db_created_via_create = 1;
                printf("DATABASE created successfully\n");
            }
            break;

            case '2':
            if(db_created == 0)
                printf("ERROR: DATABASE not created\n");
            else
                display_HT(arr, size);

            break;

            case '3':
            if(db_created == 0)
            {
                initialize_HT(arr, size);
            }
            
            if(update_HT(arr, size, file_head) == FAILURE)
                printf("ERROR: Updating database failed\n");
            else
            {
                db_created = 1;
                printf("DATABASE updated successfully\n");
            }
            break;

            case '4':
            if(db_created == 0)
                printf("ERROR: DATABASE not created\n");
            else
                search_HT(arr);

            break;

            case '5':
            if(db_created == 0)
            {
                printf("ERROR: DATABASE not created\n");
                break;
            }
            if(save_HT(arr, size) == FAILURE)
                printf("ERROR: Saving DATABASE failed\n");
            else
                printf("DATABASE saved successfully\n");

            break;

            case '6':
            if(db_created)
                destroy_HT(arr, size);

            exit(0);
            break;

            default:
            printf("Invalid Option\n");
            break;
        }
        printf("\n");
    } while (choice != 6);
}