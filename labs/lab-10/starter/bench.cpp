// ===========================================================================
// bench.cpp -- races your LLRB against a plain BST and std::set.
// Written for you.
//
//     $ g++ -std=c++17 -O2 llrb.cpp bench.cpp -o bench
//     $ ./bench
//
// Each round makes the keys 0, 1, ..., n-1, in random or in sorted order,
// and gives the same keys to the three trees:
//
//     BST       a plain BST, with no balancing (below, in this file)
//     LLRB      your LLRB
//     std::set  the red-black tree of the standard library
//
// For each tree it times inserting all n keys, then searching for all n keys
// in a new random order.  It also prints the height of the BST and the LLRB,
// and how many rotations and color flips your LLRB did per insert.
// ===========================================================================

#include <algorithm>
#include <chrono>
#include <cstdio>
#include <random>
#include <set>
#include <vector>

#include "llrb.h"

// A plain BST of ints.  Insert, search and the destructor use loops, not
// recursion, so a chain of many thousand nodes does not overflow the stack.
class BST {
    private:
        Node* m_root;

    public:
        BST() : m_root(nullptr) {}

        ~BST() {
            std::vector<Node*> todo;
            if (m_root != nullptr) {
                todo.push_back(m_root);
            }
            while (!todo.empty()) {
                Node* p = todo.back();
                todo.pop_back();
                if (p->left != nullptr) {
                    todo.push_back(p->left);
                }
                if (p->right != nullptr) {
                    todo.push_back(p->right);
                }
                delete p;
            }
        }

        void insert(int key) {
            Node** link = &m_root;
            while (*link != nullptr) {
                if (key < (*link)->key) {
                    link = &(*link)->left;
                } else if (key > (*link)->key) {
                    link = &(*link)->right;
                } else {
                    return; // already there
                }
            }
            *link = new Node(key);
        }

        bool search(int key) const {
            Node* p = m_root;
            while (p != nullptr) {
                if (key < p->key) {
                    p = p->left;
                } else if (key > p->key) {
                    p = p->right;
                } else {
                    return true;
                }
            }
            return false;
        }

        // The height, level by level, without recursion.
        int height() const {
            int h = -1;
            std::vector<Node*> level;
            if (m_root != nullptr) {
                level.push_back(m_root);
            }
            while (!level.empty()) {
                ++h;
                std::vector<Node*> next;
                for (Node* p : level) {
                    if (p->left != nullptr) {
                        next.push_back(p->left);
                    }
                    if (p->right != nullptr) {
                        next.push_back(p->right);
                    }
                }
                level.swap(next);
            }
            return h;
        }
};

// Calls f() once and returns how long it took, in milliseconds.
template <typename F>
static double time_ms(F f) {
    auto start = std::chrono::steady_clock::now();
    f();
    auto stop = std::chrono::steady_clock::now();
    return std::chrono::duration<double, std::milli>(stop - start).count();
}

static std::mt19937 rng(212);

// Inserts the keys into the three trees, searches for every key, and prints
// one line per tree.
static void race(const char* order, const std::vector<int>& keys) {
    std::vector<int> queries = keys;
    std::shuffle(queries.begin(), queries.end(), rng);
    long found = 0; // used below, so the compiler cannot skip the searches

    std::printf("\n%s order, n = %zu\n", order, keys.size());
    std::printf("  %-9s %7s %11s %11s\n", "tree", "height", "insert ms", "search ms");

    {
        BST t;
        double ins = time_ms([&] {
            for (int k : keys) {
                t.insert(k);
            }
        });
        double sea = time_ms([&] {
            for (int k : queries) {
                found += t.search(k);
            }
        });
        std::printf("  %-9s %7d %11.1f %11.1f\n", "BST", t.height(), ins, sea);
    }
    {
        LLRB t;
        double ins = time_ms([&] {
            for (int k : keys) {
                t.insert(k);
            }
        });
        double sea = time_ms([&] {
            for (int k : queries) {
                found += t.search(k);
            }
        });
        std::printf("  %-9s %7d %11.1f %11.1f\n", "LLRB", height(t.root()), ins, sea);
        if (t.size() != keys.size()) {
            std::printf("  your LLRB has size %zu, not %zu\n", t.size(), keys.size());
        }
        double n = static_cast<double>(keys.size());
        std::printf("  LLRB fixes per insert: %.2f rotations, %.2f flips\n",
                    t.rotations() / n, t.flips() / n);
    }
    {
        std::set<int> t;
        double ins = time_ms([&] {
            for (int k : keys) {
                t.insert(k);
            }
        });
        double sea = time_ms([&] {
            for (int k : queries) {
                found += t.count(k);
            }
        });
        std::printf("  %-9s %7s %11.1f %11.1f\n", "std::set", "-", ins, sea);
    }

    if (found != 3 * static_cast<long>(keys.size())) {
        std::printf("  some searches failed: is search() right?\n");
    }
}

static std::vector<int> make_keys(int n, bool shuffled) {
    std::vector<int> keys(n);
    for (int i = 0; i < n; ++i) {
        keys[i] = i;
    }
    if (shuffled) {
        std::shuffle(keys.begin(), keys.end(), rng);
    }
    return keys;
}

int main() {
    race("random", make_keys(20000, true));
    race("sorted", make_keys(20000, false));
    race("random", make_keys(1000000, true));
    return 0;
}
