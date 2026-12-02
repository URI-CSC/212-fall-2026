# Lab 10: answers

- **Name:**
- **Group members:**

## Task 1: on paper, from 2-3 trees to LLRBs

**Q1.** For each sequence, write the preorder and the postorder of the final
LLRB, with a `*` on every red node, and give the height of the final 2-3 tree.

- A, preorder:
- A, postorder:
- B, preorder:
- B, postorder:
- C, preorder:
- C, postorder:
- 2-3 tree heights (A, B, C):

The LLRB of A has no red node. What does that tell you about its 2-3 tree?

For B, the 2-3 tree and the LLRB have different heights. Why?

C is in decreasing order. What would the height of a plain BST be with the
same insertion order?

>

## Task 2: the node, and tools to look at a tree

**Q2.** Draw the BST whose preorder is `50 30 20 40 70 60 80`. Can two
different BSTs have the same preorder? Why is that enough to let your tests
compare trees by their preorder strings?

>

## Task 3: rotations and color flips

**Q3.** Draw the tree `B(20, B(10), R(40, B(30), B(50)))` of `test_rotations`
as a 2-3 tree, before and after `rotate_left`. Did the 2-3 tree change?

Now the tree `20 10* 30*`, before and after `flip_colors`. What did the flip
do in the 2-3 tree? This 20 has no parent: what would happen to 20 if it had
one?

>

## Task 4: a checker for the LLRB rules

**Q4.** In `test_checker`, the LLRB of sequence B has black height 3. Its 2-3
tree has height 2. Explain the link between the two numbers: what does each
black node on a path stand for in the 2-3 tree?

>

## Task 5: insert

**Q5.** With `flip_colors` moved before `rotate_right`, which checks failed?
Insert `30 20 10` by hand with the wrong order: what is the preorder of the
tree you get, and which LLRB rule does it break? What is that tree in the 2-3
tree view?

>

## Task 6: count the fixes, and race

**Q6.** **Before you run `bench`**, predict:

- sorted order: which tree is slowest, and by about how much?
- random order: which tree inserts fastest, and which searches fastest?

>

Now copy your output of `./bench` here.

```text

```

Sorted order: give the heights of the BST and the LLRB. How many times slower
is the BST at searching?

Random order, $n = 1{,}000{,}000$: which tree inserts fastest, and which
searches fastest? The LLRB can be slower to insert and faster to search than
the plain BST. Explain both, from the heights and from what each insert does
on the way back up.

Look at the rotations and flips per insert for $n = 20{,}000$ and
$n = 1{,}000{,}000$. Does the number of fixes per insert grow with $n$?

`std::set` is a red-black tree too. Give one reason why it can insert faster
than your LLRB.

>
