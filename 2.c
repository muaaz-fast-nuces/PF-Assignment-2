#include <stdio.h>
#include <string.h>

int product_count = 5;
int product_ids[100] = {101, 102, 103, 104, 105};
char product_names[100][50] = {"Rice", "Sugar", "Cooking Oil", "Flour", "Tea"};
float product_prices[100] = {150.00, 120.00, 450.00, 80.00, 350.00};
int stock_quantities[100] = {50, 40, 30, 60, 25};

int cart_product_ids[100];
int cart_quantities[100];
int cart_count = 0;

char customer_name[50];
char customer_cnic[20];

void Customer_Information();
void Display_Inventory();
void Add_Item_To_Cart();
void Update_Inventory();
void Display_Total_Bill();
void Show_Invoice();

void main_menu()
{
    int response;
    while(1){
        printf("\n=== SUPERMARKET INVENTORY MANAGEMENT ===\n");
        printf("1. Customer Information\n");
        printf("2. Display Inventory\n");
        printf("3. Add Item to Cart\n");
        printf("4. Display Total Bill\n");
        printf("5. Show Invoice\n");
        printf("6. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &response);
        
        if(response >= 1 && response <= 6){
            switch(response){
                case 1:
                    Customer_Information();
                    break;
                case 2:
                    Display_Inventory();
                    break;
                case 3:
                    Add_Item_To_Cart();
                    break;
                case 4:
                    Display_Total_Bill();
                    break;
                case 5:
                    Show_Invoice();
                    break;
                case 6:
                    return;
            }
        }
        else{
            printf("Invalid choice! Please try again.\n");
        }
    }
}

void Customer_Information()
{
    printf("\n=== CUSTOMER INFORMATION ===\n");
    printf("Enter customer name: ");
    getchar();
    fgets(customer_name, 50, stdin);
    customer_name[strcspn(customer_name, "\n")] = '\0';
    
    printf("Enter CNIC number: ");
    fgets(customer_cnic, 20, stdin);
    customer_cnic[strcspn(customer_cnic, "\n")] = '\0';
    
    printf("Customer information saved successfully!\n");
}

void Display_Inventory()
{
    printf("\n=== INVENTORY LIST ===\n");
    printf("%-10s %-30s %-15s %-15s\n", "ID", "Product Name", "Price", "Stock Qty");
    printf("========================================================================\n");
    
    for(int i = 0; i < product_count; i++){
        printf("%-10d %-30s %-15.2f %-15d\n", 
               product_ids[i], product_names[i], product_prices[i], stock_quantities[i]);
    }
    printf("========================================================================\n");
}

void Add_Item_To_Cart()
{
    int search_id, quantity;
    int index_found = -1;
    
    printf("\n=== ADD ITEM TO CART ===\n");
    printf("Enter Product ID: ");
    scanf("%d", &search_id);
    
    for(int i = 0; i < product_count; i++){
        if(search_id == product_ids[i]){
            index_found = i;
            break;
        }
    }
    
    if(index_found == -1){
        printf("Product ID not found!\n");
        return;
    }
    
    printf("\nProduct Details:\n");
    printf("ID: %d\n", product_ids[index_found]);
    printf("Name: %s\n", product_names[index_found]);
    printf("Price: %.2f\n", product_prices[index_found]);
    printf("Available Stock: %d\n", stock_quantities[index_found]);
    
    if(stock_quantities[index_found] == 0){
        printf("Product out of stock!\n");
        return;
    }
    
    printf("\nEnter quantity to add to cart: ");
    scanf("%d", &quantity);
    
    if(quantity <= 0){
        printf("Invalid quantity!\n");
        return;
    }
    
    if(quantity > stock_quantities[index_found]){
        printf("Not enough stock available!\n");
        return;
    }
    
    int cart_index = -1;
    for(int i = 0; i < cart_count; i++){
        if(cart_product_ids[i] == search_id){
            cart_index = i;
            break;
        }
    }
    
    if(cart_index != -1){
        cart_quantities[cart_index] += quantity;
    }
    else{
        cart_product_ids[cart_count] = search_id;
        cart_quantities[cart_count] = quantity;
        cart_count++;
    }
    
    stock_quantities[index_found] -= quantity;
    
    printf("Item added to cart successfully!\n");
    printf("Updated stock for %s: %d\n", product_names[index_found], stock_quantities[index_found]);
}

void Update_Inventory()
{
    for(int i = 0; i < cart_count; i++){
        for(int j = 0; j < product_count; j++){
            if(cart_product_ids[i] == product_ids[j]){
                stock_quantities[j] -= cart_quantities[i];
                break;
            }
        }
    }
}

void Display_Total_Bill()
{
    if(cart_count == 0){
        printf("\nCart is empty!\n");
        return;
    }
    
    float total = 0.0;
    
    printf("\n=== CART DETAILS ===\n");
    printf("%-10s %-30s %-15s %-15s %-15s\n", "ID", "Product Name", "Price", "Quantity", "Subtotal");
    printf("====================================================================================\n");
    
    for(int i = 0; i < cart_count; i++){
        for(int j = 0; j < product_count; j++){
            if(cart_product_ids[i] == product_ids[j]){
                float subtotal = product_prices[j] * cart_quantities[i];
                printf("%-10d %-30s %-15.2f %-15d %-15.2f\n", 
                       product_ids[j], product_names[j], product_prices[j], 
                       cart_quantities[i], subtotal);
                total += subtotal;
                break;
            }
        }
    }
    
    printf("====================================================================================\n");
    printf("Total Bill: %.2f\n", total);
    
    char promocode[20];
    printf("\nDo you have a promocode? (yes/no): ");
    scanf("%s", promocode);
    
    if(strcmp(promocode, "yes") == 0 || strcmp(promocode, "Yes") == 0){
        char code[20];
        printf("Enter promocode: ");
        scanf("%s", code);
        
        if(strcmp(code, "Eid2025") == 0){
            float discount = total * 0.25;
            float discounted_total = total - discount;
            printf("\nPromocode Applied! 25%% discount\n");
            printf("Discount Amount: %.2f\n", discount);
            printf("Total Bill after discount: %.2f\n", discounted_total);
        }
        else{
            printf("Invalid promocode!\n");
        }
    }
}

void Show_Invoice()
{
    if(cart_count == 0){
        printf("\nNo items in cart to generate invoice!\n");
        return;
    }
    
    float total = 0.0;
    
    printf("\n======================== INVOICE ========================\n");
    printf("Customer Name: %s\n", customer_name);
    printf("Customer CNIC: %s\n", customer_cnic);
    printf("=========================================================\n");
    printf("%-10s %-30s %-10s %-10s %-15s\n", "ID", "Product", "Price", "Qty", "Subtotal");
    printf("=========================================================\n");
    
    for(int i = 0; i < cart_count; i++){
        for(int j = 0; j < product_count; j++){
            if(cart_product_ids[i] == product_ids[j]){
                float subtotal = product_prices[j] * cart_quantities[i];
                printf("%-10d %-30s %-10.2f %-10d %-15.2f\n", 
                       product_ids[j], product_names[j], product_prices[j], 
                       cart_quantities[i], subtotal);
                total += subtotal;
                break;
            }
        }
    }
    
    printf("=========================================================\n");
    printf("Total Bill (without discount): %.2f\n", total);
    
    char promocode[20];
    printf("\nDo you have a promocode? (yes/no): ");
    scanf("%s", promocode);
    
    if(strcmp(promocode, "yes") == 0 || strcmp(promocode, "Yes") == 0){
        char code[20];
        printf("Enter promocode: ");
        scanf("%s", code);
        
        if(strcmp(code, "Eid2025") == 0){
            float discount = total * 0.25;
            float discounted_total = total - discount;
            printf("\nPromocode Applied! 25%% discount\n");
            printf("Discount Amount: %.2f\n", discount);
            printf("Total Bill (with discount): %.2f\n", discounted_total);
        }
        else{
            printf("Invalid promocode!\n");
            printf("Total Bill (without discount): %.2f\n", total);
        }
    }
    else{
        printf("Total Bill (without discount): %.2f\n", total);
    }
    
    printf("=========================================================\n");
    printf("Thank you for shopping with us!\n");
}

int main()
{
    main_menu();
    return 0;
}