#ifndef APC_H
#define APC_H

#include <stdio.h>
#include <stdlib.h>

#define SUCCESS 0
#define FAILURE -1

typedef int data_t;
typedef struct node
{
	struct node *prev;
	data_t data;
	struct node *next;
}Dlist;

/* Include the prototypes here */
int add_magnitude(Dlist *tail1, Dlist *tail2, Dlist **headR, Dlist **tailR);
int sub_magnitude(Dlist *tail1, Dlist *tail2, Dlist **headR, Dlist **tailR);
int addition(Dlist **head1, Dlist **tail1, Dlist **head2, Dlist **tail2, Dlist **headR, Dlist **tailR, int sign1, int sign2, int *signR);
int subtraction(Dlist **head1, Dlist **tail1, Dlist **head2, Dlist **tail2, Dlist **headR, Dlist **tailR, int sign1, int sign2, int *signR);
int multiplication(Dlist **head1, Dlist **tail1, Dlist **head2, Dlist **tail2, Dlist **headR, Dlist **tailR, int sign1, int sign2, int *signR);
int division(Dlist **head1, Dlist **tail1, Dlist **head2, Dlist **tail2, Dlist **headR, Dlist **tailR, int sign1, int sign2, int *signR);
int compare_magnitude(Dlist *head1, Dlist *head2);
int extract_operator_and_validate_operands(char *buffer, char *operator, int *op1_start, int *op2_start, int *sign1, int *sign2);
Dlist* createNode(int val);
int dll_insert_first(Dlist **head, Dlist **tail, int data);
int dll_insert_last(Dlist **head, Dlist **tail, int data);
void free_dll(Dlist *head);
int str_to_dll(const char *str, Dlist **head, Dlist **tail, int *sign);
void print_result(Dlist *head, int sign);
int mul_by_int(Dlist *tail, int num, Dlist **outHead, Dlist **outTail);

#endif
