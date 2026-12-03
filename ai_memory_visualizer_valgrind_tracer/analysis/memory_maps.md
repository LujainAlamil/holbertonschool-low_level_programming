# Memory Maps Analysis

## Introduction

This analysis examines three C programs to understand stack memory, heap allocation, pointer aliasing, memory ownership, and object lifetimes.

## 1. Stack Example

The `stack_example.c` program demonstrates recursion using `walk_stack()`.

Calling `walk_stack(0, 3)` creates four active stack frames:

```text
STACK
+----------------------+
| depth = 3, marker=30 |
+----------------------+
| depth = 2, marker=20 |
+----------------------+
| depth = 1, marker=10 |
+----------------------+
| depth = 0, marker=0  |
+----------------------+
```

Each invocation has independent local variables. The `dump_frame()` function creates additional temporary stack frames.

Inside `dump_frame()`, `p_local = &local_int` means the pointer stores the address of a local integer, not a separate copy.

When a function returns, its local variables cease to exist. Recursive calls return in reverse order, from depth 3 to depth 0.

**Conclusion:** Stack memory is associated with function execution and local variable lifetimes.

## 2. Heap Example

The `heap_example.c` program creates two `Person` objects: Alice and Bob.

Each object requires two separate heap allocations:
- Memory for the structure.
- Memory for its dynamically allocated name.

```text
STACK                 HEAP
alice --------------> Person Alice
                       |
                       +------> "Alice"

bob ----------------> Person Bob
                       |
                       +------> "Bob"
```

Bob is correctly freed:

```c
free(bob->name);
free(bob);
```

However, `person_free_partial(alice)` only frees Alice's structure, not her name.

This causes a **memory leak** because the name allocation remains allocated without an accessible pointer.

The correct cleanup order is:

```c
free(p->name);
free(p);
```

**Conclusion:** Freeing a structure does not automatically free dynamically allocated memory referenced by its members.

## 3. Aliasing Example

The `aliasing_example.c` program allocates an integer array:

```text
[0, 11, 22, 33, 44]
```

Then executes:

```c
b = a;
```

Both pointers now refer to the same heap allocation.

```text
STACK
a --------+
          |
b --------+
          |
          v
HEAP
[0, 11, 22, 33, 44]
```

After:

```c
free(a);
```

The allocation is released, but `b` still contains the old address.

Therefore, accessing `b[2]` or writing to `b[3]` causes **use-after-free**, which is undefined behavior.

**Conclusion:** Freeing memory through one pointer invalidates all aliases to that allocation.

## 4. AI Critical Review

Two important inaccuracies were identified and corrected:

1. **Stack:** `dump_frame()` does not remain active during deeper recursive calls. It returns before the next recursive call begins.
2. **Aliasing:** Assigning `b = a` does not create another array. Both pointers refer to the same allocation.

The corrections were verified by examining function calls, pointer assignments, and memory deallocation in the source code.

## 5. Final Conclusion

| Program | Main Concept |
|---|---|
| stack_example.c | Stack frames and recursion |
| heap_example.c | Heap allocation and memory leaks |
| aliasing_example.c | Pointer aliasing and use-after-free |

Understanding memory ownership, pointer relationships, and object lifetimes helps identify memory errors through code analysis.
