#include "invert.h"

int cla_validation(int argc, char *argv[], f_name **file_head)
{
    if(argc < 2)
    {
        return FAILURE;
    }

    for(int i = 1 ; i < argc ; i++)
    {
        // check extension
        char *ext = strrchr(argv[i], '.');
        if(ext == NULL || strcmp(ext,".txt") != 0)
        {
            printf("ERROR : [%s] filetype invalid\n",argv[i]);
            continue;
        }

        // check if file found in present directory
        FILE *fp = fopen(argv[i], "r");
        if(fp == NULL)
        {
            printf("ERROR : [%s] is not found\n",argv[i]);
            continue;
        }

        //  check empty file
        fseek(fp,0,SEEK_END);
        if(ftell(fp) == 0)
        {
            printf("ERROR : [%s] is empty\n",argv[i]);
            fclose(fp);
            continue;
        }
        fclose(fp);

        //  check duplicate files
        if(duplicate(*file_head, argv[i]))
        {
            printf("ERROR : [%s] skipped\n",argv[i]);
            continue;
        }

        // storing file name in link list
        if(insert_first(file_head, argv[i]) == FAILURE)
        {
            printf("ERROR : file link list creation failed\n");
            return FAILURE;
        }
    }
    return SUCCESS;
}

int insert_word(hash_t *arr, char *word, char *file_name)
{
    int index = hash_function(word);
    main_node *mtemp = arr[index].link;
    main_node *prev = NULL;

    //  traversing to search word
    while(mtemp)
    {
        if(strcmp(mtemp->word, word) == 0)
        {
            sub_node *stemp = mtemp->sub_link;
            sub_node *prev_s = NULL;

            //  traversing to searcg word filenname
            while(stemp)
            {
                if(strcmp(stemp->f_name, file_name) == 0)
                {
                    stemp->w_count++;
                    return SUCCESS;
                }
                prev_s = stemp;
                stemp = stemp->link;
            }
            //  if not found create new subnode
            sub_node *new_s = malloc(sizeof(sub_node));
            if(!new_s) return FAILURE;

            strcpy(new_s->f_name, file_name);
            new_s->w_count = 1;
            new_s->link = NULL;

            if(prev_s == NULL)
                mtemp->sub_link = new_s;
            else
                prev_s->link = new_s;

            mtemp->f_count++;
            return SUCCESS;
        }
        prev = mtemp;
        mtemp = mtemp->link;
    }

    //  creating new main_node and sub_node
    main_node *new_m = malloc(sizeof(main_node));
    sub_node *new_s = malloc(sizeof(sub_node));

    if(!new_m || !new_s) return FAILURE;

    strcpy(new_m->word, word);
    new_m->f_count = 1;
    new_m->link = NULL;
    new_m->sub_link = new_s;

    strcpy(new_s->f_name, file_name);
    new_s->w_count = 1;
    new_s->link = NULL;

    if(arr[index].link == NULL)
        arr[index].link = new_m;
    else
        prev->link = new_m;

    return SUCCESS;
}

int duplicate(f_name *head, char *file)
{
    while(head)
    {
        if(strcasecmp(file, head->f_name) == 0)
        {
            return 1;
        }
        head = head->link;
    }
    return 0;
}

void initialize_HT(hash_t *arr, int size)
{
    for(int i = 0;i < size; i++)
    {
        arr[i].index = i;
        arr[i].link = NULL;
    }
}

int hash_function(char *word)
{
    char ch = word[0];

    if(ch >= 'a' && ch <= 'z')
        return ch - 'a';
    else if(ch >= 'A' && ch <= 'Z')
        return ch - 'A';
    else if(isdigit(ch))
        return 26;
    else
        return 27;
}

int empty_HT(hash_t *arr, int size)
{
    for(int i = 0; i < size; i++)
    {
        if(arr[i].link != NULL)
            return 0;
    }
    return 1;
}

void destroy_HT(hash_t *arr, int size)
{
    for(int i = 0; i < size; i++)
    {
        main_node *mtemp = arr[i].link;
        while(mtemp)
        {
            sub_node *stemp = mtemp->sub_link;
            while(stemp)
            {
                sub_node *s_del = stemp;
                stemp = stemp->link;
                free(s_del);
            }
            main_node *m_del = mtemp;
            mtemp = mtemp->link;
            free(m_del);
        }
        arr[i].link = NULL;
    }
}

int insert_first(f_name **file_head, char *file)
{
    f_name *new = malloc(sizeof(f_name));
    if(!new)
        return FAILURE;

    strcpy(new->f_name,file);

    new->link = *file_head;
    *file_head = new;
    return SUCCESS;
}

void print_list(f_name *file_head)
{
    if (file_head == NULL)
	{
		printf("INFO : List is empty\n");
	}
    else
    {
	    while (file_head)		
	    {
		    printf(" %s ", file_head -> f_name);
		    file_head = file_head -> link;
	    }
    }
    printf("\n");
}