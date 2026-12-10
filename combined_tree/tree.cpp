#include "tree.h"

// =====================================================
// ===================== MAIN MENU =====================
// =====================================================
// all[i] has the BASE type binaryTree*, but points to a DERIVED object.

void func::menu()
{
    int ch;

    all[0] = new bst;
    all[1] = new avl;
    all[2] = new heap;
    all[3] = new huffman;

    do
    {
        cout << "\n========== MAIN MENU ==========" << endl;
        cout << "1. BST" << endl;
        cout << "2. AVL tree" << endl;
        cout << "3. Heap" << endl;
        cout << "4. Huffman coding" << endl;
        cout << "0. Exit" << endl;
        cout << "Enter choice: ";
        cin >> ch;

        // THE POLYMORPHISM LINE: all[ch - 1] is a binaryTree*, but menu() is
        // virtual, so the menu of the REAL object runs.
        if (ch >= 1 && ch <= 4)
            all[ch - 1]->menu();
        else if (ch != 0)
            cout << "Wrong choice" << endl;
    } while (ch != 0);
}

// =====================================================
//   BASE: BASIC SEARCH TREE FUNCTIONS (BST and AVL)
// =====================================================

// find(): looks for item.
// *loc = node of item (NULL if not found)
// *par = parent of that node (or last node passed)
//   Normal and Student tree: smaller goes left
//   Reverse tree (Q3):       bigger goes left
void binaryTree::find(int item, node **par, node **loc)
{
    node *ptr, *ptrsave;

    if (root == NULL)           // tree empty
    {
        *loc = NULL;
        *par = NULL;
        return;
    }
    if (item == root->info)     // item is at root
    {
        *loc = root;
        *par = NULL;
        return;
    }

    // first step from root
    if (type == 2)              // Reverse: bigger goes left
    {
        if (item > root->info)
            ptr = root->lchild;
        else
            ptr = root->rchild;
    }
    else                        // Normal / Student: smaller goes left
    {
        if (item < root->info)
            ptr = root->lchild;
        else
            ptr = root->rchild;
    }
    ptrsave = root;

    while (ptr != NULL)
    {
        if (item == ptr->info)  // found
        {
            *loc = ptr;
            *par = ptrsave;
            return;
        }
        ptrsave = ptr;
        if (type == 2)          // Reverse
        {
            if (item > ptr->info)
                ptr = ptr->lchild;
            else
                ptr = ptr->rchild;
        }
        else                    // Normal / Student
        {
            if (item < ptr->info)
                ptr = ptr->lchild;
            else
                ptr = ptr->rchild;
        }
    }
    *loc = NULL;                // not found
    *par = ptrsave;
}

// search(): tells if item is in the tree.
// Student tree shows the full record (Q4).
void binaryTree::search(int item)
{
    node *parent, *location;
    studentNode *s;
    find(item, &parent, &location);
    if (location == NULL)
    {
        cout << "Item not present in tree" << endl;
        return;
    }
    if (type == 3)
    {
        s = (studentNode *)location;    // in a Student tree every node is a studentNode
        cout << "Roll No : " << s->info << endl;
        cout << "Name    : " << s->name << endl;
        cout << "Age     : " << s->age << endl;
        cout << "Marks   : " << s->marks << endl;
    }
    else
        cout << item << " is present in tree (count = " << location->count << ")" << endl;
}

// case_a(): node has no child
node* binaryTree::case_a(node *root, node *par, node *loc)
{
    if (par == NULL)            // node is root
        root = NULL;
    else if (loc == par->lchild)
        par->lchild = NULL;
    else
        par->rchild = NULL;
    return root;
}

// case_b(): node has one child
node* binaryTree::case_b(node *root, node *par, node *loc)
{
    node *child;
    if (loc->lchild != NULL)
        child = loc->lchild;
    else
        child = loc->rchild;

    if (par == NULL)            // node is root
        root = child;
    else if (loc == par->lchild)
        par->lchild = child;
    else
        par->rchild = child;
    return root;
}

// case_c(): node has two children.
// Inorder successor (leftmost node of right subtree) takes its place.
node* binaryTree::case_c(node *root, node *par, node *loc)
{
    node *ptr, *ptrsave, *suc, *parsuc;

    ptrsave = loc;              // find inorder successor
    ptr = loc->rchild;
    while (ptr->lchild != NULL)
    {
        ptrsave = ptr;
        ptr = ptr->lchild;
    }
    suc = ptr;
    parsuc = ptrsave;

    if (suc->lchild == NULL && suc->rchild == NULL)     // remove successor from old place
        root = case_a(root, parsuc, suc);
    else
        root = case_b(root, parsuc, suc);

    if (par == NULL)            // put successor in place of deleted node
        root = suc;
    else if (loc == par->lchild)
        par->lchild = suc;
    else
        par->rchild = suc;
    suc->lchild = loc->lchild;
    suc->rchild = loc->rchild;
    return root;
}

// =====================================================
//        BASE: TRAVERSALS (only these 3 are recursive)
// =====================================================

void binaryTree::preorder(node *ptr)      // root, left, right
{
    if (ptr != NULL)
    {
        cout << ptr->info << " ";
        preorder(ptr->lchild);
        preorder(ptr->rchild);
    }
}

void binaryTree::inorder(node *ptr)       // left, root, right
{
    if (ptr != NULL)
    {
        inorder(ptr->lchild);
        cout << ptr->info << " ";
        inorder(ptr->rchild);
    }
}

void binaryTree::postorder(node *ptr)     // left, right, root
{
    if (ptr != NULL)
    {
        postorder(ptr->lchild);
        postorder(ptr->rchild);
        cout << ptr->info << " ";
    }
}

// =====================================================
//         Q2: NON-RECURSIVE TRAVERSALS (BOOK)
// =====================================================

void binaryTree::nrec_pre(node *ptr)
{
    node *stack[MAX];
    int top;
    top = -1;
    stack[++top] = ptr;                 // push root
    while (top != -1)
    {
        ptr = stack[top--];             // pop
        if (ptr != NULL)
        {
            cout << ptr->info << " ";
            stack[++top] = ptr->rchild; // push right
            stack[++top] = ptr->lchild; // push left
        }
    }
}

void binaryTree::nrec_in(node *ptr)
{
    node *stack[MAX];
    int top;
    top = -1;
    while (top != -1 || ptr != NULL)
    {
        if (ptr != NULL)
        {
            stack[++top] = ptr;         // push and go left
            ptr = ptr->lchild;
        }
        else
        {
            ptr = stack[top--];         // pop, print, go right
            cout << ptr->info << " ";
            ptr = ptr->rchild;
        }
    }
}

// flag 1 = node (print later), flag -1 = right child (visit first)
void binaryTree::nrec_post(node *ptr)
{
    node *stack[MAX];
    int flag[MAX];
    int top, top_prev;
    top = -1;
    stack[++top] = NULL;
    flag[top] = 0;                      // book misses this line; without it the program can crash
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

// =====================================================
//               Q5 TO Q8 (all iterative)
// =====================================================

// Q5: print terminal nodes (no children). Same technique as nrec_pre.
void binaryTree::showLeaves(node *ptr)
{
    node *stack[MAX];
    int top;
    top = -1;
    stack[++top] = ptr;                 // push root
    while (top != -1)
    {
        ptr = stack[top--];             // pop
        if (ptr != NULL)
        {
            if (ptr->lchild == NULL && ptr->rchild == NULL)
                cout << ptr->info << " ";
            stack[++top] = ptr->rchild; // push right
            stack[++top] = ptr->lchild; // push left
        }
    }
}

// Q5: delete terminal nodes.
// Look at each node's children. If a child is a leaf, delete it
// and make the parent's pointer NULL. If not, push it to check later.
void binaryTree::delLeaves()
{
    node *stack[MAX];
    node *ptr, *child;
    int top;

    if (root == NULL)                   // tree empty
        return;
    if (root->lchild == NULL && root->rchild == NULL)   // root is the only node
    {
        delete root;
        root = NULL;
        return;
    }

    top = -1;
    stack[++top] = root;
    while (top != -1)
    {
        ptr = stack[top--];

        child = ptr->lchild;            // check left child
        if (child != NULL)
        {
            if (child->lchild == NULL && child->rchild == NULL)
            {
                delete child;
                ptr->lchild = NULL;
            }
            else
                stack[++top] = child;
        }

        child = ptr->rchild;            // check right child
        if (child != NULL)
        {
            if (child->lchild == NULL && child->rchild == NULL)
            {
                delete child;
                ptr->rchild = NULL;
            }
            else
                stack[++top] = child;
        }
    }
}


// Q6: inorder successor and predecessor
// (next and previous node in inorder traversal)
void binaryTree::succPred(int item)
{
    node *ptr, *suc, *pred;
    suc = NULL;
    pred = NULL;
    ptr = root;
    while (ptr != NULL && ptr->info != item)
    {
        if (type == 2)                  // Reverse: bigger goes left
        {
            if (item > ptr->info)
            {
                suc = ptr;              // going left: may be successor
                ptr = ptr->lchild;
            }
            else
            {
                pred = ptr;             // going right: may be predecessor
                ptr = ptr->rchild;
            }
        }
        else                            // Normal / Student: smaller goes left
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
    }
    if (ptr == NULL)
    {
        cout << "Item not present in tree" << endl;
        return;
    }
    if (ptr->rchild != NULL)            // leftmost of right subtree
    {
        suc = ptr->rchild;
        while (suc->lchild != NULL)
            suc = suc->lchild;
    }
    if (ptr->lchild != NULL)            // rightmost of left subtree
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

// Q7: nodes of level k (root is level 0).
// Book's level order traversal with a queue.
// lev[] keeps the level of each node in the queue.
// Only real children go in the queue (not NULL), so que[MAX] holds MAX nodes.
void binaryTree::level(node *ptr, int k)
{
    node *que[MAX];
    int lev[MAX];
    int front, rear, l;

    if (ptr == NULL)
        return;
    front = 0;
    rear = 0;
    que[rear] = ptr;                    // insert root in queue
    lev[rear] = 0;                      // root is level 0
    while (front <= rear)               // loop until queue is empty
    {
        l = lev[front];
        ptr = que[front++];             // delete from queue
        if (l == k)
            cout << ptr->info << " ";
        if (ptr->lchild != NULL)        // children are one level down
        {
            que[++rear] = ptr->lchild;
            lev[rear] = l + 1;
        }
        if (ptr->rchild != NULL)
        {
            que[++rear] = ptr->rchild;
            lev[rear] = l + 1;
        }
    }
}

// Q8: every node that is a left child. Same technique as nrec_pre.
void binaryTree::leftNodes(node *ptr)
{
    node *stack[MAX];
    int top;
    top = -1;
    stack[++top] = ptr;                 // push root
    while (top != -1)
    {
        ptr = stack[top--];             // pop
        if (ptr != NULL)
        {
            if (ptr->lchild != NULL)
                cout << ptr->lchild->info << " ";
            stack[++top] = ptr->rchild; // push right
            stack[++top] = ptr->lchild; // push left
        }
    }
}


// =====================================================
//                         BST
// =====================================================

// insert(): one insert for all 3 BSTs.
//   Normal / Reverse: a duplicate only increases count (Q1)
//   Student: Roll No must be unique; the student node asks its own data (Q4)
void bst::insert(int item)
{
    node *tmp, *parent, *location;
    studentNode *s;
    find(item, &parent, &location);
    if (location != NULL)               // already in tree
    {
        if (type == 3)
        {
            cout << "This Roll No already present" << endl;
            return;
        }
        location->count++;
        cout << "Item already present. Count of " << item << " is now " << location->count << endl;
        return;
    }

    if (type == 3)                      // only the Student tree makes student nodes
    {
        s = new studentNode;
        cout << "Enter Name (one word): ";
        cin >> s->name;
        cout << "Enter Age: ";
        cin >> s->age;
        cout << "Enter Marks: ";
        cin >> s->marks;
        tmp = s;
    }
    else
        tmp = new node;
    tmp->info = item;
    tmp->count = 1;
    tmp->lchild = NULL;
    tmp->rchild = NULL;

    if (parent == NULL)                 // tree was empty
        root = tmp;
    else if (type == 2)                 // Reverse: bigger goes left
    {
        if (item > parent->info)
            parent->lchild = tmp;
        else
            parent->rchild = tmp;
    }
    else                                // Normal / Student: smaller goes left
    {
        if (item < parent->info)
            parent->lchild = tmp;
        else
            parent->rchild = tmp;
    }
}

// del(): one delete for all 3 BSTs.
// Q1: if count is more than 1, only count goes down.
void bst::del(int item)
{
    node *parent, *location;
    if (root == NULL)
    {
        cout << "Tree empty" << endl;
        return;
    }
    find(item, &parent, &location);
    if (location == NULL)
    {
        cout << "Item not present in tree" << endl;
        return;
    }
    if (location->count > 1)
    {
        location->count--;
        cout << "One copy deleted. Count of " << item << " is now " << location->count << endl;
        return;
    }
    if (location->lchild == NULL && location->rchild == NULL)   // no child
        root = case_a(root, parent, location);
    if (location->lchild != NULL && location->rchild == NULL)   // only left child
        root = case_b(root, parent, location);
    if (location->lchild == NULL && location->rchild != NULL)   // only right child
        root = case_b(root, parent, location);
    if (location->lchild != NULL && location->rchild != NULL)   // two children
        root = case_c(root, parent, location);
    delete location;
    cout << item << " deleted" << endl;
}

// display(): every node in inorder (iterative, same technique as nrec_in).
//   Normal / Reverse: value and its count (Q1)
//   Student: the full record (Q4), so students come in Roll No order
void bst::display()
{
    node *stack[MAX];
    node *ptr;
    studentNode *s;
    int top;

    if (root == NULL)
    {
        cout << "Tree is empty" << endl;
        return;
    }
    if (type == 3)
        cout << "Roll\tName\tAge\tMarks" << endl;
    else
        cout << "Value\tCount" << endl;

    top = -1;
    ptr = root;
    while (top != -1 || ptr != NULL)
    {
        if (ptr != NULL)
        {
            stack[++top] = ptr;         // push and go left
            ptr = ptr->lchild;
        }
        else
        {
            ptr = stack[top--];         // pop, print, go right
            if (type == 3)
            {
                s = (studentNode *)ptr;
                cout << s->info << "\t" << s->name << "\t" << s->age << "\t" << s->marks << endl;
            }
            else
                cout << ptr->info << "\t" << ptr->count << endl;
            ptr = ptr->rchild;
        }
    }
}

// delRange(): delete every value from low to high.
// del() is virtual: in an AVL tree the AVL del runs, so the tree stays balanced.
void bst::delRange(int low, int high)
{
    node *ptr;

    while (root != NULL)
    {
        // find one node whose value is inside the range
        ptr = root;
        while (ptr != NULL)
        {
            if (ptr->info >= low && ptr->info <= high)
                break;
            if (type == 2)              // Reverse: bigger values are on the left
            {
                if (ptr->info < low)
                    ptr = ptr->lchild;
                else
                    ptr = ptr->rchild;
            }
            else                        // Normal / Student
            {
                if (ptr->info < low)
                    ptr = ptr->rchild;
                else
                    ptr = ptr->lchild;
            }
        }
        if (ptr == NULL)                // no value in the range is left
            break;
        del(ptr->info);
    }
}

// One menu for the BST and the AVL tree (avl uses this menu too).
// insert() and del() are virtual: in the AVL tree the AVL versions run.
void bst::menu()
{
    int ch, x, low, high;

    // first time here: choose the kind of tree
    while (type < 1 || type > 3)
    {
        cout << "\n1. Normal  2. Reverse (Q3)  3. Student (Q4)" << endl;
        cout << "Choose the kind of tree: ";
        cin >> type;
    }

    do
    {
        cout << "\n----- TREE MENU -----" << endl;
        cout << "1.  Insert" << endl;
        cout << "2.  Delete" << endl;
        cout << "3.  Search" << endl;
        cout << "4.  Display (Q1 counts / Q4 students)" << endl;
        cout << "5.  Preorder" << endl;
        cout << "6.  Inorder" << endl;
        cout << "7.  Postorder" << endl;
        cout << "8.  Q2 Non-recursive traversals" << endl;
        cout << "9.  Q5 Show + delete terminal nodes" << endl;
        cout << "10. Q6 Successor / predecessor" << endl;
        cout << "11. Q7 Nodes of a level" << endl;
        cout << "12. Q8 Left nodes" << endl;
        cout << "13. Delete values in a range" << endl;
        cout << "0.  Back" << endl;
        cout << "Enter choice: ";
        cin >> ch;
        switch (ch)
        {
        case 1:
            cout << "Enter value (Roll No for students): ";
            cin >> x;
            insert(x);
            break;
        case 2:
            cout << "Enter value (Roll No for students): ";
            cin >> x;
            del(x);
            break;
        case 3:
            cout << "Enter value (Roll No for students): ";
            cin >> x;
            search(x);
            break;
        case 4:
            display();
            break;
        case 5:
            preorder(root);
            cout << endl;
            break;
        case 6:
            inorder(root);
            cout << endl;
            break;
        case 7:
            postorder(root);
            cout << endl;
            break;
        case 8:
            cout << "Preorder : ";
            nrec_pre(root);
            cout << endl << "Inorder  : ";
            nrec_in(root);
            cout << endl << "Postorder: ";
            nrec_post(root);
            cout << endl;
            break;
        case 9:
            cout << "Terminal nodes: ";
            showLeaves(root);
            cout << endl;
            delLeaves();
            cout << "Deleted. Tree now: ";
            inorder(root);
            cout << endl;
            break;
        case 10:
            cout << "Enter value (Roll No for students): ";
            cin >> x;
            succPred(x);
            break;
        case 11:
            cout << "Enter level (root is level 0): ";
            cin >> x;
            level(root, x);
            cout << endl;
            break;
        case 12:
            leftNodes(root);
            cout << endl;
            break;
        case 13:
            cout << "Enter lower limit: ";
            cin >> low;
            cout << "Enter upper limit: ";
            cin >> high;
            delRange(low, high);
            break;
        case 0:
            break;
        default:
            cout << "Wrong choice" << endl;
        }
    } while (ch != 0);
}

// =====================================================
//                         AVL
// =====================================================

// insert(): the BST insert puts the node in its place (all its checks too),
// then balance() fixes the tree if it became unbalanced.
void avl::insert(int item)
{
    bst::insert(item);
    balance(root);
}

// del(): the BST delete removes the node (case_a, case_b or case_c),
// then balance() fixes the tree if it became unbalanced.
void avl::del(int item)
{
    bst::del(item);
    balance(root);
}

// balance(): goes through the tree bottom-up, like postorder.
// For every node: first its two subtrees are fixed and their heights found,
// then balance = height of left - height of right.
// If the balance is +2 or -2 the node is the PIVOT and we rotate (Ma'am's 4 rotations).
// Returns the height of the subtree.
// ptr is a reference (node *&), so when a rotation puts a new node on top,
// the parent's pointer (or root) changes too.
int avl::balance(node *&ptr)
{
    node *aptr, *bptr;
    int lh, rh;

    if (ptr == NULL)
        return 0;
    lh = balance(ptr->lchild);          // height of left subtree
    rh = balance(ptr->rchild);          // height of right subtree

    if (lh - rh == 2)                   // left side too tall: pivot
    {
        aptr = ptr->lchild;             // A = left child of the pivot
        if (balance(aptr->lchild) < balance(aptr->rchild))   // A leans right: zig-zag
        {
            cout << "Left to Right rotation at " << ptr->info << endl;
            bptr = aptr->rchild;        // first B goes up above A
            aptr->rchild = bptr->lchild;
            bptr->lchild = aptr;
            ptr->lchild = bptr;
            aptr = bptr;
        }
        else
            cout << "Left to Left rotation at " << ptr->info << endl;
        ptr->lchild = aptr->rchild;     // A's right subtree moves to the pivot's left
        aptr->rchild = ptr;             // pivot comes down to the right of A
        ptr = aptr;                     // A goes up
        return balance(ptr);            // height of the new subtree
    }
    if (rh - lh == 2)                   // right side too tall: pivot
    {
        aptr = ptr->rchild;             // A = right child of the pivot
        if (balance(aptr->lchild) > balance(aptr->rchild))   // A leans left: zig-zag
        {
            cout << "Right to Left rotation at " << ptr->info << endl;
            bptr = aptr->lchild;        // first B goes up above A
            aptr->lchild = bptr->rchild;
            bptr->rchild = aptr;
            ptr->rchild = bptr;
            aptr = bptr;
        }
        else
            cout << "Right to Right rotation at " << ptr->info << endl;
        ptr->rchild = aptr->lchild;     // A's left subtree moves to the pivot's right
        aptr->lchild = ptr;             // pivot comes down to the left of A
        ptr = aptr;                     // A goes up
        return balance(ptr);
    }

    if (lh > rh)                        // height = taller subtree + 1
        return lh + 1;
    return rh + 1;
}

// =====================================================
//          HEAP (SINGLY LINKED LIST, MAX AND MIN)
// =====================================================
// Node k of the list plays the part of arr[k].
// Children of node k are nodes 2k+1 and 2k+2. Parent of node k is node (k-1)/2.
// type 1 = Max heap (parent >= children), type 2 = Min heap (parent <= children).

// getnode(): walk k links from the first node and return node k (book: arr[k])
heapNode* heap::getnode(int k)
{
    heapNode *ptr;
    int count;

    ptr = (heapNode *)root;
    for (count = 0; count < k; count++)
        ptr = ptr->link;
    return ptr;
}

// insert(): add a new node at the end of the list (book: loc = n).
// Then every parent that should be below item moves down one level,
// and item goes in the place that is left.
void heap::insert(int item)
{
    int loc, par;
    heapNode *tmp, *pptr;

    tmp = new heapNode;
    tmp->info = item;
    tmp->count = 1;
    tmp->lchild = NULL;
    tmp->rchild = NULL;
    tmp->link = NULL;
    if (root == NULL)                   // list empty
        root = tmp;
    else
        getnode(n - 1)->link = tmp;     // after the last node
    loc = n;
    n = n + 1;

    while (loc > 0)
    {
        par = (loc - 1) / 2;
        pptr = getnode(par);
        if (type == 1 && item <= pptr->info)   // Max heap: parent is bigger, place found
            break;
        if (type == 2 && item >= pptr->info)   // Min heap: parent is smaller, place found
            break;
        getnode(loc)->info = pptr->info;       // arr[loc] = arr[par]
        loc = par;
    }
    getnode(loc)->info = item;
}

// del(): find item, put the last node's value in its place, remove the last node.
// Then the moved value goes up (if it beats its parent) or down.
void heap::del(int item)
{
    int i, loc, par, left, child, num, temp;
    heapNode *ptr, *last, *pptr, *cptr, *rptr;

    if (n == 0)
    {
        cout << "Heap is empty" << endl;
        return;
    }
    ptr = (heapNode *)root;
    for (i = 0; i < n; i++)
    {
        if (ptr->info == item)
            break;
        ptr = ptr->link;
    }
    if (i == n)                         // loop finished without finding item
    {
        cout << item << " not found in heap" << endl;
        return;
    }

    last = getnode(n - 1);
    ptr->info = last->info;             // arr[i] = arr[n-1]
    if (n == 1)                         // only one node in the list
        root = NULL;
    else
        getnode(n - 2)->link = NULL;    // second last node becomes the last
    delete last;
    n = n - 1;
    cout << item << " deleted" << endl;
    if (i == n)                         // the last node was deleted, nothing to fix
        return;

    // 1. move up, like insert, while the value beats its parent
    num = ptr->info;
    loc = i;
    while (loc > 0)
    {
        par = (loc - 1) / 2;
        pptr = getnode(par);
        if (type == 1 && num <= pptr->info)
            break;
        if (type == 2 && num >= pptr->info)
            break;
        getnode(loc)->info = pptr->info;
        loc = par;
    }
    getnode(loc)->info = num;
    if (loc != i)                       // it went up, so the heap is fixed
        return;

    // 2. otherwise move down: swap with the bigger child (Max) or smaller child (Min)
    left = 2 * i + 1;
    while (left < n)                    // node i has a left child
    {
        child = left;
        cptr = getnode(left);
        if (left + 1 < n)               // node i has a right child too
        {
            rptr = cptr->link;          // right child comes just after the left child
            if (type == 1 && rptr->info > cptr->info)
            {
                child = left + 1;
                cptr = rptr;
            }
            if (type == 2 && rptr->info < cptr->info)
            {
                child = left + 1;
                cptr = rptr;
            }
        }
        if (type == 1 && ptr->info >= cptr->info)   // Max heap: already in place
            return;
        if (type == 2 && ptr->info <= cptr->info)   // Min heap: already in place
            return;
        temp = ptr->info;
        ptr->info = cptr->info;
        cptr->info = temp;
        i = child;
        ptr = cptr;
        left = 2 * i + 1;
    }
}

// display(): the list from first to last node, then level by level.
// Last index of each level: 0, 2, 6, 14, ...  (next last = 2*last+2)
void heap::display()
{
    heapNode *ptr;
    int count, lev, last;

    if (n == 0)
    {
        cout << "Heap is empty" << endl;
        return;
    }
    cout << "List    : ";
    ptr = (heapNode *)root;
    while (ptr != NULL)
    {
        cout << ptr->info << " ";
        ptr = ptr->link;
    }

    cout << endl << "Level 0 : ";
    ptr = (heapNode *)root;
    count = 0;
    lev = 0;
    last = 0;
    while (ptr != NULL)
    {
        cout << ptr->info << " ";
        if (count == last && ptr->link != NULL)
        {
            lev++;
            last = 2 * last + 2;
            cout << endl << "Level " << lev << " : ";
        }
        count++;
        ptr = ptr->link;
    }
    cout << endl;
}

// heapSort(): the root is exchanged with the last node of the heap,
// the heap becomes one node smaller and the new root moves down (book's del_root).
// Max heap gives ascending order, Min heap gives descending order.
void heap::heapSort()
{
    int last, i, left, child, temp;
    heapNode *ptr, *cptr, *rptr, *lastptr;

    if (n == 0)
    {
        cout << "Heap is empty" << endl;
        return;
    }
    for (last = n - 1; last > 0; last--)
    {
        ptr = (heapNode *)root;
        lastptr = getnode(last);
        temp = ptr->info;               // root goes to its final place
        ptr->info = lastptr->info;
        lastptr->info = temp;

        // move the new root down; only nodes 0 to last-1 are in the heap
        i = 0;
        left = 1;
        while (left < last)
        {
            child = left;
            cptr = getnode(left);
            if (left + 1 < last)
            {
                rptr = cptr->link;
                if (type == 1 && rptr->info > cptr->info)
                {
                    child = left + 1;
                    cptr = rptr;
                }
                if (type == 2 && rptr->info < cptr->info)
                {
                    child = left + 1;
                    cptr = rptr;
                }
            }
            if (type == 1 && ptr->info >= cptr->info)
                break;
            if (type == 2 && ptr->info <= cptr->info)
                break;
            temp = ptr->info;
            ptr->info = cptr->info;
            cptr->info = temp;
            i = child;
            ptr = cptr;
            left = 2 * i + 1;
        }
    }

    cout << "Sorted list : ";
    ptr = (heapNode *)root;
    while (ptr != NULL)
    {
        cout << ptr->info << " ";
        ptr = ptr->link;
    }
    cout << endl;

    // A sorted list read backwards is already a heap
    // (descending = Max heap, ascending = Min heap), so reverse the values.
    for (i = 0; i < n / 2; i++)
    {
        ptr = getnode(i);
        cptr = getnode(n - 1 - i);
        temp = ptr->info;
        ptr->info = cptr->info;
        cptr->info = temp;
    }
    cout << "Heap made again:" << endl;
    display();
}

void heap::menu()
{
    int ch, num;

    // first time here: choose Max or Min heap
    while (type < 1 || type > 2)
    {
        cout << "\n1. Max heap  2. Min heap" << endl;
        cout << "Choose the kind of heap: ";
        cin >> type;
    }

    do
    {
        cout << "\n----- HEAP (SINGLY LINKED LIST) -----" << endl;
        cout << "1. Insert" << endl;
        cout << "2. Delete" << endl;
        cout << "3. Display" << endl;
        cout << "4. Heap sort" << endl;
        cout << "0. Back" << endl;
        cout << "Enter choice: ";
        cin >> ch;

        switch (ch)
        {
        case 1:
            cout << "Enter the number to be inserted: ";
            cin >> num;
            insert(num);
            break;
        case 2:
            if (n == 0)
            {
                cout << "Heap is empty" << endl;
                break;
            }
            cout << "Enter the number to be deleted: ";
            cin >> num;
            del(num);
            break;
        case 3:
            display();
            break;
        case 4:
            heapSort();
            break;
        case 0:
            break;
        default:
            cout << "Wrong choice" << endl;
        }
    } while (ch != 0);
}

// =====================================================
//               HUFFMAN CODING (ITERATIVE)
// =====================================================
// root = first symbol of the list of symbols (the leaves).
// info = weight. lchild = bit 0, rchild = bit 1.

// insert(): make a leaf and add it at the end of the list.
// item is the weight; the symbol is asked here (like the Student insert).
void huffman::insert(int item)
{
    huffNode *tmp, *ptr;

    tmp = new huffNode;
    tmp->info = item;
    tmp->count = 1;
    tmp->lchild = NULL;
    tmp->rchild = NULL;
    tmp->parent = NULL;
    tmp->link = NULL;
    tmp->next = NULL;
    cout << "Enter the symbol: ";
    cin >> tmp->symbol;

    if (root == NULL)                   // list empty
        root = tmp;
    else
    {
        ptr = (huffNode *)root;
        while (ptr->link != NULL)       // go to the last symbol
            ptr = ptr->link;
        ptr->link = tmp;
    }
}

// del(): remove a symbol from the list (item = the symbol)
void huffman::del(int item)
{
    huffNode *ptr, *prev;

    prev = NULL;
    ptr = (huffNode *)root;
    while (ptr != NULL && ptr->symbol != item)
    {
        prev = ptr;
        ptr = ptr->link;
    }
    if (ptr == NULL)
    {
        cout << "Symbol not found" << endl;
        return;
    }
    if (prev == NULL)                   // first symbol
        root = ptr->link;
    else
        prev->link = ptr->link;
    cout << ptr->symbol << " deleted" << endl;
    delete ptr;
}

// display(): generate the codes + display them.
//  Build (book's algorithm, with a loop):
//    take the 2 smallest weights, make them the children of a new node
//    (smallest = left = 0, second smallest = right = 1),
//    put the new node back in the list, repeat until one node is left.
//  Codes (no recursion):
//    from each leaf go up by parent; left child gives 0, right child gives 1.
//    The bits come out from leaf to root, so they are printed in reverse.
void huffman::display()
{
    huffNode *forest, *ptr, *prev, *min1, *min2, *tmp;
    char code[100];
    int count, i;

    if (root == NULL)
    {
        cout << "No symbols inserted" << endl;
        return;
    }

    // working list starts with all the leaves
    ptr = (huffNode *)root;
    while (ptr != NULL)
    {
        ptr->parent = NULL;
        ptr->next = ptr->link;
        ptr = ptr->link;
    }
    forest = (huffNode *)root;

    // ---------- build the tree ----------
    while (forest->next != NULL)        // more than one tree in the list
    {
        // find the smallest (min1) and second smallest (min2)
        min1 = forest;
        min2 = NULL;
        ptr = forest->next;
        while (ptr != NULL)
        {
            if (ptr->info < min1->info)
            {
                min2 = min1;
                min1 = ptr;
            }
            else if (min2 == NULL || ptr->info < min2->info)
                min2 = ptr;
            ptr = ptr->next;
        }

        // remove min1 and min2 from the working list
        prev = NULL;
        ptr = forest;
        while (ptr != NULL)
        {
            if (ptr == min1 || ptr == min2)
            {
                if (prev == NULL)
                    forest = ptr->next;
                else
                    prev->next = ptr->next;
            }
            else
                prev = ptr;
            ptr = ptr->next;
        }

        // new node: the 2 smallest become its children
        tmp = new huffNode;
        tmp->symbol = '*';
        tmp->info = min1->info + min2->info;
        tmp->count = 1;
        tmp->lchild = min1;
        tmp->rchild = min2;
        tmp->parent = NULL;
        tmp->link = NULL;
        tmp->next = NULL;
        min1->parent = tmp;
        min2->parent = tmp;

        cout << "Taking " << min1->info << " and " << min2->info
             << " -> " << tmp->info << endl;

        // add the new node at the end of the working list
        if (forest == NULL)
            forest = tmp;
        else
        {
            ptr = forest;
            while (ptr->next != NULL)
                ptr = ptr->next;
            ptr->next = tmp;
        }
    }

    cout << "Root weight = " << forest->info << endl;

    // ---------- print the codes ----------
    cout << "\nSymbol\tWeight\tCode" << endl;
    ptr = (huffNode *)root;
    while (ptr != NULL)
    {
        count = 0;
        tmp = ptr;
        while (tmp->parent != NULL)     // go up to the root
        {
            if (tmp == tmp->parent->lchild)
                code[count] = '0';
            else
                code[count] = '1';
            count = count + 1;
            tmp = tmp->parent;
        }

        cout << ptr->symbol << "\t" << ptr->info << "\t";
        if (count == 0)                 // only one symbol in the tree
            cout << "0";
        for (i = count - 1; i >= 0; i--)    // print in reverse (root to leaf)
            cout << code[i];
        cout << endl;

        ptr = ptr->link;
    }
}

void huffman::menu()
{
    int ch, w;
    char sym;
    do
    {
        cout << "\n----- HUFFMAN CODING -----" << endl;
        cout << "1. Insert symbol" << endl;
        cout << "2. Delete symbol" << endl;
        cout << "3. Generate codes + display" << endl;
        cout << "0. Back" << endl;
        cout << "Enter choice: ";
        cin >> ch;

        switch (ch)
        {
        case 1:
            cout << "Enter the weight: ";
            cin >> w;
            insert(w);
            break;
        case 2:
            cout << "Enter the symbol to delete: ";
            cin >> sym;
            del(sym);
            break;
        case 3:
            display();
            break;
        case 0:
            break;
        default:
            cout << "Wrong choice" << endl;
        }
    } while (ch != 0);
}
