#include<stdio.h>
#include<string.h>
typedef struct member{
    int member_id;
    char member_name[40];
    char member_email[40];
    char join_date[15];
} member;

typedef struct book{
    int book_id;
    char book_title[40];
    char book_author[40];
    char published_date[15];
    char isbn[20];
    int pages;
    int is_available;
} book;

//MEMBER FUNCTIONS:
void add_member(){
    member a;
    printf("Enter Member Details:\n");
    printf("Member ID: ");
    scanf("%d",&a.member_id);

    char str [40];
    printf("Member Name: ");
    scanf(" %[^\n]",str);
    strcpy(a.member_name,str);

    printf("Member Email: ");
    scanf(" %[^\n]",str);
    strcpy(a.member_email,str);

    printf("Join Date (DD/MM/YYYY): ");
    scanf(" %[^\n]",str);
    strcpy(a.join_date,str);

    FILE*fp=fopen("members.txt","a");
    if(fp==NULL){
        printf("Error: Could not open members.txt!\n");
        return;
    }
    fprintf(fp,"%d|%s|%s|%s\n",a.member_id,a.member_name,a.member_email,a.join_date);
    fclose(fp);
    printf("Member Registered Successfully!\n");
}

void remove_member(){
    member a;
    int search_id;
    printf("Member ID: ");
    scanf("%d",&search_id);

    FILE*fp=fopen("members.txt","r");
    FILE*temp=fopen("temp.txt","w");
    if(fp==NULL || temp==NULL){
        printf("Error: Could not open members.txt!\n");
        return;
    }
    int found=0;
    while(fscanf(fp,"%d|%[^|]|%[^|]|%[^\n]",&a.member_id,a.member_name,a.member_email,a.join_date)==4){
        if(search_id==a.member_id){
            found=1;
            printf("%d|%s|%s|%s\n",a.member_id,a.member_name,a.member_email,a.join_date);
            continue;
        }
        fprintf(temp,"%d|%s|%s|%s\n",a.member_id,a.member_name,a.member_email,a.join_date);
    }
    if(!found){
        printf("Member not found!\n");
        fclose(temp);
        remove("temp.txt");
        fclose(fp);
        return;
    }
    else{
        fclose(fp);
        remove("members.txt");
        fclose(temp);
        rename("temp.txt","members.txt");
        printf("Member Removed Successfully!\n");
    }
}

void search_member(){
    member a;
    int search_id;
    printf("Member ID: ");
    scanf("%d",&search_id);

    FILE*fp=fopen("members.txt","r");
    if(fp==NULL){
        printf("Error: Could not open members.txt!\n");
        return;
    }
    int found=0;
    while(fscanf(fp,"%d|%[^|]|%[^|]|%[^\n]",&a.member_id,a.member_name,a.member_email,a.join_date)==4){
        if(search_id==a.member_id){
            found=1;
            printf("Member ID: %d\nMember Name: %s\nMember Email: %s\nJoin Date: %s\n",a.member_id,a.member_name,a.member_email,a.join_date);
            break;
        }
    }
    if(!found)
        printf("Member not found!\n");
    fclose(fp);
}

void view_members(){
    member a;
    FILE*fp=fopen("members.txt","r");
    if(fp==NULL){
        printf("Error: Could not open members.txt!\n");
        return;
    }
    int count=0;
    while(fscanf(fp,"%d|%[^|]|%[^|]|%[^\n]",&a.member_id,a.member_name,a.member_email,a.join_date)==4){
        printf("Member ID: %d\nMember Name: %s\nMember Email: %s\nJoin Date: %s\n\n",a.member_id,a.member_name,a.member_email,a.join_date);
        count++;
    }
    printf("Total Member Count:%d\n",count);
    fclose(fp);
}
//BOOK FUNCTIONS:
void add_book(){
    book b;
    printf("Enter Book Details:\n");
    printf("Book ID: ");
    scanf("%d",&b.book_id);

    char str[40];
    printf("Book Title: ");
    scanf(" %[^\n]",str);
    strcpy(b.book_title,str);

    printf("Book Author: ");
    scanf(" %[^\n]",str);
    strcpy(b.book_author,str);

    printf("Published Date: ");
    scanf(" %[^\n]",str);
    strcpy(b.published_date,str);

    printf("ISBN: ");
    scanf(" %[^\n]",str);
    strcpy(b.isbn,str);

    printf("No. of Pages: ");
    scanf("%d",&b.pages);

    b.is_available=1;

    FILE*fp=fopen("books.txt","a");
    if(fp==NULL){
        printf("Error: Could not open books.txt!\n");
        return;
    }
    fprintf(fp,"%d|%s|%s|%s|%s|%d|%d\n",b.book_id,b.book_title,b.book_author,b.published_date,b.isbn,b.pages,b.is_available);
    fclose(fp);
    printf("Book Added Successfully!\n");
}

void view_books(){
    book b;
    FILE*fp=fopen("books.txt","r");
    if(fp==NULL){
        printf("Error: Could not open books.txt!\n");
        return;
    }
    int count=0;
    while(fscanf(fp,"%d|%[^|]|%[^|]|%[^|]|%[^|]|%d|%d",&b.book_id,b.book_title,b.book_author,b.published_date,b.isbn,&b.pages,&b.is_available)==7){
        printf("Book ID: %d\nBook Title: %s\nBook Author: %s\nPublished Date: %s\nISBN: %s\nNo. of Pages: %d\n",b.book_id,b.book_title,b.book_author,b.published_date,b.isbn,b.pages);
        printf("Status: %s\n\n", b.is_available ? "Available" : "Borrowed");
        count++;
    }
    printf("Total Book Count:%d\n",count);
    fclose(fp);
}

void view_books(){
    book b;
    int search_id;
    printf("Book ID: ");
    scanf("%d",&search_id);

    FILE*fp=fopen("books.txt","r");
    if(fp==NULL){
        printf("Error: Could not open books.txt!\n");
        return;
    }
    int found=0;
    while(fscanf(fp,"%d|%[^|]|%[^|]|%[^|]|%[^|]|%d|%d",&b.book_id,b.book_title,b.book_author,b.published_date,b.isbn,&b.pages,&b.is_available)==7){
        if(search_id==b.book_id){
            found=1;
            printf("Book ID: %d\nBook Title: %s\nBook Author: %s\nPublished Date: %s\nISBN: %s\nNo. of Pages: %d\n",b.book_id,b.book_title,b.book_author,b.published_date,b.isbn,b.pages);
            printf("Status: %s\n", b.is_available ? "Available" : "Borrowed");
        }
    }
    if(!found)
        printf("Book not found!\n");
    fclose(fp);
}

//MAIN PROGRAM:
int main(){
    //OUTPUT FORMAT & INPUT INTERFACE
    int n;
    printf("************LIBRARY MANAGEMENT SYSTEM************\n");
    printf("Choices:\n");
    printf("BOOK MANAGEMENT:\n");
    printf("1. Add Book\n2. Search Book\n3. View Books\n");
    printf("BOOK LOG MANAGEMENT:\n");
    printf("4. Borrow Book\n5. Return Book\n");
    printf("MEMBER MANAGEMENT:\n");
    printf("6. Add Member\n7. Remove Member\n8. Search Member\n9. View Members\n");
    printf("\n10. Exit\n");
    printf("\nEnter Choice Number: ");
    scanf("%d",&n);
    
return 0;
}