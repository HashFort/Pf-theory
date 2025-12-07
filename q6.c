#include <stdio.h>
#include <stdlib.h>
#include <string.h>
struct record {
    char name[100];
    char ID[100];
    char batch[100];
    char Membership_Type[100];
    char Interest[100];
    char date_of_birth[100];
    char registration_date[100];
};

int loadDatabase(const char *filename, struct record **ptr) {
    FILE *fp = fopen(filename, "rb");
    if (!fp) return 0; 

    fseek(fp, 0, SEEK_END);
    long size = ftell(fp);
    rewind(fp);
    int count = size / sizeof(struct record);

    *ptr = malloc(count * sizeof(struct record));
    if (!*ptr) {
        printf("Memory allocation failed!\n");
        fclose(fp);
        return -1;
    }

    if (fread(*ptr, sizeof(struct record), count, fp) != count) {
        printf("Error reading file!\n");
        fclose(fp);
        free(*ptr);
        return -1;
    }
    fclose(fp);
    return count;
}

void saveDatabase(const char *filename, struct record *ptr, int count) {
    FILE *fp = fopen(filename, "wb");
    if (!fp) {
        printf("Error opening file for writing!\n");
        return;
    }
    if (fwrite(ptr, sizeof(struct record), count, fp) != count) {
        printf("Error writing to file!\n");
    }
    fclose(fp);
}

void register1(struct record **pt, int *count) {
    (*count)++;
    struct record *q = realloc(*pt, *count * sizeof(struct record));
    if (!q) {
        printf("Memory low, cannot resize.\n");
        (*count)--;
        return;
    }
    *pt = q;

    int ch; while ((ch = getchar()) != '\n' && ch != EOF);

    printf("\nEnter the name of Student: ");
    fgets((*pt)[*count - 1].name, sizeof((*pt)[*count - 1].name), stdin);
    (*pt)[*count - 1].name[strcspn((*pt)[*count - 1].name, "\n")] = '\0';

    printf("Enter Date of Birth (YYYY-MM-DD): ");
    fgets((*pt)[*count - 1].date_of_birth, sizeof((*pt)[*count - 1].date_of_birth), stdin);
    (*pt)[*count - 1].date_of_birth[strcspn((*pt)[*count - 1].date_of_birth, "\n")] = '\0';

    printf("Enter the ID of student: ");
    fgets((*pt)[*count - 1].ID, sizeof((*pt)[*count - 1].ID), stdin);
    (*pt)[*count - 1].ID[strcspn((*pt)[*count - 1].ID, "\n")] = '\0';

    for (int i = 0; i < (*count) - 1; i++) {
        if (strcmp((*pt)[i].ID, (*pt)[*count - 1].ID) == 0) {
            printf("Duplicate ID found! Enter new ID: ");
            fgets((*pt)[*count - 1].ID, sizeof((*pt)[*count - 1].ID), stdin);
            (*pt)[*count - 1].ID[strcspn((*pt)[*count - 1].ID, "\n")] = '\0';
            i = -1;
        }
    }

    printf("Enter the batch (CY, CS, SE, AI): ");
    fgets((*pt)[*count - 1].batch, sizeof((*pt)[*count - 1].batch), stdin);
    (*pt)[*count - 1].batch[strcspn((*pt)[*count - 1].batch, "\n")] = '\0';

    printf("Enter Membership Type (IEEE / ACM): ");
    fgets((*pt)[*count - 1].Membership_Type, sizeof((*pt)[*count - 1].Membership_Type), stdin);
    (*pt)[*count - 1].Membership_Type[strcspn((*pt)[*count - 1].Membership_Type, "\n")] = '\0';

    printf("Enter Interest (IEEE / ACM / Both): ");
    fgets((*pt)[*count - 1].Interest, sizeof((*pt)[*count - 1].Interest), stdin);
    (*pt)[*count - 1].Interest[strcspn((*pt)[*count - 1].Interest, "\n")] = '\0';

    printf("Enter Registration Date (YYYY-MM-DD): ");
    fgets((*pt)[*count - 1].registration_date, sizeof((*pt)[*count - 1].registration_date), stdin);
    (*pt)[*count - 1].registration_date[strcspn((*pt)[*count - 1].registration_date, "\n")] = '\0';
}

void update(struct record **pt,int *count) {
    int c;
    char name1[100];
    printf("Update membership type (1) or batch (2): ");
    scanf("%d",&c);
    while(getchar()!='\n');
    printf("Enter the name of student: ");
    fgets(name1,100,stdin);
    name1[strcspn(name1, "\n")] = '\0';

    for(int i=0;i<*count;i++) {
        if(strcmp(name1,(*pt)[i].name)==0) {
            if(c==1) {
                printf("Enter new membership type: ");
                fgets(((*pt)+i)->Membership_Type,100,stdin);
                ((*pt)+i)->Membership_Type[strcspn(((*pt)+i)->Membership_Type, "\n")] = '\0';
            } else if(c==2) {
                printf("Enter new batch: ");
                fgets(((*pt)+i)->batch,100,stdin);
                ((*pt)+i)->batch[strcspn(((*pt)+i)->batch, "\n")] = '\0';
            } else printf("Invalid choice!\n");
            printf("Student updated successfully!\n");
            break;
        }
    }
}

void deleteStudent(struct record **ptr,int *count) {
    char name1[100];
    printf("Enter name of student to delete: ");
    fgets(name1,100,stdin);
    name1[strcspn(name1, "\n")] = '\0';

    for (int i = 0; i < *count; i++) {
        if (strcmp(name1, (*ptr)[i].name) == 0) {
            for (int j = i; j < *count - 1; j++) {
                (*ptr)[j] = (*ptr)[j + 1];
            }
            (*count)--;
            i--;
        }
    }
}

void view(struct record **ptr,int count) {
    for (int i = 0; i < count; i++) {
        printf("\n--- Student %d ---\n", i + 1);
        printf("Name: %s\nID: %s\nBatch: %s\nMembership: %s\nInterest: %s\nDOB: %s\nRegistration: %s\n",
               (*ptr)[i].name, (*ptr)[i].ID, (*ptr)[i].batch,
               (*ptr)[i].Membership_Type, (*ptr)[i].Interest,
               (*ptr)[i].date_of_birth, (*ptr)[i].registration_date);
    }
}

void batch( struct record **ptr, int count)
{
    int j=0,k=0,l=0;
    printf("\n \tCYBER STUDENTS");
 for(int i=0;i<count;i++)
    {
        if(strcmp((*ptr)[i].batch,"CY")==0||strcmp((*ptr)[i].batch,"cy")==0)
        {
            if(strcmp((*ptr)[i].Interest,"IEEE")==0||strcmp((*ptr)[i].Interest,"ieee")==0) k=k+1;
            else if(strcmp((*ptr)[i].Interest,"ACM")==0||strcmp((*ptr)[i].Interest,"acm")==0) j=j+1;
            else if(strcmp((*ptr)[i].Interest,"BOTH")==0||strcmp((*ptr)[i].Interest,"both")==0) l=l+1;
        }
     }
     printf("\n Total number of  Cyber students interested in ACM are: %d",j);
     printf("\n Total number of  Cyber students interested in IEEE are: %d",k);
     printf("\n Total number of  Cyber students interested in both are: %d",l);

      printf("\n \tAI STUDENTS");
      j=0,k=0,l=0;

for(int i=0;i<count;i++)
    { 
        if(strcmp((*ptr)[i].batch,"AI")==0||strcmp((*ptr)[i].batch,"ai")==0)
        {
            if(strcmp((*ptr)[i].Interest,"IEEE")==0||strcmp((*ptr)[i].Interest,"ieee")==0) k=k+1;
            else if(strcmp((*ptr)[i].Interest,"ACM")==0||strcmp((*ptr)[i].Interest,"acm")==0) j=j+1;
            else if(strcmp((*ptr)[i].Interest,"BOTH")==0||strcmp((*ptr)[i].Interest,"both")==0) l=l+1;
        }
     }
    printf("\n Total number of  AI students interested in ACM are: %d",j);
     printf("\n Total number of AI students interested in IEEE are: %d",k);
     printf("\n Total number of  AI students interested in both are: %d",l);

      printf("\n \tSE STUDENTS");
      j=0,k=0,l=0;
      for(int i=0;i<count;i++)
    { 
        if(strcmp((*ptr)[i].batch,"SE")==0||strcmp((*ptr)[i].batch,"se")==0)
        {
            if(strcmp((*ptr)[i].Interest,"IEEE")==0||strcmp((*ptr)[i].Interest,"ieee")==0) k=k+1;
            else if(strcmp((*ptr)[i].Interest,"ACM")==0||strcmp((*ptr)[i].Interest,"acm")==0) j=j+1;
            else if(strcmp((*ptr)[i].Interest,"BOTH")==0||strcmp((*ptr)[i].Interest,"both")==0) l=l+1;
        }
     }
      printf("\n Total number of  SE students interested in ACM are: %d",j);
     printf("\n Total number of SE students interested in IEEE are: %d",k);
     printf("\n Total number of  SE students interested in both are: %d",l);
      j=0,k=0,l=0;

       printf("\n \tCS STUDENTS");
 for(int i=0;i<count;i++)
    { 
        if(strcmp((*ptr)[i].batch,"CS")==0||strcmp((*ptr)[i].batch,"cs")==0)
        {
            if(strcmp((*ptr)[i].Interest,"IEEE")==0||strcmp((*ptr)[i].Interest,"ieee")==0) k=k+1;
            else if(strcmp((*ptr)[i].Interest,"ACM")==0||strcmp((*ptr)[i].Interest,"acm")==0) j=j+1;
            else if(strcmp((*ptr)[i].Interest,"BOTH")==0||strcmp((*ptr)[i].Interest,"both")==0) l=l+1;
        }
     }

     printf("\n Total number of  CS students interested in ACM are: %d",j);
     printf("\n Total number of CS students interested in IEEE are: %d",k);
     printf("\n Total number of  CS students interested in both are: %d",l);
 }
int main() {
    struct record *p = NULL;
    int ca = loadDatabase("members.dat", &p);
    if(ca < 0) return -1;

    int c, chose;
    do {
        printf("\n1. Register new student\n2. Update membership/batch\n3. Delete student\n4. View all\n5. Batch-wise report\n6. Exit\n");
        scanf("%d",&c);
        while(getchar()!='\n');

        switch(c) {
            case 1: register1(&p,&ca); saveDatabase("members.dat", p, ca); break;
            case 2: update(&p,&ca); saveDatabase("members.dat", p, ca); break;
            case 3: deleteStudent(&p,&ca); saveDatabase("members.dat", p, ca); break;
            case 4: view(&p,ca); break;
            case 5: batch(&p,ca); break;
            case 6: free(p); return 0;
            default: printf("Invalid choice\n");
        }

        printf("Do you want to continue? (1=yes, 0=no): ");
        scanf("%d",&chose);
        while(getchar()!='\n');
    } while(chose!=0);

    free(p);
    return 0;
}
