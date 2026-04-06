#include <stdio.h>
#include <stdlib.h>

/*
================================================================================
HEADER FILE: apc.h
================================================================================
Description : Header file for Arbitrary Precision Calculator (APC)
              Defines data structures and function prototypes for performing
              arithmetic operations on arbitrarily large integers using
              doubly linked lists with base-10000 representation.

Author      : Allen Stanley
================================================================================
*/

// ============================================================
// CONSTANT DEFINITIONS
// ============================================================
#define SUCCESS 0   // Return code for successful operation
#define FAILURE -1  // Return code for failed operation

// ============================================================
// DATA STRUCTURE DEFINITIONS
// ============================================================

/*
 * Structure: List
 * ---------------
 * Doubly linked list node for storing the first operand
 * Each node stores a 4-digit chunk (0-9999) of the number
 * Numbers are stored in base 10000 for efficient computation
 * 
 * Fields:
 *   num  : Integer value (0-9999) representing 4 digits
 *   prev : Pointer to previous node (more significant digits)
 *   next : Pointer to next node (less significant digits)
 */
typedef struct node
{
    int num;            // Stores 4-digit chunk (base 10000)
    struct node *prev;  // Points to more significant chunk
    struct node *next;  // Points to less significant chunk
} List;

/*
 * Structure: List2
 * ----------------
 * Doubly linked list node for storing the second operand
 * Identical structure to List but uses separate type for clarity
 * Each node stores a 4-digit chunk (0-9999) of the number
 * 
 * Fields:
 *   num  : Integer value (0-9999) representing 4 digits
 *   prev : Pointer to previous node (more significant digits)
 *   next : Pointer to next node (less significant digits)
 */
typedef struct node2
{
    int num;             // Stores 4-digit chunk (base 10000)
    struct node2 *prev;  // Points to more significant chunk
    struct node2 *next;  // Points to less significant chunk
} List2;

/*
 * Structure: RList (Result List)
 * ------------------------------
 * Doubly linked list node for storing the result of operations
 * Each node stores a 4-digit chunk (0-9999) of the result
 * Separate type allows for flexible result handling
 * 
 * Fields:
 *   num  : Integer value (0-9999) representing 4 digits
 *   prev : Pointer to previous node (more significant digits)
 *   next : Pointer to next node (less significant digits)
 */
typedef struct node3
{
    int num;             // Stores 4-digit chunk (base 10000)
    struct node3 *prev;  // Points to more significant chunk
    struct node3 *next;  // Points to less significant chunk
} RList;

// ============================================================
// FUNCTION PROTOTYPES - INPUT/STORAGE OPERATIONS
// ============================================================

/*
 * Function: store_num1
 * --------------------
 * Converts a string representation of a number into a doubly linked list
 * and stores it in List format (for first operand)
 * 
 * Parameters:
 *   head : Pointer to pointer to head of the list
 *   tail : Pointer to pointer to tail of the list
 *   str1 : String containing the number to be stored
 * 
 * Notes:
 *   - Processes string from right to left (least to most significant)
 *   - Creates nodes with 4-digit chunks in base 10000
 *   - Pads with leading zeros if necessary
 */
void store_num1(List **head, List **tail, char str1[]);

/*
 * Function: store_num2
 * --------------------
 * Converts a string representation of a number into a doubly linked list
 * and stores it in List2 format (for second operand)
 * 
 * Parameters:
 *   head2 : Pointer to pointer to head of the list
 *   tail2 : Pointer to pointer to tail of the list
 *   str2  : String containing the number to be stored
 * 
 * Notes:
 *   - Identical functionality to store_num1 but uses List2 type
 *   - Processes string from right to left
 *   - Creates nodes with 4-digit chunks in base 10000
 */
void store_num2(List2 **head2, List2 **tail2, char str2[]);

// ============================================================
// FUNCTION PROTOTYPES - OUTPUT/DISPLAY OPERATIONS
// ============================================================

/*
 * Function: print_list
 * --------------------
 * Prints the List in a debug format showing structure
 * Format: Head -> num1 <-> num2 <-> ... <-> numN -> Tail
 * 
 * Parameters:
 *   head : Pointer to head of the List
 * 
 * Purpose: Debugging and visualization of list structure
 */
void print_list(List *head);

/*
 * Function: print_list2
 * ---------------------
 * Prints the List2 in a debug format showing structure
 * Format: Head -> num1 <-> num2 <-> ... <-> numN -> Tail
 * 
 * Parameters:
 *   head2 : Pointer to head of the List2
 * 
 * Purpose: Debugging and visualization of list structure
 */
void print_list2(List2 *head2);

/*
 * Function: print_list3
 * ---------------------
 * Prints RList as a continuous number (user-facing output)
 * Handles padding of middle chunks with leading zeros
 * 
 * Parameters:
 *   head : Pointer to head of the RList
 * 
 * Purpose: Display final result to user in readable format
 */
void print_list3(RList *head);

/*
 * Function: print_list4
 * ---------------------
 * Prints RList in a debug format showing structure
 * Format: Head -> num1 <-> num2 <-> ... <-> numN -> Tail
 * 
 * Parameters:
 *   head : Pointer to head of the RList
 * 
 * Purpose: Debugging and visualization of result list structure
 */
void print_list4(RList *head);

/*
 * Function: print_list8
 * ---------------------
 * Prints RList as a continuous number with proper formatting
 * Used specifically for division results
 * 
 * Parameters:
 *   head : Pointer to head of the RList
 * 
 * Purpose: Display division result with proper digit padding
 */
void print_list8(RList *head);

// ============================================================
// FUNCTION PROTOTYPES - ARITHMETIC OPERATIONS
// ============================================================

/*
 * Function: add_num
 * -----------------
 * Adds two large numbers represented as doubly linked lists
 * Implements standard addition algorithm with carry propagation
 * 
 * Parameters:
 *   head  : Pointer to pointer to head of first number (List)
 *   tail  : Pointer to pointer to tail of first number (List)
 *   head2 : Pointer to pointer to head of second number (List2)
 *   tail2 : Pointer to pointer to tail of second number (List2)
 *   head3 : Pointer to pointer to head of result (RList)
 *   tail3 : Pointer to pointer to tail of result (RList)
 * 
 * Algorithm:
 *   - Processes from least to most significant digit
 *   - Handles carry propagation in base 10000
 *   - Stores result in RList
 */
void add_num(List **head, List **tail, List2 **head2, List2 **tail2, RList **head3, RList **tail3);

/*
 * Function: sub_num
 * -----------------
 * Subtracts two large numbers represented as doubly linked lists
 * Implements standard subtraction algorithm with borrow handling
 * 
 * Parameters:
 *   head  : Pointer to pointer to head of first number (List)
 *   tail  : Pointer to pointer to tail of first number (List)
 *   head2 : Pointer to pointer to head of second number (List2)
 *   tail2 : Pointer to pointer to tail of second number (List2)
 *   head3 : Pointer to pointer to head of result (RList)
 *   tail3 : Pointer to pointer to tail of result (RList)
 * 
 * Algorithm:
 *   - Determines which number is larger
 *   - Processes from least to most significant digit
 *   - Handles borrow propagation in base 10000
 *   - Manages sign of result
 */
void sub_num(List **head, List **tail, List2 **head2, List2 **tail2, RList **head3, RList **tail3);

/*
 * Function: multi_num
 * -------------------
 * Multiplies two large numbers represented as doubly linked lists
 * Implements standard long multiplication algorithm
 * 
 * Parameters:
 *   head  : Pointer to pointer to head of first number (List)
 *   tail  : Pointer to pointer to tail of first number (List)
 *   head2 : Pointer to pointer to head of second number (List2)
 *   tail2 : Pointer to pointer to tail of second number (List2)
 *   head3 : Pointer to pointer to head of result (RList)
 *   tail3 : Pointer to pointer to tail of result (RList)
 * 
 * Algorithm:
 *   - Uses intermediate array to store partial products
 *   - Multiplies each digit of first number with all digits of second
 *   - Handles carry propagation and converts to RList
 */
void multi_num(List **head, List **tail, List2 **head2, List2 **tail2, RList **head3, RList **tail3);

/*
 * Function: div_num
 * -----------------
 * Divides two large numbers represented as doubly linked lists
 * Implements long division algorithm
 * 
 * Parameters:
 *   head  : Pointer to pointer to head of dividend (List)
 *   tail  : Pointer to pointer to tail of dividend (List)
 *   head2 : Pointer to pointer to head of divisor (List2)
 *   tail2 : Pointer to pointer to tail of divisor (List2)
 *   head3 : Pointer to pointer to head of quotient (RList)
 *   tail3 : Pointer to pointer to tail of quotient (RList)
 * 
 * Algorithm:
 *   - Converts divisor to long integer
 *   - Processes dividend from most to least significant digit
 *   - Calculates quotient digit and remainder at each step
 *   - Handles edge cases (division by larger number = 0)
 * 
 * Note: Does not handle division by zero (assumed validated elsewhere)
 */
void div_num(List **head, List **tail, List2 **head2, List2 **tail2, RList **head3, RList **tail3);

// ============================================================
// END OF HEADER FILE
// ============================================================