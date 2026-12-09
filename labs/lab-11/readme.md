# Lab 11: Hash tables with separate chaining

A hash table finds a key without searching for it. A **hash function** turns
the key into a number, and `number % m` picks one of the $m$ slots of an
array. Two keys can land in the same slot: that is a **collision**. With
**separate chaining**, each slot holds a linked list, its **chain**, of all
the keys that landed there.

Today you build one. You write three hash functions, then a `HashSet` class
on top of `std::vector` and `std::list`, one method at a time. At the end you
measure the chains, and find out when the choice of $m$ matters: a prime, or
a power of 2.

> [!CAUTION]
> Turn off AI autocomplete for this lab. How to switch it off,
> in VS Code and in other editors:
> [Turn off AI autocomplete](../lab-01/setup.md#turn-off-ai-autocomplete).

**What you write.** You work in `starter/` and write three files there:
`hashset.h`, `hashset.cpp` and `test_hashset.cpp`, and you answer the
questions in `answers.md`. Do not change the other files. They are tools for
you:

- `check.h`: a small test harness, the same as in Lab 10
- `stats.cpp`: measures the chains of your `HashSet` (Task 7)
- `words.txt`: 16,000 English words, used by `stats.cpp`

**How you work.** Task 1 is on paper. Tasks 2 to 6 each add a little to
`hashset.h` and `hashset.cpp`, and a test to `test_hashset.cpp`. Every one of
them ends the same way. Compile and run the tests:

```bash
$ cd starter
$ g++ -std=c++17 -Wall -Wextra -g hashset.cpp test_hashset.cpp -o test_hashset
$ ./test_hashset
```

A failing check prints its line number. Do not start the next task until you
see `ALL TESTS PASSED`.

## Task 1: On paper, a table with m = 8 and m = 7

You need paper and a pencil for this task, and the demo
`demos/hash-chaining.html` to check your work. The
[demos page](../../demos/readme.md) explains how to open it.

### Idea

In this task the keys are integers, and the hash function is the key
itself: $h(k) = k$. The slot of key $k$ is

$$\text{index}(k) = k \bmod m$$

To insert a key, compute its slot and put the key at the **front** of that
slot's chain. Here is a table with $m = 5$ after inserting `7 12 3`. Both 7
and 12 land in slot 2, and 12 went in last, so it is in front:

```mermaid
flowchart LR
    s0["[0]"]
    s1["[1]"]
    s2["[2]"] --> a["12"] --> b["7"]
    s3["[3]"] --> c["3"]
    s4["[4]"]
    style s0 fill:none,stroke:none
    style s1 fill:none,stroke:none
    style s2 fill:none,stroke:none
    style s3 fill:none,stroke:none
    style s4 fill:none,stroke:none
```

The **load factor** is the number of keys per slot, on average:

$$\alpha = \frac{n}{m}$$

Above, $\alpha = 3 / 5 = 0.6$. It is only an average: slot 2 holds 2 keys,
and three slots hold none.

### Do it

Insert these 8 keys, in this order, into an empty table:

```text
4 12 20 28 36 44 52 60
```

1. Draw the table for $m = 8$.
2. Draw the table for $m = 7$.

For each table, write down $\alpha$, the longest chain, and the number of
empty slots.

Now write each key in binary. The first two are done:

| key | binary | `key % 8` |
|---|---|---|
| 4 | `000100` | 4 |
| 12 | `001100` | 4 |
| 20 | | |
| 28 | | |
| ... | | |

Look at the last three bits of each key, and at `key % 8`. What do you see?
Keep the table on your paper: you do not hand it in.

### Check

Open `demos/hash-chaining.html`. Set **Keys and hash** to *integers,
h(k) = k* and **m** to 8, and leave **Resize** off. Paste the 8 keys into
**Sequence** and click **Insert all**. Compare the table with your drawing,
then do the same with m = 7. Fix your drawing if it differs, then answer
**Q1**.

Task 6 also adds tests that build both tables and check your counts.

## Task 2: Three hash functions

### Idea

A hash function turns a key into a `size_t`, its **hash value**. It must be
**deterministic**: the same key always gives the same value. A good one also
**spreads** different keys evenly over the values.

Use `size_t` instead of `int`. `size_t` is unsigned: when it overflows, it
wraps around, and that is well
defined. An `int` that overflows is undefined behavior, and `%` of a
negative `int` can be negative.

You write three hash functions for strings.

- **`sum_hash`: a bad hash.** Add up the characters. It uses every character, but not their order: `"listen"` and `"silent"` get the same value. You write it to see, in Task 7, what a bad hash does to a table.

- **`string_hash`: the $31x + y$ rule.** Read the string as a number in base 31. The idea is to calculate the value of a polynomial: $$h=\sum_{i=0}^{n-1} c_i \cdot 31^i$$ For example, `"csc"` (`c` is 99, `s` is 115) is $99 \cdot 31^2 + 115 \cdot 31^1 + 99 \cdot 31^0$. This polynomial can be evaluated efficiently with Horner's rule, which rewrites it as $h = ((99 \cdot 31 + 115) \cdot 31 + 99)$. The algorithm starts with $h = 0$, and for each character $c$ of the string, **from left to right**, it multiplies $h$ by 31 and adds $c$. The final value is the hash. For `"csc"`: $$h = (99 \cdot 31 + 115) \cdot 31 + 99 = 98{,}803$$ Every character changes the value, and so does its **position**: `"ab"` and `"ba"` get different values. Cast each character to `unsigned char` before you use it, so that a `char` with a negative value does not sneak in.

- **`hex_hash`: a number written in hex.** Some keys are numbers. In Task 7, the keys are memory addresses written in hexadecimal (base 16), such as `"0x7f30a0"`. After the `"0x"`, each character is a digit: `0` to `9` are 0 to 9, and `a` to `f` are 10 to 15. To turn the string into its number, use the same rule with 16 in place of 31, and the digit's value in place of the character: $$h = 16 \cdot h + \text{digit}$$ So `hex_hash("0xff")` is $15 \cdot 16 + 15 = 255$, the number itself.

### Declare

Create `hashset.h`:

```cpp
#ifndef HASHSET_H
#define HASHSET_H

#include <cstddef>
#include <list>
#include <string>
#include <vector>

// Task 2: three hash functions.
size_t sum_hash(const std::string& key);
size_t string_hash(const std::string& key);
size_t hex_hash(const std::string& key);

#endif
```

### Implement

Create `hashset.cpp`. The first function is done for you. It shows the
loop and the cast:

```cpp
#include "hashset.h"

// ------------------------------- Task 2 ------------------------------------

size_t string_hash(const std::string& key) {
    size_t h = 0;
    for (char c : key)
        h = h * 31 + static_cast<unsigned char>(c);
    return h;
}

size_t sum_hash(const std::string& key) {
    // TODO 1: h = 0
    // TODO 2: for each character c of key: add c to h,
    //         cast to unsigned char as in string_hash
    // TODO 3: return h
}

size_t hex_hash(const std::string& key) {
    // TODO 1: h = 0
    // TODO 2: for i = 2; i < key.size(); ++i (start at 2 to skip the "0x"):
    //         c = key[i]
    //         if c is between '0' and '9', digit = c - '0'
    //         otherwise, digit = c - 'a' + 10
    //         h = h * 16 + digit
    // TODO 3: return h
}
```

### Test

Create `test_hashset.cpp`. `PAPER_KEYS` holds the keys of Task 1, written in
hex: `0x4` is 4, `0xc` is 12, `0x14` is 20, and so on. With `hex_hash`, they
become the numbers of Task 1 again. The includes at the top are all you need
for the whole lab.

```cpp
#include <string>
#include <vector>

#include "check.h"
#include "hashset.h"

// The keys of Task 1, 4 12 20 28 36 44 52 60, written in hex.
static const std::vector<std::string> PAPER_KEYS = {
    "0x4", "0xc", "0x14", "0x1c", "0x24", "0x2c", "0x34", "0x3c"
};

static void test_hash_functions() {
    section("task 2: hash functions");
    CHECK(string_hash("") == 0);
    CHECK(string_hash("a") == 97);
    CHECK(string_hash("csc") == 98803); // 99 * 31^2 + 115 * 31 + 99
    CHECK(string_hash("ab") == 3105);
    CHECK(string_hash("ba") == 3135); // the order of the characters matters

    CHECK(sum_hash("") == 0);
    CHECK(sum_hash("ab") == 195);
    CHECK(sum_hash("ba") == 195); // the order does not
    CHECK(sum_hash("listen") == sum_hash("silent"));

    CHECK(hex_hash("0x0") == 0);
    CHECK(hex_hash("0x10") == 16);
    CHECK(hex_hash("0xff") == 255);
    CHECK(hex_hash("0x7f30a0") == 8335520);
    for (size_t i = 0; i < PAPER_KEYS.size(); ++i)
        CHECK(hex_hash(PAPER_KEYS[i]) == 4 + 8 * i);
}

int main() {
    std::cout << "running tests\n";
    test_hash_functions();
    return summary();
}
```

Compile and run until you see `ALL TESTS PASSED`. Then answer **Q2**.

## Task 3: The table

### Idea

The table is a `std::vector` of $m$ chains, and each chain is a
`std::list<std::string>`, the doubly linked list of the standard library.
`m_table[i]` is the chain of slot `i`. `m_table.size()` is $m$. Each list
manages its own nodes, so the class needs no destructor.

Here is the table of Task 1 with $m = 7$, after inserting `4 12 20 28`:

```mermaid
flowchart LR
    s0["m_table[0]"] --> a["28"]
    s1["m_table[1]"]
    s2["m_table[2]"]
    s3["m_table[3]"]
    s4["m_table[4]"] --> b["4"]
    s5["m_table[5]"] --> c["12"]
    s6["m_table[6]"] --> d["20"]
    style s0 fill:none,stroke:none
    style s1 fill:none,stroke:none
    style s2 fill:none,stroke:none
    style s3 fill:none,stroke:none
    style s4 fill:none,stroke:none
    style s5 fill:none,stroke:none
    style s6 fill:none,stroke:none
```

The class has three members:

- `m_table`: the chains
- `m_size`: $n$, the number of keys in the whole table
- `m_hash`: the hash function the table uses

**A function as a member.** A function has an address in memory, like a
variable. A variable of type `HashFn` holds the address of any function that
takes a `const std::string&` and returns a `size_t`. Pass a function by its
name, with no parentheses, and call it through the variable like a normal
function:

```cpp
HashFn f = hex_hash; // no (): the function itself, not a call
size_t v = f("0xff"); // calls hex_hash: v is 255
```

So one class can use any of your three hash functions. `string_hash` is the
default.

`index(key)` is the only place where the hash function is used: it returns
the slot of `key`. Every method that needs the slot of a key calls `index`.

In the code, a slot is called a **bucket**: `bucket_count()` is $m$, and
`empty_buckets()` counts the empty slots. The two words mean the same thing.

### Declare

Add to `hashset.h`, after the three hash functions, before `#endif`:

```cpp
// Task 3: the address of a hash function.
using HashFn = size_t (*)(const std::string&);

// Task 3: a set of strings, with separate chaining.
class HashSet {
    private:
        std::vector<std::list<std::string>> m_table; // m_table.size() is m
        size_t m_size; // n, the number of keys
        HashFn m_hash;

    public:
        HashSet(size_t m, HashFn hash = string_hash);

        size_t index(const std::string& key) const;
        size_t size() const;
        size_t bucket_count() const;
        double load_factor() const;
};
```

### Implement

Add to `hashset.cpp`. `m_table(m)` makes a vector of `m` empty lists:

```cpp
// ------------------------------- Task 3 ------------------------------------

HashSet::HashSet(size_t m, HashFn hash) : m_table(m), m_size(0), m_hash(hash) {}

size_t HashSet::index(const std::string& key) const {
    // TODO: return the hash of key (call m_hash) modulo m
}

size_t HashSet::size() const {
    // TODO: return n
}

size_t HashSet::bucket_count() const {
    // TODO: return m
}

double HashSet::load_factor() const {
    // TODO: return n / m as a double.
    //       Cast m_size to double first: size_t / size_t drops the fraction.
}
```

### Test

Add this function to `test_hashset.cpp`, above `main`, and call it from
`main` after `test_hash_functions()`:

```cpp
static void test_empty_table() {
    section("task 3: an empty table");
    HashSet s(7);
    CHECK(s.size() == 0);
    CHECK(s.bucket_count() == 7);
    CHECK(s.load_factor() == 0.0);
    CHECK(s.index("csc") == 98803 % 7); // the default hash is string_hash

    HashSet h(8, hex_hash);
    CHECK(h.bucket_count() == 8);
    CHECK(h.index("0x10") == 0);
    CHECK(h.index("0x4") == 4);
    CHECK(h.index("0x7f30a0") == 0);

    HashSet p(7, hex_hash);
    CHECK(p.index("0x4") == 4);
    CHECK(p.index("0x7f30a0") == 4); // 8335520 % 7
}
```

Compile and run until you see `ALL TESTS PASSED`. Then answer **Q3**.

## Task 4: Insert and search

### Idea

**Search.** Compute the slot of the key, then walk its chain and compare
each key. Only that one chain is touched, never the rest of the table. If
the chains are short, search is fast.

**Insert.** A set holds each key once. So insert first searches: if the key
is already there, it returns `false` and changes nothing. Otherwise it puts
the key at the **front** of its chain, in $O(1)$, adds one to $n$, and
returns `true`.

```mermaid
flowchart LR
    s["m_table[4]"] --> n["new key"] --> a["60"] --> b["52"] --> c["..."]
    style s fill:none,stroke:none
    style c fill:none,stroke:none
```

To walk a chain, take a **reference** to it, so you do not copy the whole
list. In a `const` method, the reference must be `const` too:

```cpp
const std::list<std::string>& chain = m_table[index(key)];
for (const std::string& k : chain) {
    // k is each key of the chain, front to back
}
```

### Declare

Add to the `public:` part of `class HashSet` in `hashset.h`:

```cpp
        // Task 4
        bool search(const std::string& key) const;
        bool insert(const std::string& key);
```

### Implement

Add to `hashset.cpp`:

```cpp
// ------------------------------- Task 4 ------------------------------------

bool HashSet::search(const std::string& key) const {
    // TODO 1: chain = a const reference to the chain of key's slot
    // TODO 2: for each k in chain: if k == key, return true
    // TODO 3: return false
}

bool HashSet::insert(const std::string& key) {
    // TODO 1: if search(key) is true, return false
    // TODO 2: push key to the front of its chain (push_front)
    // TODO 3: add 1 to m_size, and return true
}
```

### Test

Add this function, and call it from `main`. The last part inserts the 8 keys
of Task 1 into a table with $m = 8$: they all land in one chain, and every
one of them must still be found.

```cpp
static void test_insert_search() {
    section("task 4: insert and search");
    HashSet s(7);
    CHECK(!s.search("csc"));
    CHECK(s.insert("csc"));
    CHECK(s.insert("212"));
    CHECK(s.insert("example"));
    CHECK(s.size() == 3);
    CHECK(s.search("csc"));
    CHECK(s.search("212"));
    CHECK(s.search("example"));
    CHECK(!s.search("cs"));
    CHECK(!s.search("CSC"));
    CHECK(s.load_factor() > 0.428 && s.load_factor() < 0.429); // 3 / 7

    CHECK(!s.insert("csc")); // already there
    CHECK(s.size() == 3);

    // All eight keys of Task 1 land in bucket 4 when m = 8.
    HashSet h(8, hex_hash);
    for (const std::string& k : PAPER_KEYS)
        CHECK(h.insert(k));
    CHECK(h.size() == 8);
    for (const std::string& k : PAPER_KEYS)
        CHECK(h.search(k));
    CHECK(!h.search("0x44"));
    CHECK(!h.insert("0x2c"));
    CHECK(h.size() == 8);
}
```

Compile and run until you see `ALL TESTS PASSED`.

### Break it on purpose

In `insert`, comment out the `if (search(key)) return false;` you wrote. Compile and run the tests, and
note which checks fail. Put the line back, and check that all the tests pass
again. Then answer **Q4**.

## Task 5: Remove

### Idea

Find the key in its chain, and unlink its node. To unlink a node,
`std::list` needs to know **where** the node is. An **iterator** is that
place: like a pointer to a node, it moves with `++it`, and `*it` is the key
in the node. `chain.erase(it)` unlinks that node and frees it, in $O(1)$.

```mermaid
flowchart LR
    s["m_table[4]"] --> a["60"] --> b["52"] --> c["44"] --> d["..."]
    it["it"] -.-> b
    style s fill:none,stroke:none
    style d fill:none,stroke:none
    style it fill:none,stroke:none
```

After `erase(it)`, `it` points to a node that is gone. Do not use it again:
return right away.

This time the method changes the chain, so the reference to it is not
`const`.

### Declare

Add to the `public:` part of `class HashSet`:

```cpp
        // Task 5
        bool remove(const std::string& key);
```

### Implement

Add to `hashset.cpp`:

```cpp
// ------------------------------- Task 5 ------------------------------------

bool HashSet::remove(const std::string& key) {
    std::list<std::string>& chain = m_table[index(key)];
    for (auto it = chain.begin(); it != chain.end(); ++it) {
        // TODO: if *it is key:
        //           erase it from chain, subtract 1 from m_size,
        //           and return true
    }
    // TODO: return false (the key was not there)
}
```

### Test

Add this function, and call it from `main`. It removes keys from the middle,
the front and the back of one chain.

```cpp
static void test_remove() {
    section("task 5: remove");
    HashSet h(8, hex_hash);
    for (const std::string& k : PAPER_KEYS)
        h.insert(k);

    CHECK(h.remove("0x24")); // from the middle of the chain
    CHECK(!h.search("0x24"));
    CHECK(h.size() == 7);
    CHECK(!h.remove("0x24")); // not there any more
    CHECK(h.size() == 7);

    CHECK(h.remove("0x3c")); // the front of the chain
    CHECK(h.remove("0x4")); // the back of the chain
    CHECK(h.size() == 5);
    CHECK(h.search("0xc"));
    CHECK(h.search("0x34"));

    CHECK(!h.remove("0x5")); // never inserted
    CHECK(h.insert("0x24")); // a removed key can come back
    CHECK(h.search("0x24"));
    CHECK(h.size() == 6);
}
```

Compile and run until you see `ALL TESTS PASSED`. Then answer **Q5**.

## Task 6: Measuring the chains

### Idea

Search, insert and remove all walk one chain. So the cost of every
operation is the length of a chain, and $\alpha$ tells you only the
**average** length. Two tables with the same $\alpha$ can be very
different, as you saw in Task 1. You add three methods that look at the
chains:

- `chain_length(i)`: the number of keys in slot `i`
- `longest_chain()`: the longest chain of the table. It is the worst search.
- `empty_buckets()`: the number of slots with no key. Many empty slots mean
  the keys are piled up in the others.

### Declare

Add to the `public:` part of `class HashSet`:

```cpp
        // Task 6
        size_t chain_length(size_t i) const;
        size_t longest_chain() const;
        size_t empty_buckets() const;
```

### Implement

Add to `hashset.cpp`. A `std::list` knows its own length: `size()`, in
$O(1)$.

```cpp
// ------------------------------- Task 6 ------------------------------------

size_t HashSet::chain_length(size_t i) const {
    // TODO: return the size of chain i
}

size_t HashSet::longest_chain() const {
    // TODO 1: longest = 0
    // TODO 2: for each slot i: if chain_length(i) > longest,
    //         longest = chain_length(i)
    // TODO 3: return longest
}

size_t HashSet::empty_buckets() const {
    // TODO: count the slots i with chain_length(i) == 0, and return the count
}
```

### Test

Add this function, and call it from `main`. It builds the two tables of
Task 1. Compare the checks with what you drew.

```cpp
static void test_chains() {
    section("task 6: measuring the chains");
    HashSet eight(8, hex_hash);
    HashSet seven(7, hex_hash);
    for (const std::string& k : PAPER_KEYS) {
        eight.insert(k);
        seven.insert(k);
    }

    CHECK(eight.chain_length(4) == 8);
    CHECK(eight.chain_length(0) == 0);
    CHECK(eight.longest_chain() == 8);
    CHECK(eight.empty_buckets() == 7);

    CHECK(seven.chain_length(4) == 2);
    CHECK(seven.chain_length(0) == 1);
    CHECK(seven.longest_chain() == 2);
    CHECK(seven.empty_buckets() == 0);

    HashSet none(5);
    CHECK(none.longest_chain() == 0);
    CHECK(none.empty_buckets() == 5);
}
```

Compile and run until you see `ALL TESTS PASSED`. Then answer **Q6**.

## Task 7: Prime m or power of 2?

### Idea

There are two common choices for $m$:

- **$m$ a power of 2**, such as $2^{14} = 16{,}384$. It is fast:
  `h % m` is the same as `h & (m - 1)`, one AND. But it keeps only the
  **low bits** of $h$: with $m = 2^{14}$, the last 14 bits. The other bits
  are thrown away.
- **$m$ prime**, such as 16,381. Every bit of $h$ changes `h % m`, and a
  pattern in the keys (all multiples of 16, say) does not line up with $m$.

`stats.cpp` puts two sets of 16,000 keys into your `HashSet`, with different
hash functions and different $m$:

- **words**: the English words in `words.txt`
- **addresses**: memory addresses, such as `"0x7f3000f71180"`. Memory blocks
  start at multiples of 16, so in binary every address ends in `0000`, and
  in hex it ends in `0`.

Each row is one table. `m` is one of three sizes: 16,381 (prime), 16,000 (a
round number, $2^7 \cdot 125$), and 16,384 ($2^{14}$). For each table it
prints $\alpha$, the percentage of empty slots, the longest chain, and
`compares`: how many keys a search compares, on average, to find a key that
is in the table.

### Predict, then run

**Before you run it**, write your predictions in **Q7**. Then run it. `-O2`
tells the compiler to optimize the code. Always use it when you measure:

```bash
$ g++ -std=c++17 -O2 hashset.cpp stats.cpp -o stats
$ ./stats
```

Finish **Q7** with **your** numbers.

## Submission

Upload these files to Gradescope:

- `hashset.h`
- `hashset.cpp`
- `answers.md`

> [!WARNING]
> **Upload those three files and nothing else.** The autograder checks this
> before it looks at your code.

Your code should compile clean under `-Wall -Wextra -Werror`.

Questions: ask the instructor or a TA **in the room**, or post on Ed.
