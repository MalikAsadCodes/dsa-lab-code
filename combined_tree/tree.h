#ifndef TREE_H
#define TREE_H

#include <iostream>
#include <string>
using namespace std;

// =====================================================
// HOW THIS PROJECT USES ABSTRACTION AND POLYMORPHISM (viva notes)
// -----------------------------------------------------
// NODES (abstraction):
//   "node" has only what every tree needs: info, count, lchild, rchild.
//   Extra data is kept only in the node of the tree that needs it:
//     studentNode = node + name, age, marks          (Student BST and Student AVL)
//     heapNode    = node + link                      (heap list)
//     huffNode    = node + symbol, parent, link, next   (Huffman)
//   A Normal or Reverse tree makes plain nodes, so it carries no extra data.
//
// TREES (polymorphism):
//   "binaryTree" is the BASE struct. "= 0" functions have no code in the base:
//   every tree writes its own. The others are written once, in the base.
//     bst      : binaryTree
//     avl      : bst          (insert = BST insert + balance, del = BST del + balance)
//     heap     : binaryTree   (one code for Max and Min heap)
//     huffman  : binaryTree
//   func keeps 4 BASE pointers. all[ch - 1]->menu() runs the menu of the
//   REAL object while the program runs: RUN-TIME polymorphism.
// =====================================================

#define MAX 100    // size of the stack and queue arrays

// ======================= NODES =======================

struct node
{
    int info;        // value / Roll No / heap value / Huffman weight
    int count;       // Q1: how many times the value was inserted
    node *lchild;
    node *rchild;

    virtual ~node() { }   // lets delete free a derived node (with its name string) fully
};

struct studentNode : public node
{
    string name;
    int age;
    float marks;
};

struct heapNode : public node
{
    heapNode *link;  // next node of the list (node k plays the part of arr[k])
};

struct huffNode : public node
{
    char symbol;
    huffNode *parent;    // to go from a leaf up to the root
    huffNode *link;      // list of all symbols, in the order they were inserted
    huffNode *next;      // working list while the tree is built
};

// ======================= TREES =======================

struct binaryTree
{
    node *root = NULL;
    int type = 0;        // BST / AVL: 1 Normal, 2 Reverse, 3 Student.  Heap: 1 Max, 2 Min.  0 = not chosen yet

    // ----- every tree writes its own -----
    virtual void insert(int item) = 0;
    virtual void del(int item) = 0;
    virtual void display() = 0;
    virtual void menu() = 0;

    // ----- same code for every tree that uses them, written once here -----
    virtual void find(int item, node **par, node **loc);
    virtual void search(int item);
    virtual node* case_a(node *root, node *par, node *loc);
    virtual node* case_b(node *root, node *par, node *loc);
    virtual node* case_c(node *root, node *par, node *loc);
    virtual void preorder(node *ptr);
    virtual void inorder(node *ptr);
    virtual void postorder(node *ptr);
    virtual void nrec_pre(node *ptr);
    virtual void nrec_in(node *ptr);
    virtual void nrec_post(node *ptr);
    virtual void showLeaves(node *ptr);
    virtual void delLeaves();
    virtual void succPred(int item);
    virtual void level(node *ptr, int k);
    virtual void leftNodes(node *ptr);
};

struct bst : public binaryTree
{
    void insert(int item);
    void del(int item);
    void display();
    void menu();

    void delRange(int low, int high);
};

struct avl : public bst
{
    void insert(int item);           // BST insert, then balance
    void del(int item);              // BST delete, then balance

    int balance(node *&ptr);         // finds heights bottom-up, rotates the pivot, returns the height
};

struct heap : public binaryTree
{
    int n = 0;           // number of nodes in the heap

    void insert(int item);
    void del(int item);
    void display();
    void menu();

    heapNode* getnode(int k);
    void heapSort();
};

struct huffman : public binaryTree
{
    void insert(int item);   // item = weight, the symbol is asked inside (like the Student insert)
    void del(int item);      // item = the symbol to remove
    void display();          // generate the codes + display them
    void menu();
};

struct func
{
    binaryTree *all[4] = {NULL};
    void menu();
};

#endif
