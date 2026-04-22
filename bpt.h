#ifndef BPT_H
#define BPT_H

#include <string>
#include <vector>
#include <fstream>
#include <algorithm>
#include <cstring>

const int MAX_KEYS = 128;  // Maximum keys per node
const int MIN_KEYS = 64;   // Minimum keys per node (except root)

struct BPTNode {
    bool is_leaf;
    int key_count;
    int keys[MAX_KEYS];
    char indices[MAX_KEYS][65];  // Store indices as strings
    int children[MAX_KEYS + 1];  // For internal nodes
    int next_leaf;  // For leaf nodes (right sibling)
    int prev_leaf;  // For leaf nodes (left sibling)

    BPTNode() : is_leaf(true), key_count(0), next_leaf(-1), prev_leaf(-1) {
        memset(children, -1, sizeof(children));
        memset(keys, 0, sizeof(keys));
        memset(indices, 0, sizeof(indices));
    }
};

class BPTree {
private:
    std::string filename;
    std::fstream file;
    int root_pos;
    int node_count;

    // File operations
    int allocate_node();
    void write_node(int pos, const BPTNode& node);
    void read_node(int pos, BPTNode& node);

    // B+ tree operations
    void insert_internal(int key, const std::string& index, int pos, BPTNode& node);
    void split_leaf(BPTNode& leaf, int leaf_pos);
    void split_internal(BPTNode& internal, int internal_pos);
    void delete_from_leaf(BPTNode& leaf, int leaf_pos, int key, const std::string& index);
    void delete_from_internal(BPTNode& internal, int internal_pos, int key, const std::string& index);
    void borrow_from_prev_leaf(BPTNode& leaf, int leaf_pos);
    void borrow_from_next_leaf(BPTNode& leaf, int leaf_pos);
    void merge_leaf(BPTNode& leaf, int leaf_pos, BPTNode& next_node, int next_pos);
    void merge_internal(BPTNode& internal, int internal_pos, BPTNode& next_node, int next_pos);

public:
    BPTree(const std::string& filename);
    ~BPTree();

    void insert(const std::string& index, int value);
    void remove(const std::string& index, int value);
    std::vector<int> find(const std::string& index);

    void print_tree();  // For debugging
};

#endif