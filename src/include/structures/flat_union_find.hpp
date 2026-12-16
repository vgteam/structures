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
// Contains an implementation of a custom union-find with very basic capabilities.
//

#ifndef structures_flat_union_find_hpp
#define structures_flat_union_find_hpp

#include <vector>
#include <cstddef>

namespace structures {

using namespace std;

/**
 * A custom Union-Find data structure that supports merging a set of indices in
 * disjoint sets in amortized nearly linear time.
 *
 * This implementation lacks the extra operations supported by UnionFind, but
 * keeps everything in one memory block and doesn't need to allocate/deallocate
 * when doing unions and finds.
 */
class FlatUnionFind {
public:
    /// Initialize to the given number of disjoint items. 
    FlatUnionFind(size_t size);

    /// Get the total number of items.
    size_t size() const;

    /// Returns the ID of the group that item i is in.
    ///
    /// Note that this can change after a call to union_groups().
    inline size_t find_group(size_t i);

    /// Merge the group containing item i with the group containing item j.
    ///
    /// Returns the ID of the merged group.
    ///
    /// If the items were already in the same group, the group ID will not
    /// change.
    inline size_t union_groups(size_t i, size_t j);

    /// Get all of the groups.
    ///
    /// Each group is represented by a vector of contained item numbers,
    /// ordered smallest to largest.
    ///
    /// The groups are ordered by smallest contained item number, ascending.
    vector<vector<size_t>> all_groups();

private:

    /// Union-find forest node for each item 
    struct UFNode {
        /// Index of this node's parent node.
        /// If a node heads a subtree, it is recorded as its own parent.
        /// We use the index of the subtree head as the group ID.
        size_t parent;
        /// An upper bound on the height of the subtree that this node is the head of.
        /// Ignored if this node is not a head.
        size_t rank;
    };

    /// The nodes in the union-find forest, indexed by item number.
    vector<UFNode> uf_nodes;
};

// These are inline for speed

inline size_t FlatUnionFind::find_group(size_t i) {
    // Start at this item's node
    size_t head = i;
    while (uf_nodes[head].parent != head) {
        // Walk up to the group's head to find it
        head = uf_nodes[head].parent;
    }
    // Walk up to the head again, stealing i for scratch, and do path
    // compression by pointing everything at the head.
    while (uf_nodes[i].parent != head) {
        size_t next = uf_nodes[i].parent;
        uf_nodes[i].parent = head;
        i = next;
    }
    return head;
}

inline size_t FlatUnionFind::union_groups(size_t i, size_t j) {
    // TODO: This is nearly identical to UnionFind's union_groups; is there a
    // way we could make them share code?

    size_t head_i = find_group(i);
    size_t head_j = find_group(j);
    if (head_i == head_j) {
        // The items are already in the same group.
        return head_i;
    }

    // Otherwise, get the group head nodes
    UFNode& node_i = uf_nodes[head_i];
    UFNode& node_j = uf_nodes[head_j];

    // Use rank to try and limit subtree depth by putting the shorter subtree
    // under the taller one.

    if (head_node_i.rank > head_node_j.rank) {
        // The first subtree is already known to be possibly taller.
        // Stick the second subtree under it.
        head_node_j.parent = head_i;
        return head_i;
    }

    // Otherwise, the second subtree might be as tall as or taller than the
    // first.
    // Stick the first under it.
    head_node_i.parent = head_j;
    if (head_node_i.rank == head_node_j.rank) {
        // And if the first might have been just as tall, now the second
        // subtree might be 1 taller than that.
        head_node_j.rank++;
    }
    return head_j;
}

}

#endif /* structures_flat_union_find_hpp */
