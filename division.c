#include <stdio.h>
#include <stdlib.h>
#include "apc.h"

/*
Name        : Allen Stanley
Description : Divides two large numbers represented as doubly linked lists
              using long division algorithm with base 10000
*/

// ============================================================
// DIVISION FUNCTION - Divides num1 by num2
// ============================================================
void div_num(List **head, List **tail, List2 **head2, List2 **tail2, RList **head3, RList **tail3)
{
    // Initialize traversal pointers
    List *temp1 = *head;
    List2 *temp2 = *head2;

    int len1 = 0;  // Number of chunks in dividend
    int len2 = 0;  // Number of chunks in divisor

    // ============================================================
    // STEP 1: Calculate length of dividend (first number)
    // ============================================================
    while (temp1 != NULL)
    {
        len1++;
        temp1 = temp1->next;
    }
    temp1 = *tail;  // Reset to tail for later use

    // ============================================================
    // STEP 2: Calculate length of divisor (second number)
    // ============================================================
    while (temp2 != NULL)
    {
        len2++;
        temp2 = temp2->next;
    }
    temp2 = *tail2;  // Reset to tail for later use

    // ============================================================
    // STEP 3: Handle case where dividend < divisor (result is 0)
    // ============================================================
    // If divisor has more chunks, or same chunks but first digit is smaller
    // Note: This is a simplified check; full comparison would need all digits
    if ((len1 < len2) || ((*head)->num < (*head2)->num && len1 == len2))
    {
        printf("0\n");
        return;
    }
    
    // ============================================================
    // STEP 4: Perform long division
    // ============================================================
    else if (len1 >= len2)
    {
        // ----------------------------------------------------
        // Convert divisor list to single long integer
        // ----------------------------------------------------
        List2 *current = *head2;
        long int divisor = 0;
        
        // Combine all chunks: divisor = chunk1*10000^n + chunk2*10000^(n-1) + ...
        while (current)
        {
            divisor = divisor * 10000 + (long int)current->num;
            current = current->next;
        }

        // ----------------------------------------------------
        // Initialize variables for long division algorithm
        // ----------------------------------------------------
        List *current0 = *head;          // Start from most significant chunk
        long int current_value = 0;      // Running value being divided
        
        // Create dummy head node to simplify list construction
        RList *dummy_head = (RList *)malloc(sizeof(RList));
        dummy_head->num = 0;
        dummy_head->prev = NULL;
        dummy_head->next = NULL;
        
        *head3 = dummy_head;
        *tail3 = dummy_head;
        
        int has_significant_digit = 0;   // Flag to skip leading zeros in result

        // ----------------------------------------------------
        // Process each chunk of dividend from left to right
        // ----------------------------------------------------
        while (current0)
        {
            // Bring down next chunk (like bringing down digit in long division)
            current_value = current_value * 10000 + (long int)current0->num;

            // Calculate how many times divisor goes into current value
            long int quotient_digit = current_value / divisor;
            
            // Calculate remainder for next iteration
            current_value = current_value % divisor;

            // Add quotient digit to result (skip leading zeros)
            if (has_significant_digit != 0 || quotient_digit > 0)
            {
                has_significant_digit = 1;  // Found first non-zero digit
                
                // Create new node for this quotient digit
                RList *new_node = (RList *)malloc(sizeof(RList));
                new_node->num = quotient_digit;
                new_node->prev = *tail3;
                new_node->next = NULL;

                // Append to result list
                (*tail3)->next = new_node;
                *tail3 = new_node;
            }
            
            // Move to next chunk of dividend
            current0 = current0->next;
        }

        // ----------------------------------------------------
        // Remove dummy head node and handle edge cases
        // ----------------------------------------------------
        
        // If dummy head still has 0 and there are more nodes, remove dummy
        if ((*head3)->num == 0 && (*head3)->next != NULL)
        {
            RList *temp = *head3;
            *head3 = (*head3)->next;
            (*head3)->prev = NULL;
            free(temp);
        }
        // If only dummy node exists (quotient is 0)
        else if (*tail3 == dummy_head)
        {
            *head3 = dummy_head->next;
            if (*head3)
            {
                (*head3)->prev = NULL;
            }
            free(dummy_head);
        }
    }

    // ============================================================
    // STEP 5: Print the quotient result
    // ============================================================
    print_list8(*head3);
}

// ============================================================
// PRINT FUNCTION - Display quotient as continuous number
// ============================================================
// First chunk printed as-is, subsequent chunks padded with zeros
void print_list8(RList *head)
{
    // Handle empty list (result is 0)
    if (!head)
    {
        printf("0\n");
        return;
    }

    char buffer[1000];  // Buffer to store formatted output
    char *ptr = buffer; // Pointer to current position in buffer
    int first = 1;      // Flag for first chunk

    // Traverse and format each chunk
    while (head)
    {
        if (first)
        {
            // Print first chunk without leading zeros
            // Example: if num = 123, print "123"
            ptr += sprintf(ptr, "%d", head->num);
            first = 0;
        }
        else
        {
            // Print subsequent chunks with leading zeros (4 digits total)
            // Example: if num = 5, print "0005"
            ptr += sprintf(ptr, "%04d", head->num);
        }
        head = head->next;
    }

    // Output complete number
    printf("%s\n", buffer);
}