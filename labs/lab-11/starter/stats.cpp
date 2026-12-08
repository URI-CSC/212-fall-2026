// ===========================================================================
// stats.cpp -- puts the same keys into your HashSet with different hash
// functions and different m, and measures the chains.  Written for you.
//
//     $ g++ -std=c++17 -O2 hashset.cpp stats.cpp -o stats
//     $ ./stats
//
// Two sets of 16,000 keys:
//
//     words      the English words in words.txt
//     addresses  memory addresses, as hex strings such as "0x7f3000f71180".
//                Memory blocks start at multiples of 16, so every address
//                ends in the hex digit 0.
//
// For each row it prints:
//
//     empty     the percentage of buckets with no key
//     longest   the longest chain
//     compares  the average number of key compares to find a key that is
//               in the table: a key in position j of its chain (1, 2, ...)
//               costs j compares
// ===========================================================================

#include <cstdio>
#include <fstream>
#include <iostream>
#include <random>
#include <set>
#include <string>
#include <vector>

#include "hashset.h"

static std::vector<std::string> read_words(const char* path) {
    std::vector<std::string> words;
    std::ifstream in(path);
    std::string w;
    while (in >> w)
        words.push_back(w);
    return words;
}

// 16,000 different addresses, all multiples of 16, spread over 16 MB.
static std::vector<std::string> make_addresses(size_t n) {
    std::mt19937 rng(212);
    std::set<size_t> seen;
    std::vector<std::string> out;
    const size_t base = 0x7f3000000000;
    while (out.size() < n) {
        size_t a = base + 16 * (rng() % (1 << 20));
        if (seen.insert(a).second) {
            char buf[32];
            std::snprintf(buf, sizeof buf, "0x%zx", a);
            out.push_back(buf);
        }
    }
    return out;
}

static void row(const char* keys_name, const std::vector<std::string>& keys,
        const char* hash_name, HashFn hash, size_t m) {
    HashSet set(m, hash);
    for (const std::string& k : keys)
        set.insert(k);

    // A chain of length L holds keys that cost 1, 2, ..., L compares.
    double total = 0;
    for (size_t i = 0; i < set.bucket_count(); ++i) {
        double L = static_cast<double>(set.chain_length(i));
        total += L * (L + 1) / 2;
    }

    std::printf("%-10s %-12s %6zu %6.2f %7.1f%% %8zu %9.2f\n", keys_name, hash_name, m,
        set.load_factor(), 100.0 * set.empty_buckets() / m, set.longest_chain(), total / set.size());
}

int main() {
    std::vector<std::string> words = read_words("words.txt");
    if (words.size() != 16000) {
        std::cout << "Could not read the 16,000 words of words.txt. Run ./stats from the\n"
                     "folder that holds words.txt.\n";
        return 1;
    }
    std::vector<std::string> addresses = make_addresses(16000);

    std::printf("%-10s %-12s %6s %6s %8s %8s %9s\n", "keys", "hash", "m", "alpha",
        "empty", "longest", "compares");
    std::printf("---------------------------------------------------------------\n");
    row("words", words, "string_hash", string_hash, 16381);
    row("words", words, "string_hash", string_hash, 16000);
    row("words", words, "string_hash", string_hash, 16384);
    row("words", words, "sum_hash", sum_hash, 16381);
    std::printf("\n");
    row("addresses", addresses, "hex_hash", hex_hash, 16381);
    row("addresses", addresses, "hex_hash", hex_hash, 16000);
    row("addresses", addresses, "hex_hash", hex_hash, 16384);
    row("addresses", addresses, "string_hash", string_hash, 16384);
    return 0;
}
