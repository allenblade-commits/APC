#include<stdio.h>
#include"apc.h"

/*
Name        : Allen Stanley
Description : Multiply two large numbers stored in linked lists
*/

void multi_num(List **head, List **tail, List2 **head2, List2 **tail2, RList **head3, RList **tail3)
{
    // Initialize pointers to traverse the linked lists
    List *temp1 = *head;
    List2 *temp2 = *head2;
    RList *temp3 = *tail3;
    
    // Check if either number is zero
    if ((*tail)->num == 0 || (*tail2)->num == 0) {
        printf("0\n");
        return;
    }
    
    // Calculate length of first number (List)
    int len1 = 0;
    while (temp1 != NULL) {
        len1++;
        temp1 = temp1->next;
    }
    temp1 = *tail;  // Reset pointer to tail for multiplication
    
    // Calculate length of second number (List2)
    int len2 = 0;
    while (temp2 != NULL) {
        len2++;
        temp2 = temp2->next;
    }
    temp2 = *tail2;  // Reset pointer to tail for multiplication
    
    // Create result array to store intermediate multiplication results
    // Maximum size needed is sum of both lengths
    int result_size = len1 + len2;
    int *result_array = (int *)calloc(result_size, sizeof(int));
    
    // Perform multiplication using standard long multiplication algorithm
    // Process from least significant digit (tail) to most significant (head)
    int i = 0;
    int j;
    
    // Outer loop: iterate through first number
    while (temp1 != NULL) {
        j = i;
        temp2 = *tail2;
        
        // Inner loop: multiply current digit of first number with all digits of second number
        while (temp2 != NULL) {
            // Add product to appropriate position in result array
            result_array[j] = result_array[j] + (temp1->num * temp2->num);
            temp2 = temp2->prev;
            j++;
        }
        
        temp1 = temp1->prev;
        i++;
    }
    
    // Handle carries and build result linked list
    int carry = 0;
    for (int i = 0; i < result_size; i++) {
        // Add carry from previous position
        result_array[i] = result_array[i] + carry;
        
        // Check if current position exceeds base (10000)
        if (result_array[i] > 10000) {
            carry = result_array[i] / 10000;
            result_array[i] %= 10000;
        }
        
        // Create new node only for non-zero values
        if (result_array[i] != 0) {
            RList *new = malloc(sizeof(RList));
            
            // If result list is empty, create first node
            if (*head3 == NULL) {
                new->num = result_array[i];
                new->prev = NULL;
                new->next = NULL;
                *head3 = new;
                *tail3 = new;
            }
            // Otherwise, insert at head (to maintain correct digit order)
            else {
                new->num = result_array[i];
                new->prev = NULL;
                new->next = *head3;
                (*head3)->prev = new;
                *head3 = new;
            }
        }
    }
    
    // Free dynamically allocated memory
    free(result_array);
    
    // Display the result
    print_list3(*head3);
}