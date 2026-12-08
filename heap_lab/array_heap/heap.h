#ifndef HEAP_H
#define HEAP_H

#include <iostream>

using namespace std;

#define MAX 100    // size of the heap array

// Max heap stored in an array (book: Data Structures through C in Depth, p.263-272)
// Root is arr[0]. Children of arr[k] are arr[2k+1] and arr[2k+2].
// Parent of arr[k] is arr[(k-1)/2].
struct func
{
    int arr[MAX];
    int n;             // number of nodes in the heap

    void insert(int num, int loc);
    void del(int num);
    void display();

    // Menu
    void menu();
};

#endif
