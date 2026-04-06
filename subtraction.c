#include<stdio.h>
#include"apc.h"

/*
Name        : Allen Stanley
Description : Subtract two large numbers stored in linked lists
*/

extern int neg1;  // External flag for negative first number
extern int neg2;  // External flag for negative second number

void sub_num(List **head, List **tail, List2 **head2, List2 **tail2, RList **head3, RList **tail3)
{
    // Initialize pointers to traverse the linked lists
    List *temp1 = *head;
    List2 *temp2 = *head2;
    RList *temp3 = *tail3;
    
    int borrow = 0;        // Tracks borrow during subtraction
    int num1_neg = 0;      // Flag: 0 = num1 >= num2, 1 = num1 < num2
    int count1 = 0;        // Length of first number
    int count2 = 0;        // Length of second number
    
    // ============================================================
    // STEP 1: Calculate the length of first number
    // ============================================================
    while (temp1 != NULL) {
        count1++;
        temp1 = temp1->next;
    }
    temp1 = *tail;  // Reset pointer to tail for subtraction
    
    // ============================================================
    // STEP 2: Calculate the length of second number
    // ============================================================
    while (temp2 != NULL) {
        count2++;
        temp2 = temp2->next;
    }
    temp2 = *tail2;  // Reset pointer to tail for subtraction
    
    // ============================================================
    // STEP 3: Determine which number is larger (for sign handling)
    // ============================================================
    
    // If first number has more digits, it's larger
    if (count1 > count2) {
        num1_neg = 0;
    }
    // If second number has more digits, it's larger
    else if (count1 < count2) {
        num1_neg = 1;
    }
    // If both have same length, compare most significant digits (head)
    else if ((*head)->num > (*head2)->num) {
        num1_neg = 0;
    }
    else {
        num1_neg = 1;
        
        // If most significant digits are equal, compare remaining digits
        if ((*head)->next != NULL && (*head2)->next != NULL) {
            List *temp4 = (*head)->next;
            List2 *temp5 = (*head2)->next;
            
            // Compare digit by digit from most to least significant
            while (temp4 != NULL || temp5 != NULL) {
                if (temp4->num > temp5->num) {
                    num1_neg = 0;  // First number is larger
                    break;
                }
                else if (temp4->num < temp5->num) {
                    // Continue to next digit
                    temp4 = temp4->next;
                    temp5 = temp5->next;
                }
                
                // If we've compared all digits
                if (temp4 == NULL || temp5 == NULL) {
                    num1_neg = 1;  // Second number is larger or equal
                    break;
                }
            }
        }
    }
    
    // ============================================================
    // STEP 4: Perform subtraction from least to most significant digit
    // ============================================================
    while (temp1 != NULL || temp2 != NULL || borrow > 0) {
        // Get current digit values (0 if list ended)
        int num1 = temp1 ? temp1->num : 0;
        int num2 = temp2 ? temp2->num : 0;
        int diff = 0;
        
        // Subtract based on which number is larger
        if (num1_neg == 0) {
            // num1 >= num2: compute (num1 - num2)
            diff = num1 - num2 - borrow;
        }
        else {
            // num1 < num2: compute (num2 - num1)
            diff = num2 - num1 - borrow;
        }
        
        // Handle negative difference (need to borrow)
        if (diff < 0) {
            diff = diff + 10000;  // Add base to make positive
            borrow = 1;           // Set borrow for next digit
        }
        else {
            borrow = 0;
        }
        
        // Create new node for result digit
        RList *new = malloc(sizeof(RList));
        
        // If result list is empty, create first node
        if (*head3 == NULL) {
            new->num = diff;
            new->prev = NULL;
            new->next = NULL;
            *head3 = new;
            *tail3 = new;
        }
        // Otherwise, insert at head (to maintain correct digit order)
        else {
            new->num = diff;
            new->prev = NULL;
            new->next = *head3;
            (*head3)->prev = new;
            *head3 = new;
        }
        
        // Move to previous digits (less significant)
        if (temp1) {
            temp1 = temp1->prev;
        }
        if (temp2) {
            temp2 = temp2->prev;
        }
        
        diff = 0;
    }
    
    // ============================================================
    // STEP 5: Handle special case when result is zero
    // ============================================================
    if ((*tail3)->num == 0 && (*head3)->num == 0) {
        printf("0\n");
        return;
    }
    
    // ============================================================
    // STEP 6: Remove leading zeros from result
    // ============================================================
    else {
        while ((*head3)->num == 0) {
            RList *temp = *head3;
            *head3 = (*head3)->next;
            (*head3)->prev = NULL;
            free(temp);
        }
    }
    
    // ============================================================
    // STEP 7: Print result with appropriate sign
    // ============================================================
    
    // Print negative sign if result should be negative
    if (num1_neg || neg1) {
        printf("-");
        print_list3(*head3);
    }
    else {
        print_list3(*head3);
    }
}