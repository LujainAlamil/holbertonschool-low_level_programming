
#include "lists.h"

/**
 * sum_dlistint - returns the sum of all the data in a list
 * @head: pointer to the head of the list
 *
 * Return: sum of all node values
 */
int sum_dlistint(dlistint_t *head)
{
	int sum = 0;
	dlistint_t *current;

	current = head;

	while (current != NULL)
	{
		sum += current->n;
		current = current->next;
	}

	return (sum);
}

