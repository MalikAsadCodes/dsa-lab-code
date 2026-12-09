#ifndef HUFFMAN_H
#define HUFFMAN_H

#include <iostream>

using namespace std;

// One node of the Huffman tree.
// A leaf (external node) holds a symbol; an internal node holds only a weight.
struct node
{
    char symbol;
    int weight;
    node *left;     // bit 0
    node *right;    // bit 1
    node *parent;   // used to read the code from a leaf up to the root
    node *link;     // list of all leaves, in the order they were inserted
    node *next;     // working list of trees used while building
};

struct func
{
    node *start;    // first leaf in the list of symbols
    int n;          // number of symbols

    void insert(char sym, int w);
    void gencode();

    // Menu
    void menu();
};

#endif
