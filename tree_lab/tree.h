#include <iostream>
#include <string>
using namespace std;

struct node
{
    int info;
    int count;
    string name;
    int age;
    float marks;
    node *lchild;
    node *rchild;
};

struct func
{
    void find(node *root, int item, node **par, node **loc);
    node* insert(node *root, int item);
    node* del(node *root, int item);
    node* case_a(node *root, node *par, node *loc);
    node* case_b(node *root, node *par, node *loc);
    node* case_c(node *root, node *par, node *loc);
    void inorder(node *ptr);
    void nrec_pre(node *ptr);
    void nrec_in(node *ptr);
    void nrec_post(node *ptr);
    node* insertRev(node *root, int item);
    node* insertStudent(node *root);
    void searchStudent(node *root);
    void displayStudents(node *ptr);
    void showLeaves(node *ptr);
    node* delLeaves(node *ptr);
    void succPred(node *root, int item);
    void level(node *ptr, int k);
    void leftNodes(node *ptr);
    void menu();
};
