#include<stdio.h>
#include<string.h>
#include<stdlib.h>
typedef struct Info{
    char name[50];
    long long int pno;     //bcoz it is easy to store 10 digit number in long long int
    char add[200];    
}in;
int main(){
    int b;
    while(1){
    printf("\n------------------------------------------\n");
    printf(">>> For Entering Data Records, Press ==> '1'\n");            // Options 
    printf(">>> For Reading Complete Data, Press ==> '2'\n"); 
    printf(">>> For Searching Particular Data, Press ==> '3'\n");
    printf(">>> For Exiting Program, Press ==> '0' \n");
    printf(">>> Enter Your Choice  ==>  ");
    scanf("%d",&b);
    getchar();

    //*******Data Entry**********
    if(b==1){
    int n;
    printf("Enter the number of records you want to enter: ");
    scanf("%d",&n);
    getchar();
     in a[n]; 
    FILE *ptr=fopen("app.txt","a+");
    if(ptr==NULL){
        printf("File Does Not Exist");
    }
    for (int  i = 0; i < n; i++){                     // Data Entry Inside File
        printf("Enter data for record ==> %d:\n",i+1);
        printf("Name: ");
        fgets(a[i].name,50,stdin);
        a[i].name[strcspn(a[i].name, "\n")] = '\0';
        printf("Phone Number: ");
        scanf("%lld",&a[i].pno);
        getchar();      // Consume Newline Character
        printf("Address: ");
        fgets(a[i].add,200,stdin);
        a[i].name[strcspn(a[i].name, "\n")] = '\0';
        fprintf(ptr,"Name: %s\n Phone Number: %lld\n Address: %s\n",a[i].name,a[i].pno,a[i].add);       
    }
    fclose(ptr);                //Closing a file is necessary
    }

    //******Getting All Data Inside A File******
     else if(b==2){
        FILE *ptr2=fopen("app.txt","r");
    if(ptr2==NULL){
        printf("----Error:  File Not Found----\n");
    return 1;
    }
        in x;
        while((fscanf(ptr2,"Name: %[^\n]\nPhone Number: %lld\nAddress: %[^\n]\n",x.name,&x.pno,x.add)) ==3){ //Checks all 3 data are entered
            printf("Name: %s \n Phone Number: %lld \n Address: %s\n",x.name,x.pno,x.add);
        }
        printf(" ==> Reached End Of File\n");  // A msg that indicates all data are printed
      fclose(ptr2);
    }

    //*******Data Search********
    else if(b==3){
    long long int k;
    int found=0;
    FILE *ptr1=fopen("app.txt","r");
    if(ptr1==NULL){
        printf("----Error:  File Not Found----\n");
    return 1;
    }
    in temp;                     // A Temporay Variable For Storing Data While Reading
    printf("Enter The Phone Number You Want To Find Data About Person:- ");
    scanf("%lld",&k);
    getchar();  
    while(fscanf(ptr1,"Name: %[^\n]\nPhone Number: %lld\nAddress: %[^\n]\n",temp.name,&temp.pno,temp.add) != EOF){   
        if(k==temp.pno){                                                                                        
            printf("The Person Whose Information You Are Finding Are Given Below:-\n");                        
            printf("Name: %s \n Phone Number: %lld \n Address: %s\n",temp.name,temp.pno,temp.add);
            found=1;
            break;
        }
    }
    if(found==0){
        printf("The Person With %lld Phone Number Is Not Found\n",k);
    }
    fclose(ptr1);
    }
    else if(b==0){
    printf(" Exiting The Program..................");
    return 0;
    }
    else{
        printf("Error Input Provided Please Enter A Correct Input\n");
    }
    }
    return 0;
}