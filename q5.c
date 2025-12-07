#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#define max 500
void  insertLine(char ***at,int *org)
{
    char **p;
    char str[max];
    int y;
     (*org)+=1;
    p=realloc(*at,*org*sizeof(char*));
    if(p==NULL)
    {
         printf("Memory low, cannot resize. Freeing original block.\n");
         free(*at);
         exit(EXIT_FAILURE);
    }
    else *at=p;
    while(getchar()!='\n');
    printf("\n Enter line:");
    fgets(str,max,stdin);
    y=strlen(str)+1;
     (*at)[*org-1]=malloc(y*sizeof(char)); 
     if ((*at)[*org - 1] == NULL)
     {
    printf("\nError: No memory for the individual string data.\n");
    exit(EXIT_FAILURE);
     }
   strcpy((*at)[*org-1],str);
}
void deleteLine(char ***at,int *org)
{
    int y;
    printf("\n Enter the index you want to delete:");
    scanf("%d",&y);
    free((*at)[y]);
    (*at)[y] = NULL;
    for(int i=y;i<*org-1;i++)
    {
        (*at)[i]=(*at)[i+1];
    }
    (*org)-=1; 
}
void  printAllLines(char ***a,int *org)
{
    for(int i=0;i<*org;i++)
    {
        printf("\n (%d): %s",i+1,(*a)[i]);
    }
}
void freeAll(char ***a,int *org)
{
     for(int i=0;i<*org;i++) {
        
        free((*a)[i]); 
    }
    free(*a); 
    *a = NULL; 
    *org = 0;
}
int main()
{
    FILE *file=fopen("line.txt","a+");
    if(file==NULL)
    {
        printf("Error: File pointer is NULL.\n");
        return 0;
    }
    char **a;
    int cap=1,c,t;
    a=malloc(cap*sizeof(char*));
    if(a[0]==NULL)
    {
         printf("\nError: No memory for the individual string data.\n");
         exit(EXIT_FAILURE);
    }
    char str[max];
    printf("\n Enter the 1st line:");
    fgets(str,max,stdin);
    int y=strlen(str)+1;
    a[0]=malloc(y*sizeof(char));
    strcpy(a[0],str);
    do
    {
        printf("\n Enter 1 to add new line \n2 for viewing \n3 for deleting a line \n4 for freeing all lines: ");
        scanf("%d",&c);
        switch (c)
        {
         case 1:
         insertLine(&a,&cap);
         break;
         case 2:
         printAllLines(&a,&cap);
         break;
         case 3:
         deleteLine(&a,&cap);
         break;
         case 4:
         freeAll(&a,&cap);
         break;
         default:
         printf("\nINVALID");
            break;
        }
        printf("\n Press 1 if want to continue or 0:");
        scanf("%d",&t);
    } while (t!=0);

    for(int i=0;i<cap;i++)
    {
        fprintf(file,"%s\n",a[i]);
    }
    fclose(file);
    free(a);
}
/*A Dynamic allocated array is very useful is when you dont know
 how many inputs you are going to perform. The problem with char*a[10] 
is that it's size cannot be changed;therefore,it is viable to use DMA when the size is unknown*/