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


#include "structures/fast_union_find.hpp"

#include <limits>

namespace structures {

using namespace std;

FastUnionFind::FastUnionFind(size_t size) : uf_nodes(size) {
    for (size_t i = 0; i < size; i++) {
        uf_nodes[i].parent = i;
        uf_nodes[i].rank = 0;
    }
}

size_t FastUnionFind::size() const {
    return uf_nodes.size();
}

vector<vector<size_t>> FastUnionFind::all_groups() {
    // TODO: We use a complex, automatically-generated two-pass approach here
    // to get the size of the group vectors in advance, to avoid reallocating
    // them. We also cache destination group information to avoid duplicate
    // find calls. We should profile the other option in both cases and make
    // sure this way is actually faster.


    constexpr size_t UNSET = numeric_limits<size_t>::max();

    // Here we're going to use "rank" to refer to the order of a group among
    // the list of groups we're returning, rather than the subtree height.
    // 
    // We're going to assign ranks by scanning up all the items and ranking
    // each group when we first see it, so groups come out ranked by the
    // lowest-numbered item they contain.
    
    // This is the group rank among returned groups that each item will be put into. 
    vector<size_t> item_group_rank(uf_nodes.size(), UNSET);
    // This is the size of each group, by rank.
    vector<size_t> group_size_by_rank;

    
    for (size_t i = 0; i < uf_nodes.size(); i++) {
        // For each item
        // Find the rank of the group that the head of its group will go into.
        size_t& head_rank = item_group_rank[find_group(i)];
        if (head_rank == UNSET) {
            // If the head's group rank is still unset, we haven't seen
            // anything in this group yet.
            // So this item is the lowest-numbered item in its group.
            // So assign the next available group rank.
            head_rank = group_size_by_rank.size();
            // And create a counter to track the group's size.
            group_size_by_rank.push_back(0);
        }
        // Remember that this item is in the group with this rank.
        // If this item was the head, we're assigning the value to itself,
        // which is safe.
        // TODO: Would a conditional to skip that be faster.
        item_group_rank[i] = head_rank;
        // And increase its size.
        group_size_by_rank[head_rank]++;
    }

    // Now allocate storage for the actual groups
    vector<vector<size_t>> groups(group_size_by_rank.size());
    for (size_t rank = 0; rank < groups.size(); rank++) {
        groups[rank].reserve(group_size_by_rank[rank]);
    }

    for (size_t i = 0; i < uf_nodes.size(); i++) {
        // Put each item into the group with the right rank.
        // Since we're going in item order, each group comes out sorted.
        groups[item_group_rank[i]].push_back(i);
    }
    return groups;
}

}
