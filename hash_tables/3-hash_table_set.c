
#include "hash_tables.h"
#include <stdlib.h>
#include <string.h>

/**
 * add_node - adds a new node to the hash table
 * @ht: the hash table
 * @key: the key
 * @value: the value
 * @index: the index in the array
 *
 * Return: 1 if successful, 0 otherwise
 */
int add_node(hash_table_t *ht, const char *key, const char *value,
	     unsigned long int index)
{
	hash_node_t *new_node;

	new_node = malloc(sizeof(hash_node_t));
	if (new_node == NULL)
		return (0);

	new_node->key = strdup(key);
	if (new_node->key == NULL)
	{
		free(new_node);
		return (0);
	}

	new_node->value = strdup(value);
	if (new_node->value == NULL)
	{
		free(new_node->key);
		free(new_node);
		return (0);
	}

	new_node->next = ht->array[index];
	ht->array[index] = new_node;

	return (1);
}

/**
 * update_value - updates the value of an existing key
 * @node: the node to update
 * @value: the new value
 *
 * Return: 1 if successful, 0 otherwise
 */
int update_value(hash_node_t *node, const char *value)
{
	char *value_copy;

	value_copy = strdup(value);
	if (value_copy == NULL)
		return (0);

	free(node->value);
	node->value = value_copy;

	return (1);
}

/**
 * hash_table_set - adds or updates an element in the hash table
 * @ht: the hash table
 * @key: the key
 * @value: the value associated with the key
 *
 * Return: 1 if successful, 0 otherwise
 */
int hash_table_set(hash_table_t *ht, const char *key, const char *value)
{
	unsigned long int index;
	hash_node_t *current;

	if (ht == NULL || key == NULL || key[0] == '\0' || value == NULL)
		return (0);

	index = key_index((const unsigned char *)key, ht->size);
	current = ht->array[index];

	while (current != NULL)
	{
		if (strcmp(current->key, key) == 0)
			return (update_value(current, value));

		current = current->next;
	}

	return (add_node(ht, key, value, index));
}

