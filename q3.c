#include<stdio.h>
#include<string.h>
struct record
{
    char name[100];
    char id[100];
    char designation[100];
    float salary;
};

void displayEmployees(int n, struct record emp[n])
{
    int i;
    for(i=0;i<n;i++)
    {
        printf("\n Enter the name of the (%d) employee:",i+1);
        scanf(" %[^\n]s",emp[i].name);
        printf("\n  Enter the id of the (%d) employee:",i+1);
        scanf(" %[^\n]s",emp[i].id);
        printf("\n  Enter the designation of the (%d) employee: ",i+1);
        scanf(" %[^\n]s",emp[i].designation);
        printf("\n  Enter the salary of the (%d) employee:",i+1);
        scanf("%f",&emp[i].salary);
    } 
}

int findHighestSalary(int n,struct record emp[n])
 {
    int b=0;
    float max=emp[0].salary;
    for(int i=1;i<n;i++)
    {
        if(max<emp[i].salary)
        {
             max=emp[i].salary;
        b=i;
        }    
    }
     return b;
 }

 void searchEmployee(int n, struct record emp[n])
 {
    int c,a=0;
    printf("\n Enter 1 if you want to search employee by the name or 2 if by the id :");
    scanf("%d",&c);
    while(getchar()!='\n');
    switch(c)
    {
        case 1:
        {
        char search[100];
        printf("\nEnter the Employee's name, (case sensitive):");
        fgets(search,100,stdin);
        search[strcspn(search,"\n")]='\0';
        for(int i=0;i<n;i++)
        {
            if(strcmp(search,emp[i].name)==0)
            {
                     a=1;
                printf("\n EMPLOYEE FOUND");
              printf("\n The name of the (%d) employee is:%s",i+1,emp[i].name);
              printf("\n The id of the (%d) employee is:%s",i+1,emp[i].id);
              printf("\n The designation of the (%d) employee is:%s",i+1,emp[i].designation);
              printf("\n The salary of the (%d) employee is:%f",i+1,emp[i].salary);
            }
        }
        if(a==0)
        {
            printf("\n EMPLOYEE NOT FOUND");
        }
        }
        break;

        case 2:
        {
        char id1[100];
        printf("\n Enter the ID of the employee:");
        fgets(id1,100,stdin);
        id1[strcspn(id1,"\n")]='\0';
        for(int i=0;i<n;i++)
        { 
            if(strcmp(id1,emp[i].id)==0)
            {
                a=1;
                printf("\n EMPLOYEE FOUND");
              printf("\n The name of the (%d) employee is:%s",i+1,emp[i].name);
              printf("\n The id of the (%d) employee is:%s",i+1,emp[i].id);
              printf("\n The designation of the (%d) employee is:%s",i+1,emp[i].designation);
              printf("\n The salary of the (%d) employee is:%f",i+1,emp[i].salary);
            }
        
        }
        if(a==0)
        {
            printf("\n EMPLOYEE NOT FOUND");
        }
        }
        break;
        default:
        printf("\nINVALID CHOICE");
    

    }
 } 
void salaries(int n, struct record *ptr)
{
    int a=0;
      for(int i=0;i<n;i++)
     { 
        if((ptr+i)->salary<60000)
        {
            a=1;
            (ptr+i)->salary+=((ptr+i)->salary*0.1);
        }
     }
     for(int i=0;i<n;i++)
     {
        if((ptr+i)->salary<60000)
        {
            printf("\n The updated salary of %d employee is now: %f",i+1,(ptr+i)->salary);
        }
     }
     if(a==0) printf("\n NO EMPLOYEES WITH LOW SALARY!");
}
int main()
{
    int n;
    printf("\n\t-----------------------------------Enter the number of employees you want to enter the data of  -----------------------------------\n");
    scanf("%d",&n);
    struct record emp[n];
    displayEmployees(n,emp);
    float max;
    int b;
    printf("\n\t -------------------------The employee with the highest salary------------------------------------\n");
   b=findHighestSalary(n,emp);
    printf("\n The name of the (%d) employee is:%s",b,emp[b].name);
    printf("\n The id of the (%d) employee is:%s",b,emp[b].id);
    printf("\n The designation of the (%d) employee is:%s",b,emp[b].designation);
    printf("\n The salary of the (%d) employee is:%.1f",b,emp[b].salary);
    printf("\n\t-----------------------------------Searching of Employees-----------------------------------");
    searchEmployee(n,emp);
    printf("\n\t-----------------------------------Bonus to employees whose salaries are less than 60000-----------------------------------");
    salaries(n,emp);
    return 0;       

}
/*You can create a function that takes the array of employee structures and its size as parameters.
 Inside the function, iterate through the array, check each employee’s salary against the threshold, 
 and directly update the salary in the structure if it’s below the threshold.
 Passing the array by reference ensures the changes are reflected in the original data.*/
