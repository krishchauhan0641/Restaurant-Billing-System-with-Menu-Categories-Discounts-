#ifndef MENU_H
#define MENU_H

#include <stdio.h>

// --- Constants and Definitions ---
#define MAX_ITEMS 50
#define MAX_NAME_LENGTH 50
#define TAX_RATE 0.05
#define VOLUME_DISCOUNT 0.05

#define DISCOUNT_NONE 0
#define DISCOUNT_STUDENT 10
#define DISCOUNT_STAFF 20

// --- Structure Definitions ---
struct MenuItem {
    int id;
    char name[MAX_NAME_LENGTH];
    char category[MAX_NAME_LENGTH];
    float price;
};

struct BillItem {
    int id;
    char name[MAX_NAME_LENGTH];
    float price;
    int quantity;
    float subtotal;
};

// --- Function Prototypes ---
void display_menu(struct MenuItem menu[], int count);
void print_bill(struct BillItem bill_items[], int item_count, float subtotal_before_discount, float final_total, float tax_amount);
float apply_overall_discount(float subtotal_after_volume_discount, int discount_code, float *discount_amount_out);
void clear_input_buffer();
void display_current_bill(struct BillItem bill_items[], int item_count, float current_subtotal);

#endif // MENU_H