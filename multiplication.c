/*******************************************************************************************************************************************************************
*Title			: Multiplication
*Description		: This function performs multiplication of two given large numbers and store the result in the resultant list.
*Prototype		: int multiplication(Dlist **head1, Dlist **tail1, Dlist **head2, Dlist **tail2, Dlist **headR, Dlist **tailR, int sign1, int sign2, int *signR);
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

int multiplication(Dlist **head1, Dlist **tail1, Dlist **head2, Dlist **tail2, Dlist **headR, Dlist **tailR, int sign1, int sign2, int *signR)
{
	/* Definition goes here */
	*headR = NULL;
	*tailR = NULL;

	if (*head1 == NULL || *head2 == NULL)
	{
		return FAILURE;
	}

	// check if either operand is 0
	if (((*head1)->data == 0 && (*head1)->next == NULL) || ((*head2)->data == 0 && (*head2)->next == NULL))
	{
		*signR = 1;
		if (dll_insert_first(headR, tailR, 0) == FAILURE)
		{
			return FAILURE;
		}
		return SUCCESS;
	}

	*signR = sign1 * sign2;
	Dlist *p1;
	Dlist *p2 = *tail2;
	int shift = 0;

	Dlist *resHead = NULL, *resTail = NULL;
	if (dll_insert_first(&resHead, &resTail, 0) == FAILURE)
	{
		return FAILURE;
	}

	// loop p2 digits
	while (p2 != NULL)
	{
		// skip zeroes
		if (p2->data == 0)
		{
			shift++;
			p2 = p2->prev;
			continue;
		}
		
		Dlist *partHead = NULL, *partTail = NULL;
		int carry = 0;
		p1 = *tail1;

		// multiply p1 with current chunk of p2
		while (p1 != NULL)
		{
			long long prod = (long long)p1->data * p2->data + carry;
			if (dll_insert_first(&partHead, &partTail, (int)(prod % 10000)) == FAILURE)
			{
				free_dll(resHead);
				free_dll(partHead);
				return FAILURE;
			}
			p1 = p1->prev;
			carry = (int)(prod / 10000);
		}

		if (carry > 0)
		{
			if (dll_insert_first(&partHead, &partTail, carry) == FAILURE)
			{
				free_dll(resHead);
				free_dll(partHead);
				return FAILURE;
			}
		}

		// pad with zeroes according to position
		for (int k = 0; k < shift; k++)
		{
			if (dll_insert_last(&partHead, &partTail, 0) == FAILURE)
			{
				free_dll(resHead);
				free_dll(partHead);
				return FAILURE;
			}
		}

		Dlist *newHead = NULL, *newTail = NULL;
		if (add_magnitude(resTail, partTail, &newHead, &newTail) == FAILURE)
		{
			free_dll(resHead);
			free_dll(partHead);
			return FAILURE;
		}

		free_dll(resHead);
		free_dll(partHead);

		resHead = newHead;
		resTail = newTail;

		shift++;
		p2 = p2->prev;
	}

	// strip leading zeroes if any
	while (resHead != NULL && resHead->data == 0 && resHead->next != NULL)
	{
		Dlist *temp = resHead;
		resHead = resHead->next;
		resHead->prev = NULL;
		free(temp);
	}

	*headR = resHead;
	*tailR = resTail;

	if (*headR != NULL && (*headR)->data == 0 && (*headR)->next == NULL)
	{
		*signR = 1;
	}

	return SUCCESS;
}
