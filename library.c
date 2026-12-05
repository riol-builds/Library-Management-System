#include<stdio.h>
#include<string.h>
typedef struct member{
    int member_id;
    char member_name[40];
    char member_email[40];
    char join_date[15];
} member;

//MEMBER FUNCTIONS:
void add_member(){
    member a;
    printf("Member ID: ");
    scanf("%d",&a.member_id);

    char str [40];
    printf("Enter Member Details:\n");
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
        printf("Error: Could not open members.txt!");
        return;
    }
    fprintf(fp,"%d|%s|%s|%s\n",a.member_id,a.member_name,a.member_email,a.join_date);
    fclose(fp);
    printf("Member Registered Successfully!");
}

void remove_member(){
    member a;
    int search_id;
    printf("Member ID: ");
    scanf("%d",&search_id);

    FILE*fp=fopen("members.txt","r");
    FILE*temp=fopen("temp.txt","w");
    if(fp==NULL || temp==NULL){
        printf("Error: Could not open members.txt!");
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
        printf("Member not found!");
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
        printf("Member Removed Successfully");
    }
}

void search_member(){
    member a;
    int search_id;
    printf("Member ID: ");
    scanf("%d",&search_id);

    FILE*fp=fopen("members.txt","r");
    if(fp==NULL){
        printf("Error: Could not open members.txt!");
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
        printf("Member not found!");
    fclose(fp);
}

void view_members(){
    member a;
    FILE*fp=fopen("members.txt","r");
    if(fp==NULL){
        printf("Error: Could not open members.txt");
        return;
    }
    int count=0;
    while(fscanf(fp,"%d|%[^|]|%[^|]|%[^\n]",&a.member_id,a.member_name,a.member_email,a.join_date)==4){
        printf("Member ID: %d\nMember Name: %s\nMember Email: %s\nJoin Date: %s\n\n",a.member_id,a.member_name,a.member_email,a.join_date);
        count++;
    }
    printf("Total Member Count:%d",count);
    fclose(fp);
}

//MAIN PROGRAM:
int main(){
    add_member();
return 0;
}