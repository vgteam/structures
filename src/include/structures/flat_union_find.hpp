// Licensed to the Apache Software Foundation (ASF) under one
// or more contributor license agreements.  See the NOTICE file
// distributed with this work for additional information
// regarding copyright ownership.  The ASF licenses this file
// to you under the Apache License, Version 2.0 (the
// "License"); you may not use this file except in compliance
// with the License.  You may obtain a copy of the License at
//
// http://www.apache.org/licenses/LICENSE-2.0
//
// Unless required by applicable law or agreed to in writing,
// software distributed under the License is distributed on an
// "AS IS" BASIS, WITHOUT WARRANTIES OR CONDITIONS OF ANY
// KIND, either express or implied.  See the License for the
// specific language governing permissions and limitations
// under the License.


//  flat_union_find.hpp
//
// Contains a union-find that keeps only a parent and a rank for each item
//
// Provenance: the linking rule in FlatUnionFind::union_groups() is adapted
// from UnionFind::union_groups() in this library (union_find.cpp), under the
// same license. No other public code was copied. The rest follows the textbook
// algorithm of union by rank with path compression, as analyzed in:
//
// R. E. Tarjan. Efficiency of a good but not linear set union algorithm.
// Journal of the ACM 22(2):215-225, 1975.
//
// R. E. Tarjan and J. van Leeuwen. Worst-case analysis of set union
// algorithms. Journal of the ACM 31(2):245-281, 1984.
//

#ifndef structures_flat_union_find_hpp
#define structures_flat_union_find_hpp

#include <vector>
#include <cstddef>

namespace structures {

using namespace std;

/**
 * A partition of the items 0 to n-1 into disjoint groups, which can be merged
 * but not split. Each group is named by one of its items, its head.
 *
 * The groups are stored as a forest: each item keeps the item above it, its
 * parent, and a head is its own parent. Each item also keeps a rank. Groups
 * are merged by rank, and finding a head makes every item on the way point
 * straight at the head (full path compression).
 *
 * Guarantees:
 *
 * - Time. Constructing it for n items and then making any m calls to
 *   find_group() and union_groups() takes O(n + m alpha(m + n, n)) time in
 *   total. Here alpha is the inverse of Ackermann's function in Tarjan's two
 *   arguments, which is at most 4 for any n that fits in memory. Tarjan and
 *   van Leeuwen (1984) proved this bound for linking by rank or by size,
 *   combined with path compression, splitting or halving. Linking by rank with
 *   full path compression is the case used here. Tarjan (1975) had analyzed
 *   linking by size with path compression, and proved a bound of order
 *   m alpha(m, n) for m >= n finds that is tight for that algorithm.
 * - Worst case. A single call takes O(log n) time. A head of rank r has at
 *   least 2^r items in its group, so no rank, and no tree height, passes
 *   floor(log2(n)).
 * - Memory. Two size_t values per item. all_groups() also uses O(n) memory
 *   while it runs, besides the groups it returns.
 * - No allocation. find_group() and union_groups() allocate no memory.
 * - Heads. Merging two different groups keeps the head of the group with the
 *   higher rank. On equal ranks, the head of the group of union_groups()'s
 *   second argument heads the merged group, and its rank goes up by one.
 *   Nothing else changes which item heads a group.
 * - Order. all_groups() lists the groups in increasing order of their
 *   smallest items, and the items of each group in increasing order.
 */
class FlatUnionFind {
public:
    /// Construct a FlatUnionFind for this many items, each in a group of its own
    FlatUnionFind(size_t size);

    /// Returns the number of items
    size_t size() const;

    /// Returns the head of the group that item i is in. The head can change
    /// when union_groups() is called.
    inline size_t find_group(size_t i);

    /// Merges the group containing item i with the group containing item j,
    /// and returns the head of the merged group
    inline size_t union_groups(size_t i, size_t j);

    /// Returns all of the groups, each in a separate vector, the groups in
    /// increasing order of their smallest items and each group's items in
    /// increasing order
    vector<vector<size_t>> all_groups();

private:

    /// What the forest keeps for one item
    struct Entry {
        /// The item above this one; a head is its own parent
        size_t parent;
        /// For a head, an upper bound on the height of its tree. Kept but
        /// unused once the item stops being a head.
        size_t rank;
    };

    /// The entry of each item, indexed by item
    vector<Entry> entries;
};

// find_group() and union_groups() are defined here, not in flat_union_find.cpp,
// so that callers in other libraries can inline them.

inline size_t FlatUnionFind::find_group(size_t i) {
    size_t head = i;
    while (entries[head].parent != head) {
        head = entries[head].parent;
    }
    // Make every item on the way point straight at the head.
    while (entries[i].parent != head) {
        size_t next = entries[i].parent;
        entries[i].parent = head;
        i = next;
    }
    return head;
}

inline size_t FlatUnionFind::union_groups(size_t i, size_t j) {
    size_t head_i = find_group(i);
    size_t head_j = find_group(j);
    if (head_i == head_j) {
        // The items are already in the same group.
        return head_i;
    }
    Entry& entry_i = entries[head_i];
    Entry& entry_j = entries[head_j];
    if (entry_i.rank > entry_j.rank) {
        entry_j.parent = head_i;
        return head_i;
    }
    entry_i.parent = head_j;
    if (entry_i.rank == entry_j.rank) {
        entry_j.rank++;
    }
    return head_j;
}

}

#endif /* structures_flat_union_find_hpp */
