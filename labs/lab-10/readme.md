# Lab 10: Left-leaning red-black trees

A plain BST is fast only when the input order is kind. In Lab 09, sorted
input turned it into a chain. A **left-leaning red-black tree** (LLRB) is a
BST that stays short for **every** input order. Today you build one. First on
paper, from 2-3 trees. Then in code: the rotations, a checker for the LLRB
rules, and the insert. At the end you race your LLRB against a plain BST and
`std::set`.

> [!CAUTION]
> Turn off AI autocomplete for this lab. How to switch it off,
> in VS Code and in other editors:
> [Turn off AI autocomplete](../lab-01/setup.md#turn-off-ai-autocomplete).

**What you write.** You work in `starter/` and write three files there:
`llrb.h`, `llrb.cpp` and `test_llrb.cpp`, and you answer the questions in
`answers.md`. Do not change the other files. They are tools for you:

- `check.h`: a small test harness, the same as in Lab 09
- `bench.cpp`: races your LLRB against a plain BST and `std::set` (Task 6)

**How you work.** Task 1 is on paper. Tasks 2 to 6 each add a little to
`llrb.h` and `llrb.cpp`, and a test to `test_llrb.cpp`. Every one of them
ends the same way. Compile and run the tests:

```bash
$ cd starter
$ g++ -std=c++17 -Wall -Wextra -g llrb.cpp test_llrb.cpp -o test_llrb
$ ./test_llrb
```

A failing check prints its line number. Do not start the next task until you
see `ALL TESTS PASSED`.

## Task 1: On paper, from 2-3 trees to LLRBs

You need paper and a pencil for this task, and the demo
`demos/balanced-trees.html` to check your work. The
[demos page](../../demos/readme.md) explains how to open it.

### Idea

**Insert into a 2-3 tree.** Search for the key down to a leaf, and put it
in that leaf.

- If the leaf was a 2-node (one key), it becomes a 3-node (two keys). Done.
- If the leaf was a 3-node, it becomes a 4-node (three keys) for a moment.
  **Split** it: the middle key moves up into the parent, and the other two
  keys become two 2-nodes.
- If the parent now has three keys, split it too, and so on up. If the root
  splits, its middle key becomes a new root, and the tree grows one level.

**From a 2-3 tree to an LLRB.** An LLRB writes each 2-3 node with plain BST
nodes:

- a 2-node `[b]` is one **black** node `b`
- a 3-node `[a b]` is a black node `b` with a **red** left child `a`. The red
  link glues the two nodes into one 2-3 node.

A node is red when the link from its parent is red. The three children of
`[a b]` go where a BST puts them: the left two under `a`, the right one under
`b`. In this lab, a `*` marks a red node:

```text
      2-3 tree                     LLRB

      [20 40]                       40
     /   |   \                     /  \
  [10] [30] [50]                 20*   50
                                /   \
                              10     30
```

Read both trees from left to right: `10 20 30 40 50`. Same keys, same order.
The LLRB is a plain BST, so its traversals work as usual. Preorder visits a
node, then its left subtree, then its right subtree. Postorder visits the left
subtree, then the right subtree, then the node. Write a red node with its `*`:

- preorder: `40 20* 10 30 50`
- postorder: `10 30 20* 50 40`

### Do it

For each sequence below, start from an empty 2-3 tree:

1. Insert the keys in order. Draw the tree after every insert that splits a
   node.
2. Draw the LLRB of the final 2-3 tree.
3. Write the preorder and the postorder of that LLRB, with a `*` on every red
   node.

The sequences:

- **A:** `50 20 80 10 30 60 90`
- **B:** `40 20 60 10 30 50 70 25 35 45`
- **C:** `90 80 70 60 50 40 30 20 10`

### Check

Open the demo. Type a sequence in the **Sequence** box and click
**Insert all**. The bottom panel shows the 2-3 tree; the top panel shows the
LLRB. Compare both with your drawings. If they differ, click **Clear**, then
insert the keys one at a time to find the step where you went wrong.

Keep your three preorders and postorders: in Task 5 your code must produce
them. Then answer **Q1** in `answers.md`.

## Task 2: The node, and tools to look at a tree

### Idea

An LLRB node is a BST node with one more field: `red`, the color of the link
from its parent. A new node starts red. You will see why in Task 5.

Before you write any LLRB code, you need tools to look at a tree:

- `is_red(p)`: is `p` red? A null link counts as black.
- `preorder(p)` and `postorder(p)`: the keys as one string, with a `*` after
  each red key, as in Task 1: `"40 20* 10 30 50"`
- `height(p)`: the number of links on the longest path down, as in Lab 09.
  The empty tree has height -1.
- `clear(p)`: deletes every node of the tree

These are plain functions on a `Node*`, not members of a class. Your tests
can then build a small tree by hand and pass it to them.

### Declare

Create `llrb.h`:

```cpp
#ifndef LLRB_H
#define LLRB_H

#include <cstddef>
#include <string>

// Task 2: one node of a left-leaning red-black tree.
struct Node {
    int key;
    Node* left;
    Node* right;
    bool red; // the color of the link from the parent
    Node(int k) : key(k), left(nullptr), right(nullptr), red(true) {}
};

// Task 2: tools that work on any tree of Nodes.
bool is_red(Node* p);
std::string preorder(Node* p);
std::string postorder(Node* p);
int height(Node* p);
void clear(Node* p);

#endif
```

### Implement

Create `llrb.cpp`. `std::to_string(k)` turns the int `k` into a string.

```cpp
#include "llrb.h"

#include <algorithm>

// ------------------------------- Task 2 ------------------------------------

bool is_red(Node* p) {
    return p != nullptr && p->red; // a null link is black
}

std::string preorder(Node* p) {
    // TODO 1: if p is nullptr, return "" (the empty string)
    // TODO 2: out = the key of p as a string; if p is red, add "*" to out
    // TODO 3: left = the preorder of p->left, right = the preorder of p->right
    // TODO 4: if left is not empty, add " " and left to out;
    //         then the same for right
    // TODO 5: return out
}

std::string postorder(Node* p) {
    // TODO: the same idea, in the order left, right, p.
    //       Put a " " after left and after right when they are not empty,
    //       so the string has no space at the start or at the end.
}

int height(Node* p) {
    // TODO 1: if p is nullptr, return -1
    // TODO 2: return 1 + the larger of the heights of p->left and p->right
}

void clear(Node* p) {
    // TODO 1: if p is nullptr, return
    // TODO 2: clear the left subtree, then the right subtree
    // TODO 3: delete p
}
```

### Test

Create `test_llrb.cpp`. It starts with two helpers that build a node in one
line: `B(k, l, r)` makes a black node, `R(k, l, r)` a red one. You can nest
them to write a whole tree. The includes at the top are all you need for the
whole lab.

```cpp
#include <cmath>
#include <random>
#include <set>
#include <string>
#include <vector>

#include "check.h"
#include "llrb.h"

// Build small trees by hand: B(k, l, r) is a black node, R(k, l, r) a red one.
static Node* B(int key, Node* left = nullptr, Node* right = nullptr) {
    Node* p = new Node(key);
    p->left = left;
    p->right = right;
    p->red = false;
    return p;
}

static Node* R(int key, Node* left = nullptr, Node* right = nullptr) {
    Node* p = B(key, left, right);
    p->red = true;
    return p;
}

static void test_tools() {
    section("task 2: preorder, postorder, height");
    CHECK(preorder(nullptr) == "");
    CHECK(height(nullptr) == -1);

    Node* t = B(20, R(10), B(30));
    CHECK(preorder(t) == "20 10* 30");
    CHECK(postorder(t) == "10* 30 20");
    CHECK(height(t) == 1);
    clear(t);

    t = B(40, B(20, B(10), B(30)), B(60, R(50)));
    CHECK(preorder(t) == "40 20 10 30 60 50*");
    CHECK(postorder(t) == "10 30 20 50* 60 40");
    CHECK(height(t) == 2);
    CHECK(is_red(t->right->left));
    CHECK(!is_red(t->left));
    CHECK(!is_red(nullptr)); // a null link is black
    clear(t);
}

int main() {
    std::cout << "running tests\n";
    test_tools();
    return summary();
}
```

Compile and run until you see `ALL TESTS PASSED`. Then answer **Q2**.

## Task 3: Rotations and color flips

### Idea

An LLRB fixes itself with two tools. Neither one changes the order of the
keys: read from left to right, the tree is the same before and after.

**`rotate_left(p)`** turns a red link that leans right into one that leans
left. `x`, the right child of `p`, moves up and takes the place of `p`:

```text
        p                                  x
      /   \                              /   \
     a     x*       rotate_left(p)     p*     c
          /  \      ------------->    /  \
         b    c                      a    b
```

- `x` takes the color of `p`: it now sits where `p` was, under the same link
- `p` becomes red: `p` and `x` are still glued, one 3-node
- `b` was between `p` and `x`, so it moves from `x` to `p`

The function returns `x`, the new root of the subtree. The caller stores it
back, as with `insert_helper` in Lab 09.

**`rotate_right(p)`** is the mirror image: swap every `left` and `right`.

**`flip_colors(p)`** splits a 4-node. A black `p` with two red children is
the 4-node `[a p b]`. Three color changes split it: `a` and `b` turn black,
two 2-nodes, and `p` turns red, so it joins its parent's node.

```text
        p                                  p*
      /   \         flip_colors(p)       /   \
     a*    b*       ------------->      a     b
```

No pointer changes, so `flip_colors` returns nothing.

### Declare

In `llrb.h`, add below the Task 2 tools:

```cpp
// Task 3: the two tools of an LLRB.
Node* rotate_left(Node* p);
Node* rotate_right(Node* p);
void flip_colors(Node* p);
```

### Implement

Add to `llrb.cpp`:

```cpp
// ------------------------------- Task 3 ------------------------------------

Node* rotate_left(Node* p) { // p->right is red
    // TODO 1: x = the right child of p
    // TODO 2: b moves from x to p: set p->right to x->left
    // TODO 3: p goes down: set x->left to p
    // TODO 4: x takes the color of p; p becomes red
    // TODO 5: return x, the new root of this subtree
}

Node* rotate_right(Node* p) { // p->left is red
    // TODO: the mirror image of rotate_left
}

void flip_colors(Node* p) { // both children red: a 4-node
    // TODO: p becomes red; both children become black
}
```

> [!TIP]
> In `rotate_left`, draw the picture above and follow the TODOs in order.
> Step 2 must come before step 3: step 3 overwrites `x->left`, so `b` must
> be saved in `p` first.

### Test

Add this test, and call `test_rotations();` in `main`:

```cpp
static void test_rotations() {
    section("task 3: rotate_left, rotate_right, flip_colors");
    Node* t = B(20, B(10), R(40, B(30), B(50)));
    t = rotate_left(t);
    CHECK(preorder(t) == "40 20* 10 30 50");
    t = rotate_right(t);
    CHECK(preorder(t) == "20 10 40* 30 50"); // back where it started
    clear(t);

    t = B(30, R(20, R(10)));
    t = rotate_right(t);
    CHECK(preorder(t) == "20 10* 30*"); // a balanced 4-node
    flip_colors(t);
    CHECK(preorder(t) == "20* 10 30"); // split: 20 goes up
    clear(t);
}
```

Compile and run until you see `ALL TESTS PASSED`. Then answer **Q3**.

## Task 4: A checker for the LLRB rules

### Idea

A tree is an LLRB when it follows three rules:

1. **No red link leans right.** A red node is always a left child.
2. **No two red links in a row.** A red node never has a red left child.
   A node with two red children is not allowed either. You do not need a
   check for it: its right child is red, so rule 1 catches it.
3. **Perfect black balance.** Every path from the root down to a null link
   has the same number of black nodes.

And the root is black: it has no parent link to be red.

Rules 1 and 2 say that the red links glue nodes into 2-3 nodes, and nothing
bigger. Rule 3 says that every leaf of that 2-3 tree is at the same depth.

You check all three with one recursive function, `black_height(p)`:

- it returns the number of black nodes on every path from `p` down to a null
  link, without counting the null link
- it returns `-1` if any rule is broken anywhere in the subtree of `p`

At a node `p`, ask both children first. If either answer is `-1`, a rule is
broken below: return `-1`. Then check the rules at `p`:

- rule 1: the right child of `p` is red
- rule 2: `p` is red, and its left child is red
- rule 3: the two black heights differ

If none is broken, the black height of `p` is the one of its children, plus 1
if `p` itself is black.

```text
            40        black_height(10) = 1
          /    \      black_height(20) = 1   (red: adds nothing)
        20*     50    black_height(30) = 1
       /   \          black_height(50) = 1
     10     30        black_height(40) = 1 + 1 = 2
```

### Declare

In `llrb.h`, add:

```cpp
// Task 4: the checker.
int black_height(Node* p);
bool is_llrb(Node* root);
```

### Implement

Add to `llrb.cpp`:

```cpp
// ------------------------------- Task 4 ------------------------------------

int black_height(Node* p) {
    // TODO 1: if p is nullptr, return 0
    // TODO 2: left = black_height(p->left), right = black_height(p->right)
    // TODO 3: if left or right is -1, return -1
    // TODO 4: rule 1: if the right child of p is red, return -1
    // TODO 5: rule 2: if p is red and its left child is red, return -1
    // TODO 6: rule 3: if left != right, return -1
    // TODO 7: return left, plus 1 if p is black
}

bool is_llrb(Node* root) {
    // TODO: true when the root is not red and black_height(root) is not -1
}
```

Use `is_red` for the colors of the children: a child can be `nullptr`.

### Test

Add this test, and call `test_checker();` in `main`. Every broken tree says
which rule it breaks:

```cpp
static void test_checker() {
    section("task 4: black_height and is_llrb");
    CHECK(black_height(nullptr) == 0);
    CHECK(is_llrb(nullptr)); // the empty tree is fine

    Node* t = B(20, B(10), B(30));
    CHECK(black_height(t) == 2);
    CHECK(is_llrb(t));
    clear(t);

    t = B(40, B(30, R(20, B(10), B(25)), B(35)), B(60, B(50, R(45)), B(70))); // sequence B
    CHECK(black_height(t) == 3);
    CHECK(is_llrb(t));
    clear(t);

    t = B(10, nullptr, R(20)); // rule 1: a red link leans right
    CHECK(black_height(t) == -1);
    CHECK(!is_llrb(t));
    clear(t);

    t = B(30, R(20, R(10))); // rule 2: two red links in a row
    CHECK(black_height(t) == -1);
    CHECK(!is_llrb(t));
    clear(t);

    t = B(20, B(10)); // rule 3: 2 black nodes on the left path, 1 on the right
    CHECK(black_height(t) == -1);
    CHECK(!is_llrb(t));
    clear(t);

    t = B(40, B(20, B(10, nullptr, R(15)), B(30)), B(60, B(50), B(70))); // broken deep down
    CHECK(black_height(t) == -1);
    CHECK(!is_llrb(t));
    clear(t);

    t = R(20, B(10), B(30)); // the root must be black
    CHECK(black_height(t) == 1);
    CHECK(!is_llrb(t));
    clear(t);
}
```

Compile and run until you see `ALL TESTS PASSED`. Then answer **Q4**.

## Task 5: Insert

### Idea

Insert into an LLRB does what insert into a 2-3 tree does, in BST form. It
has two halves.

**Down: the plain BST insert.** The same `insert_helper` as in Lab 09. The
new node is **red**: it joins an existing 2-3 leaf, so no path gets a new
black node, and rule 3 still holds. Rule 1 or rule 2 may now be broken, but
only right above the new node.

**Up: three local fixes.** After the recursive call returns, look at `p`
and fix what is wrong there, then return `p` to the caller, which looks at
its own node, and so on up to the root. Three shapes can show up at `p`:

```text
  1. a red link leans right    2. two reds in a row      3. two red children

         p                             p                         p
          \                           /                        /   \
           x*                        a*                       a*    b*
                                    /
                                   c*

     rotate_left(p)              rotate_right(p)            flip_colors(p)
```

- **Shape 1.** A key larger than `p` joined the 2-node `p`, or the middle key
  joined a 3-node (then `p` is the red smaller key of that 3-node).
  `rotate_left` makes the red link lean left.
- **Shape 2.** A key smaller than both joined a 3-node. `rotate_right` turns
  it into shape 3: the middle key on top, a red child on each side.
- **Shape 3.** A 4-node. `flip_colors` splits it: the middle key turns red
  and joins the node above. That node may now break a rule, and the fixes
  at the next level up take care of it.

The key that joins a node can be the new key, or the middle key of a split
just below.

The three fixes run **in this order**, at every node on the way up.
`rotate_right` always makes shape 3, so `flip_colors` must come after it, at
the same node. `rotate_left` can make shape 2 too, but at the node above: the
fixes of the next call up take care of it.

At the very end, `insert` makes the root black. A flip at the root turns it
red, but the root has no parent node to join. Making it black adds one black
node to **every** path at once, so rule 3 still holds. This is the only
place where an LLRB grows taller in black nodes, just as a 2-3 tree grows
only when its root splits.

### Declare

In `llrb.h`, add below the Task 4 functions:

```cpp
// Task 5: a set of ints, kept in a left-leaning red-black tree.
class LLRB {
    private:
        Node* m_root; // nullptr when the tree is empty
        std::size_t m_size; // the number of keys

        Node* insert_helper(Node* p, int key);

    public:
        LLRB() : m_root(nullptr), m_size(0) {}
        ~LLRB() { clear(m_root); }

        void insert(int key);
        bool search(int key) const;
        std::size_t size() const { return m_size; }
        Node* root() const { return m_root; }
};
```

`root()` lets your tests pass the tree to the tools of Tasks 2 and 4.

### Implement

Add to `llrb.cpp`. The second half of `insert_helper` is given: type it as
it is.

```cpp
// ------------------------------- Task 5 ------------------------------------

bool LLRB::search(int key) const {
    // TODO: the BST search you know; it ignores colors.
    //       Start with Node* p = m_root, and walk down in a loop until you
    //       find key (return true) or fall off the tree (return false).
}

void LLRB::insert(int key) {
    m_root = insert_helper(m_root, key);
    m_root->red = false; // the root has no parent link
}

Node* LLRB::insert_helper(Node* p, int key) {
    // TODO 1: if p is nullptr, add 1 to m_size and return a new Node(key)
    //         (a new node is red: the constructor does that)
    // TODO 2: if key < p->key, insert into the left subtree:
    //         p->left = insert_helper(p->left, key);
    // TODO 3: else if key > p->key, do the same on the right

    // on the way back up: the three fixes, in this order
    if (is_red(p->right) && !is_red(p->left)) {
        p = rotate_left(p); // shape 1: a red link leans right
    }
    if (is_red(p->left) && is_red(p->left->left)) {
        p = rotate_right(p); // shape 2: two red links in a row
    }
    if (is_red(p->left) && is_red(p->right)) {
        flip_colors(p); // shape 3: a 4-node, split it
    }
    return p;
}
```

### Test

Add this test, and call `test_insert();` in `main`. The first three trees
are the sequences of Task 1. **Replace every `"..."` with your own answers
from Task 1.** If a check fails, either your paper or your code is wrong: use
the demo to find out which.

```cpp
static void test_insert() {
    section("task 5: insert");
    LLRB a; // sequence A of Task 1
    for (int k : {50, 20, 80, 10, 30, 60, 90}) {
        a.insert(k);
    }
    CHECK(preorder(a.root()) == "..."); // your preorder of A
    CHECK(postorder(a.root()) == "..."); // your postorder of A

    LLRB b; // sequence B of Task 1
    for (int k : {40, 20, 60, 10, 30, 50, 70, 25, 35, 45}) {
        b.insert(k);
    }
    CHECK(preorder(b.root()) == "..."); // your preorder of B
    CHECK(postorder(b.root()) == "..."); // your postorder of B

    LLRB c; // sequence C of Task 1
    for (int k : {90, 80, 70, 60, 50, 40, 30, 20, 10}) {
        c.insert(k);
    }
    CHECK(preorder(c.root()) == "..."); // your preorder of C
    CHECK(postorder(c.root()) == "..."); // your postorder of C

    LLRB d;
    for (int k : {30, 20, 10}) {
        d.insert(k);
    }
    CHECK(preorder(d.root()) == "20 10 30");
    CHECK(d.size() == 3);
    d.insert(20); // already there: nothing changes
    CHECK(d.size() == 3);
    CHECK(d.search(10));
    CHECK(!d.search(15));

    LLRB t;
    std::set<int> keys;
    std::mt19937 rng(212);
    bool valid = true;
    for (int i = 0; i < 1000; ++i) {
        int k = rng() % 2000;
        t.insert(k);
        keys.insert(k);
        valid = valid && is_llrb(t.root());
    }
    CHECK(valid); // after every insert
    CHECK(t.size() == keys.size());
    bool same = true;
    for (int k = 0; k < 2000; ++k) {
        same = same && t.search(k) == (keys.count(k) == 1);
    }
    CHECK(same);
    CHECK(height(t.root()) <= 2 * std::log2(t.size() + 1));
}
```

The last part inserts 1,000 random keys and runs your checker after **every**
insert. It also compares `search` with `std::set` and checks that the height
is at most $2 \log_2(n + 1)$.

Compile and run until you see `ALL TESTS PASSED`.

### Break it on purpose

In `insert_helper`, move the `flip_colors` fix up, so it runs **before** the
`rotate_right` fix. Compile and run the tests, and look at which checks fail.
Then answer **Q5**. Put the fix back where it was, and run the tests again
before you go on.

## Task 6: Count the fixes, and race

### Idea

How much work do the fixes add to an insert? Count them. Each `LLRB` keeps
two counters: the rotations and the color flips done by all its inserts so
far. Then `bench.cpp` races your LLRB against a plain BST and `std::set`.

### Declare

In `llrb.h`, add two members to the private part of `LLRB`, right below
`m_size`:

```cpp
        // Task 6
        long m_rotations; // rotations done by all inserts so far
        long m_flips; // color flips done by all inserts so far
```

two getters to its public part:

```cpp
        // Task 6
        long rotations() const { return m_rotations; }
        long flips() const { return m_flips; }
```

and set both counters to 0 in the constructor:

```cpp
        LLRB() : m_root(nullptr), m_size(0), m_rotations(0), m_flips(0) {}
```

### Implement

In `insert_helper`, add one line to each fix:

```cpp
    if (is_red(p->right) && !is_red(p->left)) {
        p = rotate_left(p); // shape 1: a red link leans right
        ++m_rotations;
    }
    // TODO: add ++m_rotations to the rotate_right fix,
    //       and ++m_flips to the flip_colors fix
```

### Test

Add this test, and call `test_counts();` in `main`:

```cpp
static void test_counts() {
    section("task 6: rotations and flips");
    LLRB up;
    for (int k : {10, 20, 30}) {
        up.insert(k);
    }
    CHECK(up.rotations() == 1); // rotate_left at 10
    CHECK(up.flips() == 1); // flip_colors at 20

    LLRB down;
    for (int k : {30, 20, 10}) {
        down.insert(k);
    }
    CHECK(down.rotations() == 1); // rotate_right at 30
    CHECK(down.flips() == 1); // flip_colors at 20
}
```

Compile and run until you see `ALL TESTS PASSED`.

### Predict, then race

`bench.cpp` gives the same keys, `0` to `n - 1`, to three trees: a plain BST
(written inside `bench.cpp`), your LLRB, and `std::set`. It times inserting
all the keys, then searching for all of them. It runs three rounds:

- random order, $n = 20{,}000$
- sorted order, $n = 20{,}000$
- random order, $n = 1{,}000{,}000$

It prints the height of the BST and the LLRB, and the rotations and flips of
your LLRB per insert.

**Before you run it**, write your predictions in **Q6**. Then run it. `-O2`
tells the compiler to optimize the code. Always use it when you measure
speed:

```bash
$ g++ -std=c++17 -O2 llrb.cpp bench.cpp -o bench
$ ./bench
```

It takes a few seconds. Finish **Q6** with **your** numbers.

## Submission

Upload these files to Gradescope:

- `llrb.h`
- `llrb.cpp`
- `answers.md`

> [!WARNING]
> **Upload those three files and nothing else.** The autograder checks this
> before it looks at your code.

Your code should compile clean under `-Wall -Wextra -Werror`.

Questions: ask the instructor or a TA **in the room**, or post on Ed.
