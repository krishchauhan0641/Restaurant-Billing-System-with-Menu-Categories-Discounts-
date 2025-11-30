#include "menu.h"
#include <string.h>
#include <stdlib.h>

void clear_input_buffer() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

void display_menu(struct MenuItem menu[], int count) {
    printf("\n\n\t\t\t\t*** MENU CARD ***\n");
    printf("========================================================================\n");
    printf("| ID | CATEGORY | ITEM | PRICE (Rs.) |\n");
    printf("========================================================================\n");
    for (int i = 0; i < count; i++) {
        printf("| %-2d | %-10s | %-40s | %-11.2f |\n", menu[i].id, menu[i].category, menu[i].name, menu[i].price);
    }
    printf("========================================================================\n");
    printf("NOTE: Ordering 5 or more of any item gets a %.0f%% volume discount on that item.\n", VOLUME_DISCOUNT * 100);
}

void display_current_bill(struct BillItem bill_items[], int item_count, float current_subtotal) {
    if (item_count == 0) {
        printf("\n*** Current Bill is Empty ***\n");
        return;
    }
    printf("\n\n\t\t\t\t*** CURRENT ORDER ***\n");
    printf("========================================================\n");
    printf("| Qty | Item | Subtotal (Rs.) |\n");
    printf("========================================================\n");
    for (int i = 0; i < item_count; i++) {
        printf("| %-3d | %-40s | %-14.2f |\n", bill_items[i].quantity, bill_items[i].name, bill_items[i].subtotal);
    }
    printf("========================================================\n");
    printf("\t\t\t\t\t\tRunning Subtotal: %.2f Rs.\n", current_subtotal);
}

float apply_overall_discount(float subtotal_after_volume_discount, int discount_code, float *discount_amount_out) {
    float discount_rate = 0.0;
    *discount_amount_out = 0.0;
    
    switch (discount_code) {
        case DISCOUNT_STUDENT:
            discount_rate = 0.10;
            printf("10%% Student Discount Applied.\n");
            break;
        case DISCOUNT_STAFF:
            discount_rate = 0.20;
            printf("20%% Staff Discount Applied.\n");
            break;
        case DISCOUNT_NONE:
        default:
            printf("No overall discount applied.\n");
            return subtotal_after_volume_discount;
    }
    
    *discount_amount_out = subtotal_after_volume_discount * discount_rate;
    return subtotal_after_volume_discount - *discount_amount_out;
}

void print_bill(struct BillItem bill_items[], int item_count, float subtotal_before_discount, float final_total, float tax_amount) {
    printf("\n\n\t\t\t\t*** FINAL BILL ***\n");
    printf("========================================================================\n");
    printf("| Qty | Item | Price (Rs.) | Subtotal (Rs.) |\n");
    printf("========================================================================\n");
    for (int i = 0; i < item_count; i++) {
        printf("| %-3d | %-40s | %-11.2f | %-14.2f |\n", bill_items[i].quantity, bill_items[i].name, bill_items[i].price, bill_items[i].subtotal);
    }
    printf("========================================================================\n");
    printf("\t\t\t\t\t\t\tSubtotal (Before Tax/Overall Disc.): %.2f Rs.\n", subtotal_before_discount);
    printf("\t\t\t\t\t\t\tTax (%.0f%%): %.2f Rs.\n", TAX_RATE * 100, tax_amount);
    printf("------------------------------------------------------------------------\n");
    printf("\t\t\t\t\t\t\tGRAND TOTAL: %.2f Rs.\n", final_total);
    printf("========================================================================\n");
    printf("\t\t\t\t\t\t\tThank You! Visit Again.\n");
}