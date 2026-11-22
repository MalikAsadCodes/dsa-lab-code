#include "tree.h"
#define MAX 100

void func::find(node *root, int item, node **par, node **loc)
{
    node *ptr, *ptrsave;
    if (root == NULL)
    {
        *loc = NULL;
        *par = NULL;
        return;
    }
    if (item == root->info)
    {
        *loc = root;
        *par = NULL;
        return;
    }
    if (item < root->info)
        ptr = root->lchild;
    else
        ptr = root->rchild;
    ptrsave = root;
    while (ptr != NULL)
    {
        if (item == ptr->info)
        {
            *loc = ptr;
            *par = ptrsave;
            return;
        }
        ptrsave = ptr;
        if (item < ptr->info)
            ptr = ptr->lchild;
        else
            ptr = ptr->rchild;
    }
    *loc = NULL;
    *par = ptrsave;
}

node* func::insert(node *root, int item)
{
    node *tmp, *parent, *location;
    find(root, item, &parent, &location);
    if (location != NULL)
    {
        location->count++;
        cout << "Item already present. Count of " << item << " is now " << location->count << endl;
        return root;
    }
    tmp = new node;
    tmp->info = item;
    tmp->count = 1;
    tmp->lchild = NULL;
    tmp->rchild = NULL;
    if (parent == NULL)
        root = tmp;
    else if (item < parent->info)
        parent->lchild = tmp;
    else
        parent->rchild = tmp;
    return root;
}

node* func::del(node *root, int item)
{
    node *parent, *location;
    if (root == NULL)
    {
        cout << "Tree empty" << endl;
        return root;
    }
    find(root, item, &parent, &location);
    if (location == NULL)
    {
        cout << "Item not present in tree" << endl;
        return root;
    }
    if (location->count > 1)
    {
        location->count--;
        cout << "One copy deleted. Count of " << item << " is now " << location->count << endl;
        return root;
    }
    if (location->lchild == NULL && location->rchild == NULL)
        root = case_a(root, parent, location);
    if (location->lchild != NULL && location->rchild == NULL)
        root = case_b(root, parent, location);
    if (location->lchild == NULL && location->rchild != NULL)
        root = case_b(root, parent, location);
    if (location->lchild != NULL && location->rchild != NULL)
        root = case_c(root, parent, location);
    delete location;
    cout << item << " deleted" << endl;
    return root;
}

node* func::case_a(node *root, node *par, node *loc)
{
    if (par == NULL)
        root = NULL;
    else if (loc == par->lchild)
        par->lchild = NULL;
    else
        par->rchild = NULL;
    return root;
}

node* func::case_b(node *root, node *par, node *loc)
{
    node *child;
    if (loc->lchild != NULL)
        child = loc->lchild;
    else
        child = loc->rchild;
    if (par == NULL)
        root = child;
    else if (loc == par->lchild)
        par->lchild = child;
    else
        par->rchild = child;
    return root;
}

node* func::case_c(node *root, node *par, node *loc)
{
    node *ptr, *ptrsave, *suc, *parsuc;
    ptrsave = loc;
    ptr = loc->rchild;
    while (ptr->lchild != NULL)
    {
        ptrsave = ptr;
        ptr = ptr->lchild;
    }
    suc = ptr;
    parsuc = ptrsave;
    if (suc->lchild == NULL && suc->rchild == NULL)
        root = case_a(root, parsuc, suc);
    else
        root = case_b(root, parsuc, suc);
    if (par == NULL)
        root = suc;
    else if (loc == par->lchild)
        par->lchild = suc;
    else
        par->rchild = suc;
    suc->lchild = loc->lchild;
    suc->rchild = loc->rchild;
    return root;
}

void func::inorder(node *ptr)
{
    int i;
    if (ptr != NULL)
    {
        inorder(ptr->lchild);
        for (i = 0; i < ptr->count; i++)
            cout << ptr->info << " ";
        inorder(ptr->rchild);
    }
}

void func::nrec_pre(node *ptr)
{
    node *stack[MAX];
    int top;
    top = -1;
    stack[++top] = ptr;
    while (top != -1)
    {
        ptr = stack[top--];
        if (ptr != NULL)
        {
            cout << ptr->info << " ";
            stack[++top] = ptr->rchild;
            stack[++top] = ptr->lchild;
        }
    }
}

void func::nrec_in(node *ptr)
{
    node *stack[MAX];
    int top;
    top = -1;
    while (top != -1 || ptr != NULL)
    {
        if (ptr != NULL)
        {
            stack[++top] = ptr;
            ptr = ptr->lchild;
        }
        else
        {
            ptr = stack[top--];
            cout << ptr->info << " ";
            ptr = ptr->rchild;
        }
    }
}

void func::nrec_post(node *ptr)
{
    node *stack[MAX];
    int flag[MAX];
    int top, top_prev;
    top = -1;
    stack[++top] = NULL;
    flag[top] = 0;
    do
    {
        while (ptr != NULL)
        {
            stack[++top] = ptr;
            flag[top] = 1;
            if (ptr->rchild != NULL)
            {
                stack[++top] = ptr->rchild;
                flag[top] = -1;
            }
            ptr = ptr->lchild;
        }
        top_prev = top;
        ptr = stack[top--];
        while (flag[top_prev] == 1)
        {
            cout << ptr->info << " ";
            top_prev = top;
            ptr = stack[top--];
        }
    } while (ptr != NULL);
}

node* func::insertRev(node *root, int item)
{
    node *tmp, *ptr, *ptrsave;
    ptr = root;
    ptrsave = NULL;
    while (ptr != NULL)
    {
        if (item == ptr->info)
        {
            cout << "Item already present" << endl;
            return root;
        }
        ptrsave = ptr;
        if (item > ptr->info)
            ptr = ptr->lchild;
        else
            ptr = ptr->rchild;
    }
    tmp = new node;
    tmp->info = item;
    tmp->count = 1;
    tmp->lchild = NULL;
    tmp->rchild = NULL;
    if (ptrsave == NULL)
        root = tmp;
    else if (item > ptrsave->info)
        ptrsave->lchild = tmp;
    else
        ptrsave->rchild = tmp;
    return root;
}

node* func::insertStudent(node *root)
{
    node *tmp, *parent, *location;
    int roll;
    cout << "Enter Roll No: ";
    cin >> roll;
    find(root, roll, &parent, &location);
    if (location != NULL)
    {
        cout << "This Roll No already present" << endl;
        return root;
    }
    tmp = new node;
    tmp->info = roll;
    tmp->count = 1;
    tmp->lchild = NULL;
    tmp->rchild = NULL;
    cout << "Enter Name (one word): ";
    cin >> tmp->name;
    cout << "Enter Age: ";
    cin >> tmp->age;
    cout << "Enter Marks: ";
    cin >> tmp->marks;
    if (parent == NULL)
        root = tmp;
    else if (roll < parent->info)
        parent->lchild = tmp;
    else
        parent->rchild = tmp;
    cout << "Record added" << endl;
    return root;
}

void func::searchStudent(node *root)
{
    node *parent, *location;
    int roll;
    cout << "Enter Roll No to search: ";
    cin >> roll;
    find(root, roll, &parent, &location);
    if (location == NULL)
    {
        cout << "Record not present" << endl;
        return;
    }
    cout << "Roll No : " << location->info << endl;
    cout << "Name    : " << location->name << endl;
    cout << "Age     : " << location->age << endl;
    cout << "Marks   : " << location->marks << endl;
}

void func::displayStudents(node *ptr)
{
    if (ptr != NULL)
    {
        displayStudents(ptr->lchild);
        cout << ptr->info << "\t" << ptr->name << "\t" << ptr->age << "\t" << ptr->marks << endl;
        displayStudents(ptr->rchild);
    }
}

void func::showLeaves(node *ptr)
{
    if (ptr != NULL)
    {
        if (ptr->lchild == NULL && ptr->rchild == NULL)
            cout << ptr->info << " ";
        showLeaves(ptr->lchild);
        showLeaves(ptr->rchild);
    }
}

node* func::delLeaves(node *ptr)
{
    if (ptr == NULL)
        return NULL;
    if (ptr->lchild == NULL && ptr->rchild == NULL)
    {
        delete ptr;
        return NULL;
    }
    ptr->lchild = delLeaves(ptr->lchild);
    ptr->rchild = delLeaves(ptr->rchild);
    return ptr;
}

void func::succPred(node *root, int item)
{
    node *ptr, *suc, *pred;
    suc = NULL;
    pred = NULL;
    ptr = root;
    while (ptr != NULL && ptr->info != item)
    {
        if (item < ptr->info)
        {
            suc = ptr;
            ptr = ptr->lchild;
        }
        else
        {
            pred = ptr;
            ptr = ptr->rchild;
        }
    }
    if (ptr == NULL)
    {
        cout << "Item not present in tree" << endl;
        return;
    }
    if (ptr->rchild != NULL)
    {
        suc = ptr->rchild;
        while (suc->lchild != NULL)
            suc = suc->lchild;
    }
    if (ptr->lchild != NULL)
    {
        pred = ptr->lchild;
        while (pred->rchild != NULL)
            pred = pred->rchild;
    }
    if (suc == NULL)
        cout << "Inorder successor  : none" << endl;
    else
        cout << "Inorder successor  : " << suc->info << endl;
    if (pred == NULL)
        cout << "Inorder predecessor: none" << endl;
    else
        cout << "Inorder predecessor: " << pred->info << endl;
}

void func::level(node *ptr, int k)
{
    if (ptr != NULL)
    {
        if (k == 0)
            cout << ptr->info << " ";
        else
        {
            level(ptr->lchild, k - 1);
            level(ptr->rchild, k - 1);
        }
    }
}

void func::leftNodes(node *ptr)
{
    if (ptr != NULL)
    {
        if (ptr->lchild != NULL)
            cout << ptr->lchild->info << " ";
        leftNodes(ptr->lchild);
        leftNodes(ptr->rchild);
    }
}

void func::menu()
{
    node *root, *rroot, *sroot;
    int ch, x;
    root = NULL;
    rroot = NULL;
    sroot = NULL;
    do
    {
        cout << "\n========== TREE LAB ==========" << endl;
        cout << "1.  Q1 Insert value" << endl;
        cout << "2.  Q1 Delete value" << endl;
        cout << "3.  Display tree (inorder)" << endl;
        cout << "4.  Q2 Non recursive traversals" << endl;
        cout << "5.  Q3 Insert in reverse BST" << endl;
        cout << "6.  Q3 Display reverse BST" << endl;
        cout << "7.  Q4 Add student record" << endl;
        cout << "8.  Q4 Search student by Roll No" << endl;
        cout << "9.  Q4 Display all students" << endl;
        cout << "10. Q5 Show and delete terminal nodes" << endl;
        cout << "11. Q6 Inorder successor and predecessor" << endl;
        cout << "12. Q7 Nodes of a level" << endl;
        cout << "13. Q8 All left nodes" << endl;
        cout << "0.  Exit" << endl;
        cout << "Enter choice: ";
        cin >> ch;
        switch (ch)
        {
        case 1:
            cout << "Enter value: ";
            cin >> x;
            root = insert(root, x);
            break;
        case 2:
            cout << "Enter value to delete: ";
            cin >> x;
            root = del(root, x);
            break;
        case 3:
            cout << "Tree: ";
            inorder(root);
            cout << endl;
            break;
        case 4:
            cout << "Preorder : ";
            nrec_pre(root);
            cout << endl;
            cout << "Inorder  : ";
            nrec_in(root);
            cout << endl;
            cout << "Postorder: ";
            nrec_post(root);
            cout << endl;
            break;
        case 5:
            cout << "Enter value: ";
            cin >> x;
            rroot = insertRev(rroot, x);
            break;
        case 6:
            cout << "Reverse BST (inorder, big to small): ";
            inorder(rroot);
            cout << endl;
            break;
        case 7:
            sroot = insertStudent(sroot);
            break;
        case 8:
            searchStudent(sroot);
            break;
        case 9:
            cout << "Roll\tName\tAge\tMarks" << endl;
            displayStudents(sroot);
            break;
        case 10:
            cout << "Terminal nodes: ";
            showLeaves(root);
            cout << endl;
            root = delLeaves(root);
            cout << "Terminal nodes deleted. Tree now: ";
            inorder(root);
            cout << endl;
            break;
        case 11:
            cout << "Enter value: ";
            cin >> x;
            succPred(root, x);
            break;
        case 12:
            cout << "Enter level (root is level 0): ";
            cin >> x;
            cout << "Nodes at level " << x << ": ";
            level(root, x);
            cout << endl;
            break;
        case 13:
            cout << "Left nodes: ";
            leftNodes(root);
            cout << endl;
            break;
        case 0:
            cout << "Bye" << endl;
            break;
        default:
            cout << "Wrong choice" << endl;
        }
    } while (ch != 0);
}
