#include "menu.h"
#include <string.h>

int main() {
    struct MenuItem menu[MAX_ITEMS] = {
        {1, "Butter Chicken", "Main Course", 350.00},
        {2, "Dal Makhani", "Main Course", 280.00},
        {3, "Paneer Tikka Masala", "Main Course", 320.00},
        {4, "Tandoori Roti", "Bread", 20.00},
        {5, "Butter Naan", "Bread", 40.00},
        {6, "Garlic Naan", "Bread", 50.00},
        {7, "Veg Biryani", "Rice", 250.00},
        {8, "Chicken Biryani", "Rice", 380.00},
        {9, "Chocolate Brownie", "Dessert", 150.00},
        {10, "Gulab Jamun", "Dessert", 80.00}
    };
    int menu_count = 10;
    struct BillItem bill[MAX_ITEMS];
    int bill_item_count = 0;
    float subtotal_after_volume_discount = 0.0;
    float subtotal_before_volume_discount = 0.0;
    int choice_id, quantity, choice_discount;

    while (1) {
        display_menu(menu, menu_count);

        printf("\nEnter item ID to order, 0 to finish order, or -1 to view current bill: ");
        if (scanf("%d", &choice_id) != 1) {
            printf("\n*** Invalid input. Please enter a number. ***\n");
            clear_input_buffer();
            continue;
        }
        
        if (choice_id == 0) {
            break;
        }
        
        if (choice_id == -1) {
            display_current_bill(bill, bill_item_count, subtotal_after_volume_discount);
            continue;
        }

        int found = 0;
        for (int i = 0; i < menu_count; i++) {
            if (menu[i].id == choice_id) {
                found = 1;
                
                do {
                    printf("Enter quantity for %s: ", menu[i].name);
                    if (scanf("%d", &quantity) != 1) {
                        printf("*** Invalid input. Please enter a number. ***\n");
                        clear_input_buffer();
                        quantity = 0;
                    } else if (quantity <= 0) {
                        printf("*** Invalid quantity. Please enter a positive number. ***\n");
                        clear_input_buffer();
                    }
                } while (quantity <= 0); 
                
                float item_price_base = menu[i].price * quantity;
                subtotal_before_volume_discount += item_price_base;
                
                int item_index = -1;
                for (int j = 0; j < bill_item_count; j++) {
                    if (bill[j].id == choice_id) {
                        item_index = j;
                        break;
                    }
                }
                
                if (item_index != -1) {
                    float old_subtotal = bill[item_index].subtotal;
                    bill[item_index].quantity += quantity;
                    
                    float item_discount_rate = (bill[item_index].quantity >= 5) ? VOLUME_DISCOUNT : 0.0;
                    
                    bill[item_index].subtotal = (bill[item_index].price * bill[item_index].quantity) * (1.0 - item_discount_rate);
                    
                    subtotal_after_volume_discount = subtotal_after_volume_discount - old_subtotal + bill[item_index].subtotal;
                    
                    if (item_discount_rate > 0.0) {
                        printf("Volume Discount Applied (%.0f%%) on updated total quantity.\n", VOLUME_DISCOUNT * 100);
                    }
                } else {
                    float item_discount_rate = (quantity >= 5) ? VOLUME_DISCOUNT : 0.0;
                    float item_price_final = item_price_base * (1.0 - item_discount_rate);
                    
                    if (item_discount_rate > 0.0) {
                        printf("Volume Discount Applied (%.0f%%) for %d units.\n", VOLUME_DISCOUNT * 100, quantity);
                    }
                    
                    bill[bill_item_count].id = menu[i].id;
                    strcpy(bill[bill_item_count].name, menu[i].name);
                    bill[bill_item_count].price = menu[i].price;
                    bill[bill_item_count].quantity = quantity;
                    bill[bill_item_count].subtotal = item_price_final;
                    subtotal_after_volume_discount += item_price_final;
                    bill_item_count++;
                }

                printf("\nAdded %d x %s to bill. Current Subtotal: %.2f Rs.\n", quantity, menu[i].name, subtotal_after_volume_discount);
                break;
            }
        }

        if (!found) {
            printf("\n*** Invalid Item ID. Please try again. ***\n");
        }
    }

    if (bill_item_count == 0) {
        printf("\nNo items ordered. Exiting...\n");
        return 0;
    }

    printf("\nYour current subtotal is: %.2f Rs.\n", subtotal_after_volume_discount);
    
    do {
        printf("\nSelect overall discount code:\n");
        printf("1. 10%% Student Discount (Enter %d)\n", DISCOUNT_STUDENT);
        printf("2. 20%% Staff Discount (Enter %d)\n", DISCOUNT_STAFF);
        printf("3. No Discount (Enter %d)\n", DISCOUNT_NONE);
        printf("Enter choice: ");

        if (scanf("%d", &choice_discount) != 1) {
            printf("\n*** Invalid input. Please enter a number. ***\n");
            clear_input_buffer();
            choice_discount = -1;
            continue;
        }

        if (choice_discount != DISCOUNT_STUDENT && choice_discount != DISCOUNT_STAFF && choice_discount != DISCOUNT_NONE) {
            printf("\n*** Invalid discount code. Please use %d, %d, or %d. ***\n", DISCOUNT_STUDENT, DISCOUNT_STAFF, DISCOUNT_NONE);
            choice_discount = -1;
        }
    } while (choice_discount == -1);

    float overall_discount_amount;
    float total_after_overall_discount = apply_overall_discount(subtotal_after_volume_discount, choice_discount, &overall_discount_amount);
    
    float tax_amount = total_after_overall_discount * TAX_RATE;
    float final_total = total_after_overall_discount + tax_amount;

    print_bill(bill, bill_item_count, subtotal_after_volume_discount, final_total, tax_amount);

    return 0;
}