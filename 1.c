#include <stdio.h>
#include <string.h>
int book_count = 0;
int isbns[100];
char titles[100][50];
float prices[100];
int quantities[100];
void Add_New_Book(int *book_count,int isbns[],char titles[][50],float prices[],int quantities[]);
void Process_sales(int *book_count,int isbns[],char titles[][50],float prices[],int quantities[]);
void Generate_Report(int *book_count,int isbns[],char titles[][50],float prices[],int quantities[]);
void main_menu()
{
    int response;
    while(1){
    while(1){
         printf("ENTER CORRESPONDING NUMBER TO THE OPERATION REQUIRED\n"
         "1.Add a new book\n"
         "2.Process sales\n"
         "3.Generate a Report\n"
        "4.Exit\n");
    scanf("%d",&response);
        if(response >= 1 && response<=4)
        {
            break;
        }
        else
        {
            continue;
        }
    }
    switch(response)
        {
        case 1:
        Add_New_Book(&book_count, isbns, titles, prices, quantities);
        break;
        case 2:
        Process_sales(&book_count, isbns, titles, prices, quantities);
        break;
        case 3:
        Generate_Report(&book_count, isbns, titles, prices, quantities);
        break;
        case 4:
        return;
        }
    }
}
void Add_New_Book(int *book_count,int isbns[],char titles[][50],float prices[],int quantities[])
{
    if (*book_count >= 100) {
        printf("Error: Inventory is full!\n");
        return;
    }
    int x;
    printf("ENTER ISBN OF THE BOOK\n");
    scanf("%d",&x);
    if(x<0){
        printf("INVALID ISBNS!ISBNS ARE POSITIVE.");
        return;
    }
    int temp = x;
    int digit_count = 0;
    while(temp!=0){
        temp/=10;
        digit_count++;
    }
    if(digit_count<4||digit_count>10)
    {
        printf("invalid isbns");
        return;
    }
    for(int i=0;i<*book_count;i++)
    {
        if(x==isbns[i]){
            printf("ISBNS ALREADY EXISTS!");
            return;
        }
    }
    isbns[*book_count] = x;
    printf("ENTER TITLE OF THE BOOK:\n");
    getchar();
    fgets(titles[*book_count],50,stdin);
    titles[*book_count][strcspn(titles[*book_count], "\n")] = '\0';
    printf("ENTER PRICE OF THE BOOK:\n");
    scanf("%f",&prices[*book_count]);
    printf("ENTER QUANTITY OF THE BOOK:\n");
    scanf("%d",&quantities[*book_count]);
    (*book_count)++;
    return;
}
void Process_sales(int *book_count,int isbns[],char titles[][50],float prices[],int quantities[])
{
    int search_book,quantity;
    int index_required = -1;
    printf("ENTER THE ISBNS OF THE REQUIRED BOOK:\n");
    scanf("%d",&search_book);
    if(search_book<0){
        printf("INVALID ISBNS!ISBNS ARE POSITIVE.");
        return;
    }
    int temp = search_book;
    int digit_count = 0;
    while(temp!=0){
        temp/=10;
        digit_count++;
    }
    if(digit_count<4||digit_count>10)
    {
        printf("invalid isbns");
        return;
    }
    for(int n = 0; n < *book_count ;n++)
    {
        if(search_book == isbns[n]){
            index_required = n;
            break;
        }
        else{
            continue;
        }
    }
    if(index_required == -1){
        printf("ISBNS NOT FOUND");
        return;
    }
    printf("IS THIS THE REQUIRED BOOK WITH\nISBNS:%d\nTITLE:%s\nPRICE:%.2f\nQuantity:%d",isbns[index_required],titles[index_required],prices[index_required],quantities[index_required]);
    if(quantities[index_required] == 0){
        printf("SALE CAN NOT BE PROCESSED DUE TO INVENTORY.");
        return;
    }
    while(1){
    printf("ENTER QUANTITY OF THE BOOK\n");
    scanf("%d",&quantity);
        if(quantity<0)
        {
        printf("INVALID QUANTITY");
        }
        if(quantity > quantities[index_required])
        {
            printf("NOT ENOUGH QUANTITY");
        }
        else{
            break;
        }
    }
    quantities[index_required]-=quantity;
    printf("\n--- Sale Processed Successfully! ---\n");
    printf("Sold: %d copies\n", quantity);
    printf("Remaining stock: %d\n", quantities[index_required]);
    printf("Total amount: %.2f\n", prices[index_required] * quantity);
}
void Generate_Report(int *book_count,int isbns[],char titles[][50],float prices[],int quantities[])
{
    printf("===============BOOKS WITH STOCK QUANTITY LESS THAN 5 BOOKS ARE:=================\n");
    printf("%-15s %-40s %-10s %-10s\n", "ISBN", "TITLE", "PRICE", "QUANTITY");
    printf("================================================================================\n");
    int index,found = 0;
    for(int n = 0; n <*book_count;n++){
        if(quantities[n]<5){
            index = n;
            printf("%-15d %-40s %-10.2f %-10d\n", isbns[index], titles[index], prices[index], quantities[index]);
            found =1;
        }
    }
     if(found == 0){
        printf("No Books found with low stocks");
    }
    printf("================================================================================\n");
   
    
}
int main() {
   main_menu();
    return 0;
}


