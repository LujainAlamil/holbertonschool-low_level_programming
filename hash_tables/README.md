
# Hash Tables

This project is part of the Holberton School Low-Level Programming curriculum.

## Description

This project introduces hash tables, a data structure used to store and retrieve data using key-value pairs.

It covers the creation and manipulation of hash tables, hash functions, and collision handling.

## Data Structure

The hash table uses an array of pointers to linked-list nodes.

Each node contains:
- `key`: the key used to identify the data.
- `value`: the value associated with the key.
- `next`: a pointer to the next node.

## Requirements

- Ubuntu 20.04 LTS
- GCC
- Betty coding style
- Compilation with `-Wall -Werror -Wextra -pedantic -std=gnu89`

## Files

| File | Description |
|---|---|
| `hash_tables.h` | Header file containing structures and function prototypes |
| `0-hash_table_create.c` | Creates a hash table |

## Compilation

Example:

```bash
gcc -Wall -Werror -Wextra -pedantic -std=gnu89 0-main.c 0-hash_table_create.c -o a
```

## Author

Lujain Alamil

