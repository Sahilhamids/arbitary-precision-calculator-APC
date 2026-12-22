/*******************************************************************************************************************************************************************
*Title			: Subtraction
*Description		: This function performs subtraction of two given large numbers and store the result in the resultant list.
*Prototype		: int subtraction(Dlist **head1, Dlist **tail1, Dlist **head2, Dlist **tail2, Dlist **headR, Dlist **tailR, int sign1, int sign2, int *signR);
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
#include <stdlib.h>

int subtraction(Dlist **head1, Dlist **tail1, Dlist **head2, Dlist **tail2, Dlist **headR, Dlist **tailR, int sign1, int sign2, int *signR)
{
	/* Definition goes here */
	if (sign1 == sign2)
	{
		int cmp = compare_magnitude(*head1, *head2);
		if (cmp == 0)
		{
			*headR = NULL;
			*tailR = NULL;
			// numbers are equal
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
			*signR = -sign2;
			if (sub_magnitude(*tail2, *tail1, headR, tailR) == FAILURE)
			{
				return FAILURE;
			}
		}
	}
	else
	{
		// different signs: a - (-b) = a + b, or -a - b = -(a + b)
		if (add_magnitude(*tail1, *tail2, headR, tailR) == FAILURE)
		{
			return FAILURE;
		}
		*signR = sign1;
	}

	if (*headR != NULL && (*headR)->data == 0 && (*headR)->next == NULL)
	{
		*signR = 1;
	}
	return SUCCESS;
}

int sub_magnitude(Dlist *tail1, Dlist *tail2, Dlist **headR, Dlist **tailR)
{
	*headR = NULL;
	*tailR = NULL;
	int borrow = 0;
	Dlist *p1 = tail1;
	Dlist *p2 = tail2;

	while (p1 != NULL)
	{
		int d1 = p1->data;
		int d2 = (p2 != NULL) ? p2->data : 0;
		int sub = d1 - d2 - borrow;

		if (sub < 0)
		{
			sub += 10000;
			borrow = 1;
		}
		else
		{
			borrow = 0;
		}

		if (dll_insert_first(headR, tailR, sub) == FAILURE)
		{
			return FAILURE;
		}

		p1 = p1->prev;
		if (p2 != NULL)
		{
			p2 = p2->prev;
		}
	}

	// remove leading zeroes if any, keep at least one node
	while (*headR != NULL && (*headR)->data == 0 && (*headR)->next != NULL)
	{
		Dlist *temp = *headR;
		*headR = (*headR)->next;
		(*headR)->prev = NULL;
		free(temp);
	}

	return SUCCESS;
}

int compare_magnitude(Dlist *head1, Dlist *head2)
{
	if (head1 == NULL && head2 == NULL)
	{
		return 0;
	}
	if (head1 == NULL)
	{
		return -1;
	}
	if (head2 == NULL)
	{
		return 1;
	}

	Dlist *p1 = head1;
	Dlist *p2 = head2;

	int len1 = 0, len2 = 0;
	while (p1 != NULL)
	{
		len1++;
		p1 = p1->next;
	}
	while (p2 != NULL)
	{
		len2++;
		p2 = p2->next;
	}

	if (len1 > len2)
	{
		return 1;
	}
	else if (len1 < len2)
	{
		return -1;
	}

	// len1 == len2, compare chunk by chunk from head
	p1 = head1;
	p2 = head2;
	while (p1 != NULL)
	{
		if (p1->data != p2->data)
		{
			return (p1->data > p2->data) ? 1 : -1;
		}
		p1 = p1->next;
		p2 = p2->next;
	}

	return 0; // equal
}
