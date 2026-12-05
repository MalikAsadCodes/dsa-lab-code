#ifndef TREE_H
#define TREE_H

#include <iostream>
#include <string>

using namespace std;

// One box (node) of the tree
struct node
{
    int info;
    int count;
    string name;
    int age;
    float marks;
    int balance;       // height of left subtree - height of right subtree
    node *lchild;
    node *rchild;
};

struct func
{
    int type;          // 1 = Normal, 2 = Reverse, 3 = Student

    // Basic BST / AVL functions
    void find(node *root, int item, node **par, node **loc);

    node* insert(node *root, int item);
    node* insert(node *root, int item, int *ht_inc);

    node* del(node *root, int item);
    node* del(node *root, int item, int *ht_dec);

    node* case_a(node *root, node *par, node *loc);
    node* case_b(node *root, node *par, node *loc);
    node* case_c(node *root, int *ht_dec);

    void balance(node *&pptr, int side, int *ht_inc, int operation);

    void preorder(node *ptr);
    void inorder(node *ptr);
    void postorder(node *ptr);

    // Q2
    void nrec_pre(node *ptr);
    void nrec_in(node *ptr);
    void nrec_post(node *ptr);

    // Q4
    void displayStudents(node *ptr);

    // Q5 to Q8
    void showLeaves(node *ptr);
    node* delLeaves(node *root);
    void succPred(node *root, int item);
    void level(node *ptr, int k);
    void leftNodes(node *ptr);

    // Menus
    node* treeMenu(node *root);
    void menu();
    node* delRange(node *root, int low, int high);
};

#endif
