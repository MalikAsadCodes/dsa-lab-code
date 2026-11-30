#include <iostream>
#include <string>
using namespace std;

// One box (node) of the tree
struct node
{
    int info;        // the value (in Student BST this is the Roll No)
    int count;       // Q1: how many times this value was inserted
    string name;     // Q4 only
    int age;         // Q4 only
    float marks;     // Q4 only
    int balance;     // AVL: height of left subtree - height of right subtree
    node *lchild;    // left child
    node *rchild;    // right child
};

struct func
{
    int type;        // which tree: 1 = Normal, 2 = Reverse (Q3), 3 = Student (Q4)

    // ---------- basic AVL / BST functions (one set for all 3 trees) ----------
    // (recursive: insert (book), preorder, inorder, postorder)
    void find(node *root, int item, node **par, node **loc);
    node* insert(node *pptr, int item, int *ht_inc);
    void search(node *root, int item);
    node* del(node *root, int item);
    node* case_a(node *root, node *par, node *loc);
    node* case_b(node *root, node *par, node *loc);
    node* rotate(node *pptr);
    void preorder(node *ptr);
    void inorder(node *ptr);
    void postorder(node *ptr);

    // ---------- Q2 ----------
    void nrec_pre(node *ptr);
    void nrec_in(node *ptr);
    void nrec_post(node *ptr);

    // ---------- Q4 ----------
    void displayStudents(node *ptr);

    // ---------- Q5 to Q8 ----------
    void showLeaves(node *ptr);
    node* delLeaves(node *root);
    void succPred(node *root, int item);
    void level(node *ptr, int k);
    void leftNodes(node *ptr);

    // ---------- menus ----------
    node* treeMenu(node *root);
    void menu();
};
