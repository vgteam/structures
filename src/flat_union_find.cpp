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

FlatUnionFind::FlatUnionFind(size_t size) : entries(size) {
    for (size_t i = 0; i < size; i++) {
        entries[i].parent = i;
        entries[i].rank = 0;
    }
}

size_t FlatUnionFind::size() const {
    return entries.size();
}

vector<vector<size_t>> FlatUnionFind::all_groups() {
    // Number the groups in the order their smallest items come, and count the
    // items in each, so that each group's vector is allocated once.
    const size_t unnumbered = numeric_limits<size_t>::max();
    vector<size_t> number_of_head(entries.size(), unnumbered);
    vector<size_t> group_number(entries.size());
    vector<size_t> group_sizes;
    for (size_t i = 0; i < entries.size(); i++) {
        size_t& number = number_of_head[find_group(i)];
        if (number == unnumbered) {
            number = group_sizes.size();
            group_sizes.push_back(0);
        }
        group_number[i] = number;
        group_sizes[number]++;
    }
    vector<vector<size_t>> groups(group_sizes.size());
    for (size_t number = 0; number < groups.size(); number++) {
        groups[number].reserve(group_sizes[number]);
    }
    for (size_t i = 0; i < entries.size(); i++) {
        groups[group_number[i]].push_back(i);
    }
    return groups;
}

}
