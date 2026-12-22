/**************************************************************************************************************************************************************
*Author: Sahil Hamid Shaikh
*Project: Arbitary Precision Calculator(APC)
*Title		: main function
*Description	: This function is used as the driver function for the all the functions
***************************************************************************************************************************************************************/
#include "apc.h"
#include <ctype.h>
#include <string.h>
#include <stdio.h>
#include <stdlib.h>

int main()
{
	/* Declare the pointers */
	Dlist *head1 = NULL, *tail1 = NULL;
	Dlist *head2 = NULL, *tail2 = NULL;
	Dlist *headR = NULL, *tailR = NULL;
	char option, operator;

	do
	{
		/* Code for reading the inputs */
		char *buffer = (char*)malloc(sizeof(char) * 32);
		int capacity = 32;
		int len = 0;
		int ch;
		if (buffer == NULL)
		{
			printf("Error: Heap allocation failed!!\n");
			continue;
		}

		int has_invalid_char = 0;
		while ((ch = getchar()) != '\n' && ch != EOF)
		{
			if ((len + 1) >= capacity)
			{
				char *temp = (char*)realloc(buffer, capacity + 32);
				if (temp == NULL)
				{
					printf("Error: Heap re-allocation failed!!\n");
					free(buffer);
					return 1;
				}
				buffer = temp;
				capacity += 32;
			}

			if (isdigit((unsigned char)ch) || ch == '+' || ch == '-' || ch == '*' || ch == '/')
			{
				buffer[len] = (unsigned char)ch;
				len++;
			}
			else if (!isspace((unsigned char)ch))
			{
				has_invalid_char = 1;
			}
		}

		if (has_invalid_char || len == 0)
		{
			printf("Invalid Input:-( Try again...\n");
			free(buffer);
			printf("Want to continue? Press [yY | nN]: ");
			scanf("\n%c", &option);
			while ((ch = getchar()) != '\n' && ch != EOF);
			continue;
		}

		buffer[len] = '\0'; // string termination

		/* Function for extracting the operator and operand */
		int op1_start, op2_start, sign1, sign2;
		if (extract_operator_and_validate_operands(buffer, &operator, &op1_start, &op2_start, &sign1, &sign2) == FAILURE)
		{
			printf("Invalid Input:-( Try again...\n");
			free(buffer);
			printf("Want to continue? Press [yY | nN]: ");
			scanf("\n%c", &option);
			while ((ch = getchar()) != '\n' && ch != EOF);
			continue;
		}
		
		/* Convert to Dlist 4 digit each node */
		if (str_to_dll(&buffer[op1_start], &head1, &tail1, &sign1) == FAILURE)
		{
			printf("ERROR: String to dll conversion failed!!\n");
			free(buffer);
			return 1;
		}
		if (str_to_dll(&buffer[op2_start], &head2, &tail2, &sign2) == FAILURE)
		{
			printf("ERROR: String to dll conversion failed!!\n");
			free(buffer);
			free_dll(head1);
			return 1;
		}

		free(buffer);

		int sign = 1;
		int status = SUCCESS;

		switch (operator)
		{
			case '+':
				/* call the function to perform the addition operation */
				status = addition(&head1, &tail1, &head2, &tail2, &headR, &tailR, sign1, sign2, &sign);
				if (status == SUCCESS)
				{
					print_result(headR, sign);
				}
				break;
			case '-':	
				/* call the function to perform the subtraction operation */
				status = subtraction(&head1, &tail1, &head2, &tail2, &headR, &tailR, sign1, sign2, &sign);
				if (status == SUCCESS)
				{
					print_result(headR, sign);
				}
				break;
			case '*':	
				/* call the function to perform the multiplication operation */
				status = multiplication(&head1, &tail1, &head2, &tail2, &headR, &tailR, sign1, sign2, &sign);
				if (status == SUCCESS)
				{
					print_result(headR, sign);
				}
				break;
			case '/':	
				/* call the function to perform the division operation */
				status = division(&head1, &tail1, &head2, &tail2, &headR, &tailR, sign1, sign2, &sign);
				if (status == SUCCESS)
				{
					print_result(headR, sign);
				}
				break;
			default:
				printf("Invalid Input:-( Try again...\n");
		}

		/* clean up lists for next round */
		free_dll(head1);
		free_dll(head2);
		free_dll(headR);
		head1 = tail1 = head2 = tail2 = headR = tailR = NULL;

		printf("Want to continue? Press [yY | nN]: ");
		scanf("\n%c", &option);
		while ((ch = getchar()) != '\n' && ch != EOF);
	} while (option == 'y' || option == 'Y');

	return 0;
}

void print_result(Dlist *head, int sign)
{
	if (head == NULL) return; 

	printf("Result = ");
	if (head->data == 0 && head->next == NULL)
	{
		printf("0\n");
		return;
	}

	if (sign < 0)
	{
		printf("-");
	}
	printf("%d", head->data);

	head = head->next;
	while (head != NULL)
	{
		printf("%04d", head->data);
		head = head->next;
	}
	printf("\n");
}

int extract_operator_and_validate_operands(char *buffer, char *operator, int *op1_start, int *op2_start, int *sign1, int *sign2)
{
	int i = 0;
	*sign1 = 1;
	*sign2 = 1; 

	if (buffer[i] == '+' || buffer[i] == '-')
	{
		if (buffer[i] == '-')
		{
			*sign1 = -1;
		}
		i++; // skip 1st char
	}
	int digit_start_idx = i; 
	while (isdigit((unsigned char)buffer[i]))
		i++;

	if (digit_start_idx == i)
	{
		return FAILURE;
	}

	if (buffer[i] != '+' && buffer[i] != '-' && buffer[i] != '*' && buffer[i] != '/')
	{
		return FAILURE;
	}
	*operator = buffer[i];
	*op1_start = digit_start_idx;

	// Split buffer right there
	buffer[i] = '\0';

	// validate operand 2
	i++; // move to next char

	if (buffer[i] == '+' || buffer[i] == '-')
	{
		if (buffer[i] == '-')
		{
			*sign2 = -1;
		}
		i++; // skip 1st char
	}
	digit_start_idx = i;
	while (buffer[i] != '\0' && isdigit((unsigned char)buffer[i]))
		i++;
	if (i == digit_start_idx || buffer[i] != '\0')
	{
		return FAILURE;
	}

	*op2_start = digit_start_idx;

	return SUCCESS;
}

Dlist* createNode(int val)
{
	Dlist *node = (Dlist*)malloc(sizeof(Dlist));
	if (node == NULL)
	{
		printf("ERROR: Heap allocation failed!!!\n");
		return NULL;
	}
	node->prev = NULL;
	node->next = NULL;
	node->data = val;

	return node;
}

int dll_insert_first(Dlist **head, Dlist **tail, int data)
{
	Dlist *newNode = createNode(data);
	if (newNode == NULL)
	{
		return FAILURE;
	}
	// if list is empty
	if (*head == NULL)
	{
		*head = newNode;
		*tail = newNode;
		return SUCCESS;
	}
	newNode->next = *head;
	(*head)->prev = newNode;
	*head = newNode;

	return SUCCESS;
}

int dll_insert_last(Dlist **head, Dlist **tail, int data)
{
	Dlist *newNode = createNode(data);
	if (newNode == NULL)
	{
		return FAILURE;
	}
	// if list is empty
	if (*head == NULL)
	{
		*head = newNode;
		*tail = newNode;
		return SUCCESS;
	}
	newNode->prev = *tail;
	(*tail)->next = newNode;
	*tail = newNode;

	return SUCCESS;
}

void free_dll(Dlist *head)
{
	Dlist *temp;
	while (head != NULL)
	{
		temp = head;
		head = head->next;
		free(temp);
	}
}

int str_to_dll(const char *str, Dlist **head, Dlist **tail, int *sign)
{
	*head = NULL;
	*tail = NULL;

	if (str == NULL)
		return FAILURE;

	// skip leading 0
	int start = 0;
	while (str[start] == '0')
		start++;

	if (str[start] == '\0')
	{
		if (dll_insert_first(head, tail, 0) == FAILURE)
		{
			return FAILURE;
		}
		// zero has positive sign
		*sign = 1;
		return SUCCESS;
	}

	char chunk[5]; // 4 digit chunk	
	// find last index of str
	int len = strlen(str);
	int right = len - 1;

	while (right >= start)
	{
		int i;
		// copy to chunk
		for (i = 3; i >= 0 && right >= start; i--)
		{
			chunk[i] = str[right--];
		}
		i++;
		chunk[4] = '\0';
		if (dll_insert_first(head, tail, atoi(&chunk[i])) == FAILURE)
		{
			return FAILURE;
		}
	}
	return SUCCESS;
}
