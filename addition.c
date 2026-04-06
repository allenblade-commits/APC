#include <stdio.h>
#include "apc.h"

/*
Name        : Allen Stanley
Description : Adds two large numbers stored in doubly linked lists
              using standard addition algorithm with carry propagation
*/

// ============================================================
// ADDITION FUNCTION - Adds num1 + num2
// ============================================================
void add_num(List **head, List **tail, List2 **head2, List2 **tail2, RList **head3, RList **tail3)
{
    // ============================================================
    // STEP 1: Initialize pointers for traversal
    // ============================================================
    List *temp1 = *head;     // Points to current node in first number
    List2 *temp2 = *head2;   // Points to current node in second number
    RList *temp3 = *tail3;   // Points to tail of result (initialized but not used)

    int num_node1 = 0;       // Counter for nodes in first list
    int carry = 0;           // Tracks carry during addition

    // ============================================================
    // STEP 2: Count nodes in first number
    // ============================================================
    while (temp1 != NULL)
    {
        num_node1++;
        temp1 = temp1->next;
    }

    // Reset pointer to tail to start addition from least significant digit
    temp1 = *tail;

    // ============================================================
    // STEP 3: Count nodes in second number
    // ============================================================
    int num_node2 = 0;       // Counter for nodes in second list
    
    while (temp2 != NULL)
    {
        num_node2++;
        temp2 = temp2->next;
    }

    // Reset pointer to tail to start addition from least significant digit
    temp2 = *tail2;

    // ============================================================
    // STEP 4: Initialize result list
    // ============================================================
    *head3 = NULL;
    *tail3 = NULL;

    // ============================================================
    // STEP 5: Perform addition from least to most significant digit
    // ============================================================
    // Continue until both numbers are exhausted AND carry is zero
    while (temp1 != NULL || temp2 != NULL || carry > 0)
    {
        int sum = 0;  // Stores sum of current digit position

        // Add digit from first number (if available)
        if (temp1 != NULL)
        {
            sum += temp1->num;
            temp1 = temp1->prev;  // Move to more significant digit
        }

        // Add digit from second number (if available)
        if (temp2 != NULL)
        {
            sum += temp2->num;
            temp2 = temp2->prev;  // Move to more significant digit
        }

        // Add carry from previous position
        sum += carry;

        // ============================================================
        // Handle carry propagation (base 10000)
        // ============================================================
        if (sum >= 10000)
        {
            carry = 1;           // Set carry for next position
            sum -= 10000;        // Keep only the remainder
        }
        else
        {
            carry = 0;           // No carry needed
        }

        // ============================================================
        // Create new node and add to result list
        // ============================================================
        RList *new = malloc(sizeof(RList));
        
        // Check if result list is empty
        if (*head3 == NULL)
        {
            // First node in result list
            new->num = sum;
            new->prev = NULL;
            new->next = NULL;
            *head3 = new;
            *tail3 = new;
        }
        else
        {
            // Insert at head (builds list from right to left)
            // This maintains correct digit order: most significant at head
            new->num = sum;
            new->prev = NULL;
            new->next = *head3;
            (*head3)->prev = new;
            *head3 = new;
        }

        // Reset sum for next iteration (optional, as it's reassigned)
        sum = 0;
    }

    // ============================================================
    // STEP 6: Display the result
    // ============================================================
    print_list3(*head3);
}