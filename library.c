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

typedef struct booklogs{
    int book_id;
    int member_id;
    char borrow_date[15];
    char return_date[15];
} booklogs;

//MEMBER FUNCTIONS:
void add_member(){
    printf("\n--- REGISTER MEMBER ---\n");
    member a;
    member a2;
    FILE*fp=fopen("members.txt","a+");
    if(fp==NULL){
        printf("Error: Could not open members.txt!\n");
        return;
    }
    printf("Enter Member Details:\n");
    printf("Member ID: ");
    scanf("%d",&a.member_id);

    rewind(fp);
    while(fscanf(fp,"%d|%[^|]|%[^|]|%[^\n]",&a2.member_id,a2.member_name,a2.member_email,a2.join_date)==4){
        if(a.member_id==a2.member_id){
            printf("Duplicate Member ID detected!\n");
            printf("Please re-enter a new Member ID.\n");
            printf("Member ID: ");
            scanf("%d",&a.member_id);
            rewind(fp);
        }

    }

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

    fseek(fp, 0, SEEK_END);
    fprintf(fp,"%d|%s|%s|%s\n",a.member_id,a.member_name,a.member_email,a.join_date);
    fclose(fp);
    printf("Member Registered Successfully!\n");
}

void remove_member(){
    printf("\n--- REMOVE MEMBER ---\n");
    member a;
    int search_id;
    printf("Enter Member ID: ");
    scanf("%d",&search_id);

    FILE*fp=fopen("members.txt","r");
    FILE*temp=fopen("temp.txt","w");
    if(fp==NULL || temp==NULL){
        printf("Error: Could not open required files!\n");
        _fcloseall();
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
    printf("\n--- SEARCH MEMBER ---\n");
    member a;
    int search_id;
    printf("Enter Member ID: ");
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
    printf("\n--- MEMBER LIST ---\n");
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
    printf("\n--- ADD NEW BOOK ---\n");
    book b;
    book b2;
    FILE*fp=fopen("books.txt","a+");
    if(fp==NULL){
        printf("Error: Could not open books.txt!\n");
        return;
    }
    printf("Enter Book Details:\n");
    printf("Book ID: ");
    scanf("%d",&b.book_id);

    rewind(fp);
    while(fscanf(fp,"%d|%[^|]|%[^|]|%[^|]|%[^|]|%d|%d",&b2.book_id,b2.book_title,b2.book_author,b2.published_date,b2.isbn,&b2.pages,&b2.is_available)==7){
        if(b.book_id==b2.book_id){
            printf("Duplicate Book ID detected!\n");
            printf("Please re-enter a new Book ID\n");
            printf("Book ID: ");
            scanf("%d",&b.book_id);
            rewind(fp);
        }
    }
    
    char str[40];
    printf("Book Title: ");
    scanf(" %[^\n]",str);
    strcpy(b.book_title,str);

    printf("Book Author: ");
    scanf(" %[^\n]",str);
    strcpy(b.book_author,str);

    printf("Published Date (DD/MM/YYYY): ");
    scanf(" %[^\n]",str);
    strcpy(b.published_date,str);

    printf("ISBN: ");
    scanf(" %[^\n]",str);
    strcpy(b.isbn,str);

    printf("No. of Pages: ");
    scanf("%d",&b.pages);

    b.is_available=1;

    fseek(fp, 0, SEEK_END);
    fprintf(fp,"%d|%s|%s|%s|%s|%d|%d\n",b.book_id,b.book_title,b.book_author,b.published_date,b.isbn,b.pages,b.is_available);
    fclose(fp);
    printf("Book Added Successfully!\n");
}

void search_book(){
    printf("\n--- SEARCH BOOK ---\n");
    book b;
    int search_id;
    printf("Enter Book ID: ");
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

void view_books(){
    printf("\n--- BOOK LIST ---\n");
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

// BOOK LOG FUNCTIONS
void borrow_book(){
    printf("\n--- BORROW BOOK ---\n");
    booklogs c;
    book b;
    member a;
    printf("Enter Borrowing Details:\n");
    printf("Member ID: ");
    scanf("%d",&c.member_id);
    printf("Book ID: ");
    scanf("%d",&c.book_id);
    FILE*fp=fopen("book-logs.txt","a");
    FILE*fp2=fopen("books.txt","r");
    FILE*fp3=fopen("members.txt","r");
    FILE*fp4=fopen("temp.txt","w");
    if(fp==NULL || fp2==NULL || fp3==NULL || fp4==NULL){
        printf("Error: Could not open required files!\n");
        _fcloseall();
        return;
    }
    char borrow_date[15];
    int member_found=0;
    int book_found=0;
    while(fscanf(fp3,"%d|%[^|]|%[^|]|%[^\n]",&a.member_id,a.member_name,a.member_email,a.join_date)==4){
        if(a.member_id==c.member_id){
            member_found=1;
            printf("Member found!\n");
            fclose(fp3);
            break;
        }
    }
    if(!member_found){
        printf("Member not found!\n");
        fclose(fp);
        fclose(fp2);
        fclose(fp3);
        fclose(fp4);
        remove("temp.txt");
        return;
    }
    while(fscanf(fp2,"%d|%[^|]|%[^|]|%[^|]|%[^|]|%d|%d",&b.book_id,b.book_title,b.book_author,b.published_date,b.isbn,&b.pages,&b.is_available)==7){
        if(b.book_id==c.book_id && b.is_available==1){
            book_found=1;
            printf("\nBook Available!\n");
            printf("Enter Borrow Date (DD/MM/YYYY): ");
            scanf(" %[^\n]",borrow_date);
            strcpy(c.borrow_date,borrow_date);
            strcpy(c.return_date,"Pending");
            b.is_available=0;
        }
        fprintf(fp4,"%d|%s|%s|%s|%s|%d|%d\n",b.book_id,b.book_title,b.book_author,b.published_date,b.isbn,b.pages,b.is_available);
    }
    if(!book_found){
        printf("Book unavailable!\n");
        fclose(fp);
        fclose(fp2);
        fclose(fp4);
        remove("temp.txt");
        return;
    }
    fprintf(fp,"%d|%d|%s|%s\n",c.book_id,c.member_id,c.borrow_date,c.return_date);

    fclose(fp);
    fclose(fp2);
    fclose(fp4);
    remove("books.txt");
    rename("temp.txt","books.txt");
    printf("Borrow Logged Successfully!\n");
}

void return_book(){
    printf("\n--- RETURN BOOK ---\n");
    booklogs c;
    book b;
    int bk_id,mem_id;
    char return_date[15];
    printf("Enter Returning Details:\n");
    printf("Book ID: ");
    scanf("%d",&bk_id);
    printf("Member ID: ");
    scanf("%d",&mem_id);
    FILE*fp=fopen("book-logs.txt","r");
    FILE*fp2=fopen("books.txt","r");
    FILE*fp3=fopen("temp1.txt","w");
    FILE*fp4=fopen("temp2.txt","w");
    if(fp==NULL || fp2==NULL || fp3==NULL || fp4==NULL){
        printf("Error: Could not open required files!\n");
        _fcloseall();
        return;
    }
    int found=0;
    while(fscanf(fp,"%d|%d|%[^|]|%[^\n]",&c.book_id,&c.member_id,c.borrow_date,c.return_date)== 4){
        if(c.book_id==bk_id && c.member_id==mem_id && strcmp(c.return_date, "Pending") == 0){
            printf("Borrow history found!\n");
            printf("Enter Return Date (DD/MM/YYYY): ");
            scanf(" %[^\n]",return_date);
            strcpy(c.return_date,return_date);
            found=1;
        }
        fprintf(fp3,"%d|%d|%s|%s\n",c.book_id,c.member_id,c.borrow_date,c.return_date);
    }
    if(!found){
        printf("Borrow history not found!\n");
        fclose(fp);
        fclose(fp2);
        fclose(fp3);
        fclose(fp4);
        remove("temp1.txt");
        remove("temp2.txt");
        return;
    }
    while(fscanf(fp2,"%d|%[^|]|%[^|]|%[^|]|%[^|]|%d|%d",&b.book_id,b.book_title,b.book_author,b.published_date,b.isbn,&b.pages,&b.is_available)==7){
        if(b.book_id==bk_id)
            b.is_available=1;
        fprintf(fp4,"%d|%s|%s|%s|%s|%d|%d\n",b.book_id,b.book_title,b.book_author,b.published_date,b.isbn,b.pages,b.is_available);
    }
    fclose(fp);
    fclose(fp2);
    fclose(fp3);
    fclose(fp4);
    remove("book-logs.txt");
    remove("books.txt");
    rename("temp1.txt","book-logs.txt");
    rename("temp2.txt","books.txt");
    printf("Return logged successfully!\n");
}

void view_booklogs(){
    printf("\n--- BOOK LOGS ---\n");
    booklogs c;
    FILE*fp=fopen("book-logs.txt","r");
    if(fp==NULL){
        printf("Error: Could not open book-logs.txt!\n");
        return;
    }
    while(fscanf(fp,"%d|%d|%[^|]|%[^\n]",&c.book_id,&c.member_id,c.borrow_date,c.return_date)==4){
        printf("Book ID: %d\nMember ID: %d\nBorrow Date: %s\nReturn Date: %s\n\n",c.book_id,c.member_id,c.borrow_date,c.return_date);
    }
    fclose(fp);
}

//MAIN PROGRAM:
int main(){
    //OUTPUT FORMAT & INPUT INTERFACE
    while(1){
        int n;
        printf("\n************LIBRARY MANAGEMENT SYSTEM************\n");
        printf("Choices:\n");
        printf("BOOK MANAGEMENT:\n");
        printf("1. Add Book\n2. Search Book\n3. View Books\n");
        printf("BOOK LOG MANAGEMENT:\n");
        printf("4. Borrow Book\n5. Return Book\n6. View Book Logs\n");
        printf("MEMBER MANAGEMENT:\n");
        printf("7. Add Member\n8. Remove Member\n9. Search Member\n10. View Members\n");
        printf("\n11. Exit\n");
        printf("\nEnter Choice Number: ");
        scanf("%d",&n);
        printf("\n");

        //SWITCH-CASE SYSTEM FOR CALLING FUNCTIONS BASED ON CHOICE
        switch(n){
            case 1: add_book(); break;
            case 2: search_book(); break;
            case 3: view_books(); break;
            case 4: borrow_book(); break;
            case 5: return_book(); break;
            case 6: view_booklogs(); break;
            case 7: add_member(); break;
            case 8: remove_member(); break;
            case 9: search_member(); break;
            case 10: view_members(); break;
            case 11: printf("Exiting Library Management System... Goodbye!\n"); return 0;
            default: printf("Invalid choice! Please enter a number between 1-11.\n");
        }
    }
return 0;
}