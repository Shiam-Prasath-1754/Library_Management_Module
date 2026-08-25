#include <stdio.h>
#include <string.h>

struct Book{
    int id;
    char title[50];
    char author[50];
    int year;
    float price;
    int status; 
};

struct Book books[1000];
int count=0;

int addBook();
int issueBook();
int saveReport();
int viewBooks();
int searchBook();
int lendBook();
int returnBook();

int addBook(){
    int n,i;

    printf("\nHow many books do you want to add: ");
    scanf("%d",&n);

    for(i=0;i<n;i++){
        printf("\n========== BOOK %d ==========\n",i+1);

        printf("Enter Book ID: ");
        scanf("%d",&books[count].id);

        printf("Enter Book Title: ");
        scanf(" %[^\n]",books[count].title);

        printf("Enter Author Name: ");
        scanf(" %[^\n]",books[count].author);

        printf("Enter Published Year: ");
        scanf("%d",&books[count].year);

        printf("Enter Book Price: ");
        scanf("%f",&books[count].price);

        books[count].status=1;

        count++;
    }

    printf("\n%d Book(s) Added Successfully!\n", n);
    return 0;
}

int issueBook()
{
    int id,i;

    printf("\nEnter Book ID to Issue: ");
    scanf("%d",&id);

    for(i=0;i<count;i++){
        if(books[i].id=id){
            if(books[i].status==1){
                books[i].status=0;
                printf("Book Issued Successfully!\n");
            }
            else{
                printf("Book Already Issued!\n");
            }
            return 0;
        }
    }
    printf("Book Not Found!\n");
    return 0;
}

int saveReport(){
    FILE *fp;
    int i;

    fp=fopen("LibraryReport.txt","w");
    if(fp==NULL){
        printf("Error Opening File!\n");
        return 0;
    }

    fprintf(fp,"========================================================================================================\n");
    fprintf(fp,"                                   LIBRARY MANAGEMENT REPORT\n");
    fprintf(fp,"========================================================================================================\n\n");

    fprintf(fp,"+--------+---------------------------+----------------------+----------+------------+--------------+\n");
    fprintf(fp,"| ID     | TITLE                     | AUTHOR               | YEAR     | PRICE      | STATUS       |\n");
    fprintf(fp,"+--------+---------------------------+----------------------+----------+------------+--------------+\n");

    for (i=0;i<count;i++)
    {
    fprintf(fp,"| %-6d | %-25s | %-20s | %-8d | %-10.2f | %-12s |\n",
                books[i].id,
                books[i].title,
                books[i].author,
                books[i].year,
                books[i].price,
                books[i].status?"Available":"Issued");
    }
    fprintf(fp,"+--------+---------------------------+----------------------+----------+------------+--------------+\n");
    fprintf(fp,"\nTotal Books : %d\n",count);

    fclose(fp);

    printf("\nReport Saved Successfully in LibraryReport.txt\n");

    return 0;
}

int viewBooks(){
    int i;
    if(count==0){
        printf("\nNo Books Available!\n");
        return 0;
    }

    printf("\n+--------+---------------------------+----------------------+----------+------------+--------------+\n");
    printf("| ID     | TITLE                     | AUTHOR               | YEAR     | PRICE      | STATUS       |\n");
    printf("+--------+---------------------------+----------------------+----------+------------+--------------+\n");

    for(i=0;i<count;i++){
        printf("| %-6d | %-25s | %-20s | %-8d | %-10.2f | %-12s |\n",
               books[i].id,
               books[i].title,
               books[i].author,
               books[i].year,
               books[i].price,
               books[i].status?"Available":"Issued");
    }

    printf("+--------+---------------------------+----------------------+----------+------------+--------------+\n");

    return 0;
}

int searchBook(){   
    char title[50];
    int i,found=0;

    printf("\nEnter Book Title to Search: ");
    scanf(" %[^\n]",title);

    for(i=0;i<count;i++){
        if (strcmp(books[i].title, title)==0){
            printf("\n========== BOOK FOUND ==========\n");
            printf("Book ID        : %d\n",books[i].id);
            printf("Title          : %s\n",books[i].title);
            printf("Author         : %s\n",books[i].author);
            printf("Published Year : %d\n",books[i].year);
            printf("Price          : %.2f\n",books[i].price);
            printf("Status         : %s\n",books[i].status ? "Available" : "Issued");
            found=1;
            break;
        }
    }

    if(found==0){
        printf("Book Not Found!\n");
    }
    return 0;
}

int lendBook(){
    int id,i;
    printf("\nEnter Book ID to Lend: ");
    scanf("%d", &id);
    for(i=0;i<count;i++){
        if(books[i].id==id){
            if(books[i].status==1){
                books[i].status=0;
                printf("Book Lent Successfully!\n");
            }
            else{
                printf("Book Not Available!\n");
            }
            return 0;
        }
    }

    printf("Book Not Found!\n");
    return 0;
}

int returnBook(){
    int id,i;
    printf("\nEnter Book ID to Return: ");
    scanf("%d",&id);

    for(i=0;i<count;i++){
        if(books[i].id==id){
            if (books[i].status==0){
                books[i].status=1;
                printf("Book Returned Successfully!\n");
            }
            else{
                printf("Book Already Available in Library!\n");
            }
            return 0;
        }
    }

    printf("Book Not Found!\n");
    return 0;
}

int main(){
    int role, choice;

    do
    {
        printf("========== LIBRARY MANAGEMENT SYSTEM ==========\n");
        printf("1. Admin\n");
        printf("2. Student\n");
        printf("3. Exit\n");
        printf("Enter Your Role: ");
        scanf("%d",&role);

        switch(role)
        {
        case 1:
            printf("\n========== ADMIN MENU ==========\n");
            printf("1. Add Books\n");
            printf("2. Issue Book\n");
            printf("3. Save Report To File\n");
            printf("4. Back\n");
            printf("Enter Choice: ");
            scanf("%d", &choice);

            switch(choice)
            {
            case 1:
                addBook();
                break;

            case 2:
                issueBook();
                break;

            case 3:
                saveReport();
                break;

            case 4:
                break;

            default:
                printf("Invalid Choice!\n");
            }
            break;

        case 2:
            printf("\n========== STUDENT MENU ==========\n");
            printf("1. View Books\n");
            printf("2. Search Book\n");
            printf("3. Lend Book\n");
            printf("4. Return Book\n");
            printf("5. Back\n");
            printf("Enter Choice: ");
            scanf("%d",&choice);

            switch(choice)
            {
            case 1:
                viewBooks();
                break;

            case 2:
                searchBook();
                break;

            case 3:
                lendBook();
                break;

            case 4:
                returnBook();
                break;

            case 5:
                break;

            default:
                printf("Invalid Choice!\n");
            }
            break;

        case 3:
            printf("\nExiting Program...\n");
            break;

        default:
            printf("\nInvalid Role! Please Enter 1,2 or 3\n");
        }

    } while(role!=3);

    return 0;
}