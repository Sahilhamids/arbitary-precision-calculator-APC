/*******************************************************************************************************************************************************************
*Title			: Division
*Description		: This function performs division of two given large numbers and store the result in the resultant list.
*Prototype		: int division(Dlist **head1, Dlist **tail1, Dlist **head2, Dlist **tail2, Dlist **headR, Dlist **tailR, int sign1, int sign2, int *signR);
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
#include <stdio.h>
#include <stdlib.h>

int division(Dlist **head1, Dlist **tail1, Dlist **head2, Dlist **tail2, Dlist **headR, Dlist **tailR, int sign1, int sign2, int *signR)
{
	/* Definition goes here */
	*headR = NULL;
	*tailR = NULL;

	if (*head1 == NULL || *head2 == NULL)
	{
		return FAILURE;
	}

	// division by zero check
	if ((*head2)->data == 0 && (*head2)->next == NULL)
	{
		printf("ERROR: Division by zero\n");
		return FAILURE; 
	}
	else if ((*head1)->data == 0 && (*head1)->next == NULL)
	{
		*signR = 1;
		if (dll_insert_first(headR, tailR, 0) == FAILURE)
		{
			return FAILURE;
		}
		return SUCCESS;
	}
	
	// compare magnitude
	int cmp = compare_magnitude(*head1, *head2);
	if (cmp < 0)
	{
		*signR = 1;
		if (dll_insert_first(headR, tailR, 0) == FAILURE)
		{
			return FAILURE;
		}
		return SUCCESS;
	}
	else if (cmp == 0)
	{
		*signR = sign1 * sign2;
		if (dll_insert_first(headR, tailR, 1) == FAILURE)
		{
			return FAILURE;
		}
		return SUCCESS;
	}
	
	*signR = sign1 * sign2;

	Dlist *remHead = NULL;
	Dlist *remTail = NULL;
	Dlist *quotHead = NULL;
	Dlist *quotTail = NULL;
	Dlist *curr = *head1;

	while (curr != NULL)
	{
		if (remHead != NULL && remHead->data == 0 && remHead->next == NULL)
		{
			remHead->data = curr->data;
		}
		else
		{
			if (dll_insert_last(&remHead, &remTail, curr->data) == FAILURE)
			{
				free_dll(remHead);
				free_dll(quotHead);
				return FAILURE;
			}
		}

		// remove leading zeroes from remainder
		while (remHead != NULL && remHead->data == 0 && remHead->next != NULL)
		{
			Dlist *temp = remHead;
			remHead = remHead->next;
			remHead->prev = NULL;
			free(temp);
		}

		// compare remainder with divisor
		int c = compare_magnitude(remHead, *head2);
		if (c < 0)
		{
			if (quotHead != NULL)
			{
				// append 0 to quotient
				if (dll_insert_last(&quotHead, &quotTail, 0) == FAILURE)
				{
					free_dll(remHead);
					free_dll(quotHead);
					return FAILURE;
				}
			}
		}
		else
		{
			// binary search for quotient chunk in 1 .. 9999
			int low = 1, high = 9999, q = 0;
			while (low <= high)
			{
				int mid = low + (high - low) / 2;
				Dlist *prodHead = NULL, *prodTail = NULL;

				if (mul_by_int(*tail2, mid, &prodHead, &prodTail) == FAILURE)
				{
					free_dll(remHead);
					free_dll(quotHead);
					return FAILURE;
				}

				int cmp_prod = compare_magnitude(prodHead, remHead);
				free_dll(prodHead);

				if (cmp_prod <= 0)
				{
					q = mid;
					low = mid + 1;
				}
				else
				{
					high = mid - 1;
				}
			}

			// remainder = remainder - (divisor * q)
			Dlist *prodHead = NULL, *prodTail = NULL;
			if (mul_by_int(*tail2, q, &prodHead, &prodTail) == FAILURE)
			{
				free_dll(remHead);
				free_dll(quotHead);
				return FAILURE;
			}

			Dlist *newRemHead = NULL, *newRemTail = NULL;
			if (sub_magnitude(remTail, prodTail, &newRemHead, &newRemTail) == FAILURE)
			{
				free_dll(prodHead);
				free_dll(remHead);
				free_dll(quotHead);
				return FAILURE;
			}

			free_dll(prodHead);
			free_dll(remHead);
			remHead = newRemHead;
			remTail = newRemTail;

			if (dll_insert_last(&quotHead, &quotTail, q) == FAILURE)
			{
				free_dll(remHead);
				free_dll(quotHead);
				return FAILURE;
			}
		}
		curr = curr->next;
	}

	free_dll(remHead);

	// if quotient is still empty
	if (quotHead == NULL)
	{
		if (dll_insert_first(&quotHead, &quotTail, 0) == FAILURE)
		{
			return FAILURE;
		}
		*signR = 1;
	}

	*headR = quotHead;
	*tailR = quotTail;

	return SUCCESS;
}

int mul_by_int(Dlist *tail, int num, Dlist **outHead, Dlist **outTail)
{
	*outHead = NULL;
	*outTail = NULL;
	int carry = 0;
	Dlist *p = tail;

	while (p != NULL)
	{
		long long prod = (long long)p->data * num + carry;
		if (dll_insert_first(outHead, outTail, (int)(prod % 10000)) == FAILURE)
		{
			return FAILURE;
		}
		carry = (int)(prod / 10000);
		p = p->prev;
	}
	if (carry > 0)
	{
		if (dll_insert_first(outHead, outTail, carry) == FAILURE)
		{
			return FAILURE;
		}
	}
	return SUCCESS;
}
