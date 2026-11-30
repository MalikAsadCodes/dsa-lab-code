#include "tree.h"
#define MAX 100    // size of the stack and queue arrays

// =====================================================
//      BASIC AVL / BST FUNCTIONS (ONE SET FOR ALL TREES)
// =====================================================

// find(): looks for item.
// *loc = node of item (NULL if not found)
// *par = parent of that node (or last node passed)
// Direction depends on the tree:
//   Normal and Student BST: smaller goes left
//   Reverse BST (Q3):       bigger goes left
void func::find(node *root, int item, node **par, node **loc)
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
    if (type == 2)              // Reverse BST: bigger goes left
    {
        if (item > root->info)
            ptr = root->lchild;
        else
            ptr = root->rchild;
    }
    else                        // Normal / Student BST: smaller goes left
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
        if (type == 2)          // Reverse BST
        {
            if (item > ptr->info)
                ptr = ptr->lchild;
            else
                ptr = ptr->rchild;
        }
        else                    // Normal / Student BST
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

// insert(): AVL insert (book code, recursive), one insert for all trees.
//   *ht_inc = 1 means the height of this subtree increased.
//   Normal / Reverse BST: a duplicate only increases count (Q1)
//   Student BST: Roll No must be unique, then name, age, marks are asked (Q4)
node* func::insert(node *pptr, int item, int *ht_inc)
{
    int side;                           // 1 = go left, 2 = go right

    if (pptr == NULL)                   // empty spot: make the new node here
    {
        pptr = new node;
        pptr->info = item;
        pptr->count = 1;
        pptr->lchild = NULL;
        pptr->rchild = NULL;
        pptr->balance = 0;
        if (type == 3)                  // student details
        {
            cout << "Enter Name (one word): ";
            cin >> pptr->name;
            cout << "Enter Age: ";
            cin >> pptr->age;
            cout << "Enter Marks: ";
            cin >> pptr->marks;
        }
        *ht_inc = 1;                    // height increased
        return pptr;
    }

    if (item == pptr->info)             // already in tree
    {
        if (type == 3)
            cout << "This Roll No already present" << endl;
        else
        {
            pptr->count++;
            cout << "Item already present. Count of " << item << " is now " << pptr->count << endl;
        }
        *ht_inc = 0;                    // no new node, so no height change
        return pptr;
    }

    if (type == 2)                      // Reverse BST: bigger goes left
    {
        if (item > pptr->info)
            side = 1;
        else
            side = 2;
    }
    else                                // Normal / Student BST: smaller goes left
    {
        if (item < pptr->info)
            side = 1;
        else
            side = 2;
    }

    if (side == 1)                      // insert in left subtree
    {
        pptr->lchild = insert(pptr->lchild, item, ht_inc);
        if (*ht_inc == 1)
        {
            switch (pptr->balance)
            {
            case -1:                    // was right heavy, now balanced
                pptr->balance = 0;
                *ht_inc = 0;
                break;
            case 0:                     // was balanced, now left heavy
                pptr->balance = 1;
                break;
            case 1:                     // was left heavy, now +2: pivot node
                pptr->balance = 2;
                pptr = rotate(pptr);
                *ht_inc = 0;
                break;
            }
        }
    }
    else                                // insert in right subtree
    {
        pptr->rchild = insert(pptr->rchild, item, ht_inc);
        if (*ht_inc == 1)
        {
            switch (pptr->balance)
            {
            case 1:                     // was left heavy, now balanced
                pptr->balance = 0;
                *ht_inc = 0;
                break;
            case 0:                     // was balanced, now right heavy
                pptr->balance = -1;
                break;
            case -1:                    // was right heavy, now -2: pivot node
                pptr->balance = -2;
                pptr = rotate(pptr);
                *ht_inc = 0;
                break;
            }
        }
    }
    return pptr;
}

// search(): tells if item is in the tree.
// Student BST shows the full record (Q4).
void func::search(node *root, int item)
{
    node *parent, *location;
    find(root, item, &parent, &location);
    if (location == NULL)
    {
        cout << "Item not present in tree" << endl;
        return;
    }
    if (type == 3)
    {
        cout << "Roll No : " << location->info << endl;
        cout << "Name    : " << location->name << endl;
        cout << "Age     : " << location->age << endl;
        cout << "Marks   : " << location->marks << endl;
    }
    else
        cout << item << " is present in tree (count = " << location->count << ")" << endl;
}

// del(): AVL delete, one delete for all trees (iterative).
// Q1: if count is more than 1, only count goes down.
// Two children: the node takes the data of its inorder predecessor,
// and the predecessor node is removed instead (Ma'am's notes).
// Then we go back up the path and fix balance factors, rotating where needed.
node* func::del(node *root, int item)
{
    node *stack[MAX];                   // nodes on the path from the root
    int dir[MAX];                       // 1 = we went left from it, 2 = we went right
    node *location, *parent, *ptr, *newsub;
    int top, side, abal;

    if (root == NULL)
    {
        cout << "Tree empty" << endl;
        return root;
    }

    // 1. walk down to the item and save the path
    top = -1;
    location = root;
    while (location != NULL && location->info != item)
    {
        if (type == 2)                  // Reverse BST: bigger goes left
        {
            if (item > location->info)
                side = 1;
            else
                side = 2;
        }
        else                            // Normal / Student BST: smaller goes left
        {
            if (item < location->info)
                side = 1;
            else
                side = 2;
        }
        stack[++top] = location;
        dir[top] = side;
        if (side == 1)
            location = location->lchild;
        else
            location = location->rchild;
    }
    if (location == NULL)
    {
        cout << "Item not present in tree" << endl;
        return root;
    }
    if (location->count > 1)            // Q1 duplicate: remove one copy only
    {
        location->count--;
        cout << "One copy deleted. Count of " << item << " is now " << location->count << endl;
        return root;
    }

    // 2. two children: copy the inorder predecessor's data, then remove the predecessor
    if (location->lchild != NULL && location->rchild != NULL)
    {
        stack[++top] = location;        // go left once
        dir[top] = 1;
        ptr = location->lchild;
        while (ptr->rchild != NULL)     // then right as far as possible
        {
            stack[++top] = ptr;
            dir[top] = 2;
            ptr = ptr->rchild;
        }
        location->info = ptr->info;     // copy predecessor's data
        location->count = ptr->count;
        location->name = ptr->name;
        location->age = ptr->age;
        location->marks = ptr->marks;
        location = ptr;                 // now remove the predecessor node
    }

    // 3. location has no child or one child: same as BST
    if (top == -1)
        parent = NULL;
    else
        parent = stack[top];
    if (location->lchild == NULL && location->rchild == NULL)   // no child
        root = case_a(root, parent, location);
    else                                                        // one child
        root = case_b(root, parent, location);
    delete location;
    cout << item << " deleted" << endl;

    // 4. go back up and fix balance factors
    while (top != -1)
    {
        ptr = stack[top];
        side = dir[top];
        top--;
        if (side == 1)                  // left subtree became shorter
            ptr->balance--;
        else                            // right subtree became shorter
            ptr->balance++;

        if (ptr->balance == 1)          // height of ptr did not change: stop
            break;
        if (ptr->balance == -1)
            break;
        if (ptr->balance == 0)          // height went down by 1: keep going up
            continue;

        // balance is +2 or -2: ptr is the pivot node
        if (ptr->balance == 2)          // remember balance of A (child on heavy side)
            abal = ptr->lchild->balance;
        else
            abal = ptr->rchild->balance;
        newsub = rotate(ptr);
        if (top == -1)                  // connect rotated part to the node above
            root = newsub;
        else if (dir[top] == 1)
            stack[top]->lchild = newsub;
        else
            stack[top]->rchild = newsub;
        if (abal == 0)                  // height did not change: stop
            break;
    }
    return root;
}

// case_a(): node has no child
node* func::case_a(node *root, node *par, node *loc)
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
node* func::case_b(node *root, node *par, node *loc)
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

// rotate(): pptr is the pivot node (balance +2 or -2).
// Does the correct AVL rotation (book code) and returns the new root of this part.
//   A = child of pivot on the heavy side, B = child of A
node* func::rotate(node *pptr)
{
    node *aptr, *bptr;

    if (pptr->balance == 2)             // left heavy pivot
    {
        aptr = pptr->lchild;
        if (aptr->balance == -1)        // new node in right subtree of A
        {
            cout << "Left to Right Rotation" << endl;
            bptr = aptr->rchild;
            aptr->rchild = bptr->lchild;
            bptr->lchild = aptr;
            pptr->lchild = bptr->rchild;
            bptr->rchild = pptr;
            if (bptr->balance == 1)
                pptr->balance = -1;
            else
                pptr->balance = 0;
            if (bptr->balance == -1)
                aptr->balance = 1;
            else
                aptr->balance = 0;
            bptr->balance = 0;
            return bptr;
        }
        cout << "Left to Left Rotation" << endl;
        pptr->lchild = aptr->rchild;
        aptr->rchild = pptr;
        if (aptr->balance == 1)
        {
            pptr->balance = 0;
            aptr->balance = 0;
        }
        else                            // A was balanced (only after delete)
        {
            pptr->balance = 1;
            aptr->balance = -1;
        }
        return aptr;
    }

    // right heavy pivot (balance -2)
    aptr = pptr->rchild;
    if (aptr->balance == 1)             // new node in left subtree of A
    {
        cout << "Right to Left Rotation" << endl;
        bptr = aptr->lchild;
        aptr->lchild = bptr->rchild;
        bptr->rchild = aptr;
        pptr->rchild = bptr->lchild;
        bptr->lchild = pptr;
        if (bptr->balance == -1)
            pptr->balance = 1;
        else
            pptr->balance = 0;
        if (bptr->balance == 1)
            aptr->balance = -1;
        else
            aptr->balance = 0;
        bptr->balance = 0;
        return bptr;
    }
    cout << "Right to Right Rotation" << endl;
    pptr->rchild = aptr->lchild;
    aptr->lchild = pptr;
    if (aptr->balance == -1)
    {
        pptr->balance = 0;
        aptr->balance = 0;
    }
    else                                // A was balanced (only after delete)
    {
        pptr->balance = -1;
        aptr->balance = 1;
    }
    return aptr;
}

void func::preorder(node *ptr)      // root, left, right
{
    if (ptr != NULL)
    {
        cout << ptr->info << " ";
        preorder(ptr->lchild);
        preorder(ptr->rchild);
    }
}

void func::inorder(node *ptr)       // left, root, right
{
    if (ptr != NULL)
    {
        inorder(ptr->lchild);
        cout << ptr->info << " ";
        inorder(ptr->rchild);
    }
}

void func::postorder(node *ptr)     // left, right, root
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

void func::nrec_pre(node *ptr)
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

void func::nrec_in(node *ptr)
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
void func::nrec_post(node *ptr)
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
//          Q4: STUDENT RECORDS (iterative inorder)
// =====================================================

// Same technique as Q2 nrec_in, so students come in Roll No order.
void func::displayStudents(node *ptr)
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
            cout << ptr->info << "\t" << ptr->name << "\t" << ptr->age << "\t" << ptr->marks << endl;
            ptr = ptr->rchild;
        }
    }
}

// =====================================================
//               Q5 TO Q8 (all iterative)
// =====================================================

// Q5: print terminal nodes (no children).
// Same technique as Q2 nrec_pre.
void func::showLeaves(node *ptr)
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
node* func::delLeaves(node *root)
{
    node *stack[MAX];
    node *ptr, *child;
    int top;

    if (root == NULL)                   // tree empty
        return root;
    if (root->lchild == NULL && root->rchild == NULL)   // root is the only node
    {
        delete root;
        return NULL;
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

        if (ptr->lchild == NULL && ptr->rchild == NULL)   // AVL: it became a leaf
            ptr->balance = 0;
    }
    return root;
}

// Q6: inorder successor and predecessor
// (next and previous node in inorder traversal)
void func::succPred(node *root, int item)
{
    node *ptr, *suc, *pred;
    suc = NULL;
    pred = NULL;
    ptr = root;
    while (ptr != NULL && ptr->info != item)
    {
        if (type == 2)                  // Reverse BST: bigger goes left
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
        else                            // Normal / Student BST: smaller goes left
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
void func::level(node *ptr, int k)
{
    node *que[MAX];
    int lev[MAX];
    int front, rear, l;
    front = -1;
    rear = -1;
    front++;
    rear++;
    que[rear] = ptr;                    // insert root in queue
    lev[rear] = 0;                      // root is level 0
    while (front <= rear)               // loop until queue is empty
    {
        l = lev[front];
        ptr = que[front++];             // delete from queue
        if (ptr != NULL)
        {
            if (l == k)
                cout << ptr->info << " ";
            que[++rear] = ptr->lchild;  // children are one level down
            lev[rear] = l + 1;
            que[++rear] = ptr->rchild;
            lev[rear] = l + 1;
        }
    }
}

// Q8: every node that is a left child.
// Same technique as Q2 nrec_pre.
void func::leftNodes(node *ptr)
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
//                        MENUS
// =====================================================

// One menu for all 3 trees. 'type' tells which tree it is.
node* func::treeMenu(node *root)
{
    int ch, x, ht_inc;
    do
    {
        if (type == 1)
            cout << "\n----- NORMAL AVL TREE -----" << endl;
        else if (type == 2)
            cout << "\n----- REVERSE AVL TREE (Q3) -----" << endl;
        else
            cout << "\n----- STUDENT AVL TREE (Q4) -----" << endl;
        cout << "1.  Insert" << endl;
        cout << "2.  Delete" << endl;
        cout << "3.  Search" << endl;
        cout << "4.  Preorder" << endl;
        cout << "5.  Inorder" << endl;
        cout << "6.  Postorder" << endl;
        cout << "7.  Q2 Non-recursive traversals" << endl;
        cout << "8.  Q5 Show + delete terminal nodes" << endl;
        cout << "9.  Q6 Successor / predecessor" << endl;
        cout << "10. Q7 Nodes of a level" << endl;
        cout << "11. Q8 Left nodes" << endl;
        if (type == 3)
            cout << "12. Display all students" << endl;
        cout << "0.  Back" << endl;
        cout << "Enter choice: ";
        cin >> ch;
        switch (ch)
        {
        case 1:
            cout << "Enter value (Roll No for students): ";
            cin >> x;
            root = insert(root, x, &ht_inc);
            break;
        case 2:
            cout << "Enter value (Roll No for students): ";
            cin >> x;
            root = del(root, x);
            break;
        case 3:
            cout << "Enter value (Roll No for students): ";
            cin >> x;
            search(root, x);
            break;
        case 4:
            preorder(root);
            cout << endl;
            break;
        case 5:
            inorder(root);
            cout << endl;
            break;
        case 6:
            postorder(root);
            cout << endl;
            break;
        case 7:
            cout << "Preorder : ";
            nrec_pre(root);
            cout << endl << "Inorder  : ";
            nrec_in(root);
            cout << endl << "Postorder: ";
            nrec_post(root);
            cout << endl;
            break;
        case 8:
            cout << "Terminal nodes: ";
            showLeaves(root);
            cout << endl;
            root = delLeaves(root);
            cout << "Deleted. Tree now: ";
            inorder(root);
            cout << endl;
            break;
        case 9:
            cout << "Enter value (Roll No for students): ";
            cin >> x;
            succPred(root, x);
            break;
        case 10:
            cout << "Enter level (root is level 0): ";
            cin >> x;
            level(root, x);
            cout << endl;
            break;
        case 11:
            leftNodes(root);
            cout << endl;
            break;
        case 12:
            if (type == 3)
            {
                cout << "Roll\tName\tAge\tMarks" << endl;
                displayStudents(root);
            }
            break;
        }
    } while (ch != 0);
    return root;
}

// Main menu: choose which BST. Each tree keeps its own root.
void func::menu()
{
    node *root1, *root2, *root3;
    int ch;
    root1 = NULL;
    root2 = NULL;
    root3 = NULL;
    do
    {
        cout << "\n===== MAIN MENU =====" << endl;
        cout << "1. Normal AVL tree" << endl;
        cout << "2. Reverse AVL tree (Q3)" << endl;
        cout << "3. Student AVL tree (Q4)" << endl;
        cout << "0. Exit" << endl;
        cout << "Enter choice: ";
        cin >> ch;
        switch (ch)
        {
        case 1:
            type = 1;
            root1 = treeMenu(root1);
            break;
        case 2:
            type = 2;
            root2 = treeMenu(root2);
            break;
        case 3:
            type = 3;
            root3 = treeMenu(root3);
            break;
        }
    } while (ch != 0);
}
