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


#include "structures/flat_union_find.hpp"

#include <limits>

namespace structures {

using namespace std;

FlatUnionFind::FlatUnionFind(size_t size) : uf_nodes(size) {
    for (size_t i = 0; i < size; i++) {
        uf_nodes[i].parent = i;
        uf_nodes[i].rank = 0;
    }
}

size_t FlatUnionFind::size() const {
    return uf_nodes.size();
}

vector<vector<size_t>> FlatUnionFind::all_groups() {
    // Number the groups in the order their smallest items come, and count the
    // items in each, so that each group's vector is allocated once.
    constexpr size_t UNSET = numeric_limits<size_t>::max();

    // Here we're going to use "rank" to refer to the order of a group among
    // the list of groups we're returning, rather than the subtree height.
    // 
    // We're going to assign ranks by scanning up all the items and ranking
    // each group when we first see it, so groups come out ranked by the
    // lowest-numbered item they contain.
    
    // This holds the rank for the group headed by each item.
    // It is indexed by group ID, which is also the item number of the group head.
    // In the worst case where nothing has been merged, each item might be a group head, so we allocate slots for all of them.
    vector<size_t> head_group_rank(uf_nodes.size(), UNSET);
    // This is the group rank among returned groups that each item will be put into. 
    vector<size_t> item_group_rank(uf_nodes.size());
    // This is the size of each group by rank.
    vector<size_t> group_size_by_rank;

    
    for (size_t i = 0; i < uf_nodes.size(); i++) {
        // For each item
        // Find the rank of the group headed by the head of its group.
        size_t& rank = head_group_rank[find_group(i)];
        if (rank == UNSET) {
            // This item is the lowest-numbered item in that group.
            // So assign the next available group rank.
            rank = group_size_by_rank.size();
            // And create a counter to track that group's size.
            group_size_by_rank.push_back(0);
        }
        // Remember that this item is in the group with this rank.
        item_group_rank[i] = rank;
        // And increase its size.
        group_size_by_rank[rank]++;
    }

    // Now allocate storage for the actual groups
    vector<vector<size_t>> groups(group_size_by_rank.size());
    for (size_t rank = 0; rank < groups.size(); rank++) {
        groups[rank].reserve(group_size_by_rank[rank]);
    }

    for (size_t i = 0; i < uf_nodes.size(); i++) {
        // Put each item into the group with the right rank.
        groups[item_group_rank[i]].push_back(i);
    }
    return groups;
}

}
