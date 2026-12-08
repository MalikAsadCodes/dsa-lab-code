#ifndef HEAP_H
#define HEAP_H

#include <iostream>

using namespace std;

// One box of the list. Node number k of the list plays the part of arr[k].
struct node
{
    int info;
    node *link;
};

// Max heap stored in a singly linked list, in the same order as the array:
// first node = root (arr[0]), then level by level, left to right.
// Children of node k are nodes 2k+1 and 2k+2. Parent of node k is node (k-1)/2.
struct func
{
    node *start;       // first node of the list = root of the heap
    int n;             // number of nodes in the heap

    node* getnode(int k);
    void insert(int num, int loc);
    void del(int num);
    void display();

    // Menu
    void menu();
};

#endif
