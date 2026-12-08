# Lab 11: answers

- **Name:**
- **Group members:**

## Task 1: on paper, a table with m = 8 and m = 7

**Q1.** Insert `4 12 20 28 36 44 52 60` with $h(k) = k$. For each table,
list every non-empty slot with its chain, front to back (for example
`[2]: 12 7`), and give $\alpha$, the longest chain and the number of empty
slots.

- m = 8:
- m = 7:

Both tables have about the same $\alpha$. Why is one of them so much worse?

Write the keys in binary. What do their last three bits have in common, and
what does that have to do with `key % 8`?

Without drawing it: with $m = 16$, how many slots would these keys use?

>

## Task 2: three hash functions

**Q2.** Find two different English words, not `listen` and `silent`, that
collide under `sum_hash`. Do they collide under `string_hash` too? Explain
what `string_hash` uses that `sum_hash` ignores.

>

## Task 3: the table

**Q3.** In `load_factor`, what would `m_size / m_table.size()`, with no cast,
return for 3 keys in 7 slots? And for 10 keys in 7 slots? Why?

>

## Task 4: insert and search

**Q4.** With the search in `insert` commented out, which checks failed? For
each one, explain what went wrong. If such a set held `"csc"` twice and you
called `remove("csc")` once, would `search("csc")` still find it?

>

## Task 5: remove

**Q5.** About how many keys does `remove` compare to find a key when there
is exactly one key per slot? And in the $m = 8$ table of Task 1, to remove `0x4`?
What does the cost of `remove` depend on: $n$, $m$, or something else?

>

## Task 6: measuring the chains

**Q6.** Do the checks for `eight` and `seven` agree with your drawings of
Task 1? If not, which drawing was wrong, and why?

>

## Task 7: prime m or power of 2?

**Q7.** **Before you run `stats`**, predict:

- words with `string_hash`: does the choice of $m$ (16,381, 16,000 or
  16,384) change the numbers much?
- words with `sum_hash`: better or worse than `string_hash`?
- addresses with `hex_hash`: which $m$ is best, and which is worst?

>

Now copy your output of `./stats` here.

```text

```

Words with `string_hash`: did $m$ matter? Why not? (Hint: does every
character change the low bits of the hash?)

Words with `sum_hash`: about 91% of the slots are empty. The longest word in
`words.txt` has 22 letters, and a lowercase letter is at most 122 (`z`). What
is the largest value `sum_hash` can return for these words? So, at most, how
many of the 16,381 slots can it ever use?

Addresses with `hex_hash` and $m = 16{,}384$: explain the percentage of empty
slots. Every address ends in `0000` in binary, and `h % 16384` keeps the
last 14 bits. How many different values can those 14 bits take? Now do the
same for $m = 16{,}000 = 2^7 \cdot 125$: why does the same thing happen?

Why does $m = 16{,}381$ fix it? And why does the last row, with the same
$m = 16{,}384$, not have the problem? Give the two ways to fix a table
whose keys share a pattern.

Bonus, if you have time: in the good rows, about 37% of the slots are
empty, even though $\alpha$ is almost 1. If keys land in slots at random, the expected fraction of empty
slots is $e^{-\alpha}$. Compute it for $\alpha = 0.98$ and compare.

>
