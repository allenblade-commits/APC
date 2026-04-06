#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "apc.h"  // Header for List, List2, RList types and arithmetic functions

/*
Name        : Allen Stanley
Description : Large number arithmetic calculator supporting addition, subtraction, 
              multiplication, and division of arbitrarily large integers
*/

// ============================================================
// GLOBAL FLAGS - Track sign of operands
// ============================================================
int neg1 = 0;       // Flag: first number is negative
int neg2 = 0;       // Flag: second number is negative
int both_neg = 0;   // Flag: both numbers are negative

// ============================================================
// FUNCTION PROTOTYPES
// ============================================================
void store_num1(List **head, List **tail, char str1[]);
void store_num2(List2 **head2, List2 **tail2, char str2[]);
void print_list(List *head);
void print_list2(List2 *head);
void print_list3(RList *head);
void print_list4(RList *head);

// ============================================================
// MAIN FUNCTION
// ============================================================
int main(int argc, char *argv[])
{
    char condition = 'y';

    // Main calculation loop - continues until user chooses to exit
    while (condition == 'y')
    {
        // Variables for input parsing
        char str1[100], str2[100];  // Store the two numbers
        char operator;               // Store the arithmetic operator
        char input[200];            // Buffer for entire input line

        // ============================================================
        // STEP 1: Get user input
        // ============================================================
		printf("HELLO!!!\n");
        printf("Enter INPUT (Num_1 operator Num_2) : ");
        scanf(" %199[^\n]", input);  // Read entire line including spaces

        // ============================================================
        // STEP 2: Parse input into components
        // ============================================================
        // Extract: number1, operator, number2 from input string
        sscanf(input, "%[0-9-]%*c%c%*c%[0-9-]", str1, &operator, str2);

        // ============================================================
        // STEP 3: Detect and handle negative numbers
        // ============================================================
        
        // Check if both numbers are negative
        if (str1[0] == '-' && str2[0] == '-')
        {
            both_neg = 1;
        }
        
        // Process first number's sign
        if (str1[0] == '-')
        {
            neg1 = 1;
            memmove(str1, str1 + 1, strlen(str1));  // Remove leading '-'
        }
        
        // Process second number's sign
        if (str2[0] == '-')
        {
            neg2 = 1;
            memmove(str2, str2 + 1, strlen(str2));  // Remove leading '-'
        }

        // ============================================================
        // STEP 4: Store numbers in linked lists (base 10000)
        // ============================================================
        
        // Initialize first number list
        List *head = NULL;
        List *tail = NULL;
        store_num1(&head, &tail, str1);

        // Initialize second number list
        List2 *head2 = NULL;
        List2 *tail2 = NULL;
        store_num2(&head2, &tail2, str2);

        // Initialize result list
        RList *head3 = NULL;
        RList *tail3 = NULL;

        // ============================================================
        // STEP 5: Perform arithmetic operation based on operator
        // ============================================================
        printf("RESULT : ");
        
        switch (operator)
        {
        case '+':
            // Validate operands
            if (head == NULL || head2 == NULL)
            {
                printf("Syntax error pass 2 operands\n");
                return 0;
            }
            
            // Handle addition with signs
            if (both_neg == 1)
            {
                // (-a) + (-b) = -(a + b)
                printf("-");
                add_num(&head, &tail, &head2, &tail2, &head3, &tail3);
            }
            else if (neg1 || neg2)
            {
                // (-a) + b = b - a  OR  a + (-b) = a - b
                sub_num(&head, &tail, &head2, &tail2, &head3, &tail3);
            }
            else
            {
                // a + b (both positive)
                add_num(&head, &tail, &head2, &tail2, &head3, &tail3);
            }
            break;

        case '-':
            // Validate operands
            if (head == NULL || head2 == NULL)
            {
                printf("Syntax error pass 2 operands\n");
                return 0;
            }
            
            // Handle subtraction with signs
            if (neg1 == 1)
            {
                // (-a) - b = -(a + b)
                printf("-");
                add_num(&head, &tail, &head2, &tail2, &head3, &tail3);
            }
            else
            {
                // a - b OR a - (-b) = a + b
                sub_num(&head, &tail, &head2, &tail2, &head3, &tail3);
            }
            break;

        case '*':
            // Validate operands
            if (head == NULL || head2 == NULL)
            {
                printf("Syntax error pass 2 operands\n");
                return 0;
            }
            
            // Handle multiplication with signs
            if ((neg1 == 1 && neg2 == 0) || (neg1 == 0 && neg2 == 1))
            {
                // (-a) * b = -(a * b)  OR  a * (-b) = -(a * b)
                printf("-");
                multi_num(&head, &tail, &head2, &tail2, &head3, &tail3);
            }
            else
            {
                // a * b  OR  (-a) * (-b) = a * b (both positive or both negative)
                multi_num(&head, &tail, &head2, &tail2, &head3, &tail3);
            }
            break;

        case '/':
            // Validate operands
            if (head == NULL || head2 == NULL)
            {
                printf("Syntax error pass 2 operands\n");
                return 0;
            }
            
            // Handle division with signs
            if ((neg1 == 1 && neg2 == 0) || (neg1 == 0 && neg2 == 1))
            {
                // (-a) / b = -(a / b)  OR  a / (-b) = -(a / b)
                printf("-");
                div_num(&head, &tail, &head2, &tail2, &head3, &tail3);
                neg1 = 0;
                neg2 = 0;
            }
            else
            {
                // a / b  OR  (-a) / (-b) = a / b
                div_num(&head, &tail, &head2, &tail2, &head3, &tail3);
                both_neg = 0;
            }
            break;

        default:
            printf("PASS THE CORRECT OPERATOR!!!\n");
            break;
        }

        // ============================================================
        // STEP 6: Reset flags for next iteration
        // ============================================================
        neg1 = 0;
        neg2 = 0;
        both_neg = 0;

        // ============================================================
        // STEP 7: Prompt to continue or exit
        // ============================================================
        printf("Do you want to continue?\ny/n : ");
        scanf(" %c", &condition);
    }

    return 0;
}

// ============================================================
// STORE FIRST NUMBER - Convert string to linked list
// ============================================================
// Numbers are stored in base 10000 (each node holds 4 digits)
// List is built from least to most significant digit
void store_num1(List **head, List **tail, char str1[])
{
    int j = strlen(str1) - 1;  // Start from last character (least significant)
    char str3[5];              // Buffer for 4 digits + null terminator

    // Process string in chunks of 4 digits from right to left
    while (j >= 0)
    {
        int k;
        
        // Extract up to 4 digits
        for (k = 0; k < 4 && j >= 0; k++, j--)
        {
            str3[3 - k] = str1[j];  // Fill buffer from right to left
        }
        
        // Pad with leading zeros if less than 4 digits
        while (k < 4)
        {
            str3[3 - k] = '0';
            k++;
        }
        str3[4] = '\0';  // Null terminate

        // Convert 4-digit string to integer
        int num1 = atoi(str3);
        
        // Create new node
        List *new = malloc(sizeof(List));
        if (new == NULL)
        {
            printf("Memory allocation failed.\n");
            exit(1);
        }
        new->num = num1;
        new->prev = NULL;

        // Insert at head (builds list with most significant digit at head)
        if (*head == NULL)
        {
            *head = new;
            *tail = new;
            new->next = NULL;
        }
        else
        {
            new->next = *head;
            (*head)->prev = new;
            *head = new;
        }
    }
}

// ============================================================
// STORE SECOND NUMBER - Convert string to linked list
// ============================================================
// Same logic as store_num1 but uses List2 type
void store_num2(List2 **head2, List2 **tail2, char str2[])
{
    int j = strlen(str2) - 1;
    char str3[5];

    while (j >= 0)
    {
        int k;
        
        // Extract up to 4 digits
        for (k = 0; k < 4 && j >= 0; k++, j--)
        {
            str3[3 - k] = str2[j];
        }
        
        // Pad with leading zeros if needed
        while (k < 4)
        {
            str3[3 - k] = '0';
            k++;
        }
        str3[4] = '\0';

        // Convert to integer
        int num2 = atoi(str3);
        
        // Create and insert new node
        List2 *new = malloc(sizeof(List2));
        if (new == NULL)
        {
            printf("Memory allocation failed.\n");
            exit(1);
        }
        new->num = num2;
        new->prev = NULL;

        if (*head2 == NULL)
        {
            *head2 = new;
            *tail2 = new;
            new->next = NULL;
        }
        else
        {
            new->next = *head2;
            (*head2)->prev = new;
            *head2 = new;
        }
    }
}

// ============================================================
// PRINT FUNCTIONS - Display linked lists
// ============================================================

// Print List type with structural markers (for debugging)
void print_list(List *head)
{
    if (head == NULL)
    {
        printf("INFO : List is empty\n");
        return;
    }
    printf("Head -> ");
    while (head)
    {
        printf("%d <-", head->num);
        head = head->next;
        if (head)
            printf("> ");
    }
    printf(" Tail\n");
}

// Print List2 type with structural markers (for debugging)
void print_list2(List2 *head)
{
    if (head == NULL)
    {
        printf("INFO : List is empty\n");
        return;
    }
    printf("Head -> ");
    while (head)
    {
        printf("%d <-", head->num);
        head = head->next;
        if (head)
            printf("> ");
    }
    printf(" Tail\n");
}

// Print RList type as continuous number (for final output)
void print_list3(RList *head)
{
    if (head == NULL)
    {
        printf("INFO : List is empty\n");
        return;
    }
    
    // Print each node's value
    while (head)
    {
        // Pad with leading zeros for middle nodes (except first)
        if (head->num == 0)
            printf("000");
        else
            printf("%d", head->num);
        head = head->next;
    }
    printf("\n");
}

// Print RList type with structural markers (for debugging)
void print_list4(RList *head)
{
    if (head == NULL)
    {
        printf("INFO : List is empty\n");
        return;
    }
    printf("Head -> ");
    while (head)
    {
        printf("%d <-", head->num);
        head = head->next;
        if (head)
            printf("> ");
    }
    printf(" Tail\n");
}