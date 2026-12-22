/*******************************************************************************************************************************************************************
*Title			: Addition
*Description		: This function performs addition of two given large numbers and store the result in the resultant list.
*Prototype		: int addition(Dlist **head1, Dlist **tail1, Dlist **head2, Dlist **tail2, Dlist **headR, Dlist **tailR, int sign1, int sign2, int *signR);
*Input Parameters	: head1: Pointer to the first node of the first double linked list.
			: tail1: Pointer to the last node of the first double linked list.
			: head2: Pointer to the first node of the second double linked list.
			: tail2: Pointer to the last node of the second double linked list.
			: headR: Pointer to the first node of the resultant double linked list.
			: tailR: Pointer to the last node of the resultant double linked list.
			: sign1: Sign of first number.
			: sign2: Sign of second number.
			: signR: Pointer to store resultant sign.
*Output			: Status (SUCCESS / FAILURE)
*******************************************************************************************************************************************************************/
#include "apc.h"

int add_magnitude(Dlist *tail1, Dlist *tail2, Dlist **headR, Dlist **tailR)
{
	*headR = NULL;
	*tailR = NULL;
	int carry = 0;
	Dlist *p1 = tail1;
	Dlist *p2 = tail2;

	while (p1 != NULL || p2 != NULL || carry != 0)
	{
		int d1 = (p1 != NULL) ? p1->data : 0;
		int d2 = (p2 != NULL) ? p2->data : 0;
		int sum = d1 + d2 + carry;
		
		if (dll_insert_first(headR, tailR, sum % 10000) == FAILURE)
		{
			return FAILURE;
		}
		carry = sum / 10000;
		
		if (p1 != NULL) p1 = p1->prev;
		if (p2 != NULL) p2 = p2->prev;
	}

	if (*headR == NULL)
	{
		return dll_insert_first(headR, tailR, 0);
	}

	return SUCCESS;
}

int addition(Dlist **head1, Dlist **tail1, Dlist **head2, Dlist **tail2, Dlist **headR, Dlist **tailR, int sign1, int sign2, int *signR)
{
	/* Definition goes here */
	if (sign1 == sign2)
	{
		*signR = sign1;
		if (add_magnitude(*tail1, *tail2, headR, tailR) == FAILURE)
		{
			return FAILURE;
		}
	}
	else 
	{
		int cmp = compare_magnitude(*head1, *head2);
		if (cmp == 0)
		{
			*headR = NULL;
			*tailR = NULL;
			// result is 0
			dll_insert_first(headR, tailR, 0);
			*signR = 1;
		}
		else if (cmp > 0)
		{
			*signR = sign1;
			if (sub_magnitude(*tail1, *tail2, headR, tailR) == FAILURE)
			{
				return FAILURE;
			}
		}
		else
		{
			*signR = sign2;
			// operand 2 is larger in magnitude
			if (sub_magnitude(*tail2, *tail1, headR, tailR) == FAILURE)
			{
				return FAILURE;
			}
		}
	}

	if (*headR != NULL && (*headR)->data == 0 && (*headR)->next == NULL)
	{
		*signR = 1;
	}
	return SUCCESS;
}
