
#include "hash_tables.h"
#include <stdio.h>

/**
 * print_list - prints the nodes of a linked list
 * @head: the first node
 * @printed: indicates if an element was already printed
 */
static void print_list(const hash_node_t *head, int *printed)
{
	const hash_node_t *current = head;

	while (current != NULL)
	{
		if (*printed)
			printf(", ");

		printf("'%s': '%s'", current->key, current->value);
		*printed = 1;
		current = current->next;
	}
}

/**
 * hash_table_print - prints a hash table
 * @ht: the hash table
 */
void hash_table_print(const hash_table_t *ht)
{
	unsigned long int i;
	int printed = 0;

	if (ht == NULL)
		return;

	printf("{");

	for (i = 0; i < ht->size; i++)
		print_list(ht->array[i], &printed);

	printf("}\n");
}

