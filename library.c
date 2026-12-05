#include<stdio.h>
#include<string.h>
typedef struct member{
    int member_id;
    char member_name[20];
    char member_email[40];
    char join_date[11];
} member;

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
int main(){
    add_member();
return 0;
}