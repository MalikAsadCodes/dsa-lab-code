#include "tree.h"
#define MAX 100    // size of the stack and queue arrays

// =====================================================
//        BASIC BST FUNCTIONS (ONE SET FOR ALL TREES)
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

// insert(): recursive BST insertion.


node* func::insert(node *root, int item, int *ht_inc)
{
    node *tmp;

    if (root == NULL)
    {
        tmp = new node;
        tmp->info = item;
        tmp->count = 1;
        tmp->name = "";
        tmp->age = 0;
        tmp->marks = 0;
        tmp->balance = 0;
        tmp->lchild = NULL;
        tmp->rchild = NULL;

        if (type == 3)
        {
            cout << "Enter Name (one word): ";
            cin >> tmp->name;
            cout << "Enter Age: ";
            cin >> tmp->age;
            cout << "Enter Marks: ";
            cin >> tmp->marks;
        }

        *ht_inc = 1;
        return tmp;
    }

    if (item == root->info)
    {
        if (type == 3)
            cout << "This Roll No already present" << endl;
        else
        {
            root->count++;
            cout << "Item already present. Count of " << item
                 << " is now " << root->count << endl;
        }

        *ht_inc = 0;
        return root;
    }

    if (type == 2)
    {
        if (item > root->info)
        {
            root->lchild = insert(root->lchild, item, ht_inc);

            if (*ht_inc == 1)
                balance(root, 1, ht_inc, 1);
        }
        else
        {
            root->rchild = insert(root->rchild, item, ht_inc);

            if (*ht_inc == 1)
                balance(root, 2, ht_inc, 1);
        }
    }
    else
    {
        if (item < root->info)
        {
            root->lchild = insert(root->lchild, item, ht_inc);

            if (*ht_inc == 1)
                balance(root, 1, ht_inc, 1);
        }
        else
        {
            root->rchild = insert(root->rchild, item, ht_inc);

            if (*ht_inc == 1)
                balance(root, 2, ht_inc, 1);
        }
    }

    return root;
}

// del(): delete one occurrence. If count is greater than one,
// only decrease count. Otherwise delete the node and rebalance on return.


// delRange(): delete every value between low and high (inclusive).
// Works for Normal, Reverse, and Student AVL trees.
node* func::delRange(node *root, int low, int high)
{
    node *ptr;
    int item;

    

    while (root != NULL)
    {
        ptr = root;

        // Find one node whose value is inside the range.
        while (ptr != NULL)
        {
            if (ptr->info >= low && ptr->info <= high)
                break;

            if (type == 2)      // Reverse tree: bigger values are on the left
            {
                if (ptr->info < low)
                    ptr = ptr->lchild;
                else
                    ptr = ptr->rchild;
            }
            else                // Normal and Student trees
            {
                if (ptr->info < low)
                    ptr = ptr->rchild;
                else
                    ptr = ptr->lchild;
            }
        }

        // No value in the range remains.
        if (ptr == NULL)
            break;

        // Use the existing AVL deletion function.
        // Repeating this also removes every duplicate count.
        item = ptr->info;
        root = del(root, item);
    }

    return root;
}

// Recursive deletion helper. The balance function itself is not recursive.
// ht_dec tells the parent whether the child subtree became shorter.
node* func::del(node *root, int item, int *ht_dec)
{
    node *tmp;

    if (root == NULL)
    {
        *ht_dec = 0;
        return root;
    }

    if (item == root->info)
    {
        if (root->lchild != NULL && root->rchild != NULL)
            return case_c(root, ht_dec);

        tmp = root;

        if (root->lchild == NULL && root->rchild == NULL)
            root = case_a(root, NULL, root);
        else
            root = case_b(root, NULL, root);

        delete tmp;
        *ht_dec = 1;
        return root;
    }

    if (type == 2)
    {
        if (item > root->info)
        {
            root->lchild = del(root->lchild, item, ht_dec);

            if (*ht_dec == 1)
                balance(root, 1, ht_dec, 2);
        }
        else
        {
            root->rchild = del(root->rchild, item, ht_dec);

            if (*ht_dec == 1)
                balance(root, 2, ht_dec, 2);
        }
    }
    else
    {
        if (item < root->info)
        {
            root->lchild = del(root->lchild, item, ht_dec);

            if (*ht_dec == 1)
                balance(root, 1, ht_dec, 2);
        }
        else
        {
            root->rchild = del(root->rchild, item, ht_dec);

            if (*ht_dec == 1)
                balance(root, 2, ht_dec, 2);
        }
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

// case_c(): node has two children.
// Copy the inorder successor record, then physically remove the successor.
node* func::case_c(node *root, int *ht_dec)
{
    node *ptr;

    ptr = root->rchild;

    while (ptr->lchild != NULL)
        ptr = ptr->lchild;

    root->info = ptr->info;
    root->count = ptr->count;
    root->name = ptr->name;
    root->age = ptr->age;
    root->marks = ptr->marks;

    root->rchild = del(root->rchild, ptr->info, ht_dec);

    if (*ht_dec == 1)
        balance(root, 2, ht_dec, 2);

    return root;
}

void func::balance(node *&pptr, int side, int* ht_inc, int operation)
{
    node* aptr;
    node* bptr;

    if (side == 1)
    {
        if (operation == 1) // INSERTION
        {
            switch (pptr->balance)
            {
                case -1:
                    pptr->balance = 0;
                    *ht_inc = 0;
                    break;

                case 0:
                    pptr->balance = 1;
                    break;

                case 1:
                    aptr = pptr->lchild;

                    if (aptr->balance == 1)
                    {
                        pptr->lchild = aptr->rchild;
                        aptr->rchild = pptr;

                        pptr->balance = 0;
                        aptr->balance = 0;

                        pptr = aptr;
                    }
                    else
                    {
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
                        pptr = bptr;
                    }

                    *ht_inc = 0;
            }
        }
        else // DELETION
        {
            switch (pptr->balance)
            {
                case 1:
                    pptr->balance = 0;
                    break;

                case 0:
                    pptr->balance = -1;
                    *ht_inc = 0;
                    break;

                case -1:
                    aptr = pptr->rchild;

                    if (aptr->balance <= 0)
                    {
                        pptr->rchild = aptr->lchild;
                        aptr->lchild = pptr;

                        if (aptr->balance == 0)
                        {
                            pptr->balance = -1;
                            aptr->balance = 1;
                            *ht_inc = 0;
                        }
                        else
                        {
                            pptr->balance = 0;
                            aptr->balance = 0;
                        }

                        pptr = aptr;
                    }
                    else
                    {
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
                        pptr = bptr;
                    }
            }
        }
    }

    else if (side == 2)
    {
        if (operation == 1) // INSERTION
        {
            switch (pptr->balance)
            {
                case 1:
                    pptr->balance = 0;
                    *ht_inc = 0;
                    break;

                case 0:
                    pptr->balance = -1;
                    break;

                case -1:
                    aptr = pptr->rchild;

                    if (aptr->balance == -1)
                    {
                        pptr->rchild = aptr->lchild;
                        aptr->lchild = pptr;

                        pptr->balance = 0;
                        aptr->balance = 0;

                        pptr = aptr;
                    }
                    else
                    {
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
                        pptr = bptr;
                    }

                    *ht_inc = 0;
            }
        }
        
        else // DELETION
        {
            switch (pptr->balance)
            {
                case -1:
                    pptr->balance = 0;
                    break;

                case 0:
                    pptr->balance = 1;
                    *ht_inc = 0;
                    break;

                case 1:
                    aptr = pptr->lchild;

                    if (aptr->balance >= 0)
                    {
                        pptr->lchild = aptr->rchild;
                        aptr->rchild = pptr;

                        if (aptr->balance == 0)
                        {
                            pptr->balance = 1;
                            aptr->balance = -1;
                            *ht_inc = 0;
                        }
                        else
                        {
                            pptr->balance = 0;
                            aptr->balance = 0;
                        }

                        pptr = aptr;
                    }
                    else
                    {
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
                        pptr = bptr;
                    }
            }
        }
    }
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
    node *ptr;
    int values[MAX], counts[MAX];
    int top, total, i, j;

    if (root == NULL)
        return root;

    top = -1;
    total = 0;
    stack[++top] = root;

    // Save all leaves before deleting any of them.
    while (top != -1)
    {
        ptr = stack[top--];

        if (ptr->lchild == NULL && ptr->rchild == NULL)
        {
            values[total] = ptr->info;
            counts[total] = ptr->count;
            total++;
        }
        else
        {
            if (ptr->rchild != NULL)
                stack[++top] = ptr->rchild;

            if (ptr->lchild != NULL)
                stack[++top] = ptr->lchild;
        }
    }

    // Delete each original leaf through AVL deletion.
    for (i = 0; i < total; i++)
    {
        for (j = 0; j < counts[i]; j++)
            root = del(root, values[i]);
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
    int ch, x;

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
        cout << "3.  Preorder" << endl;
        cout << "4.  Inorder" << endl;
        cout << "5.  Postorder" << endl;
        cout << "6.  Q2 Non-recursive traversals" << endl;
        cout << "7.  Q5 Show + delete terminal nodes" << endl;
        cout << "8.  Q6 Successor / predecessor" << endl;
        cout << "9.  Q7 Nodes of a level" << endl;
        cout << "10. Q8 Left nodes" << endl;
        cout << "12. Delete values in a range" << endl;
        if (type == 3)
            cout << "11. Display all students" << endl;
        cout << "0.  Back" << endl;

        cout << "Enter choice: ";
        cin >> ch;

        switch (ch)
        {
        case 1:
            cout << "Enter value (Roll No for students): ";
            cin >> x;
            root = insert(root, x);
            break;

        case 2:
            cout << "Enter value (Roll No for students): ";
            cin >> x;
            root = del(root, x);
            break;

        case 3:
            preorder(root);
            cout << endl;
            break;

        case 4:
            inorder(root);
            cout << endl;
            break;

        case 5:
            postorder(root);
            cout << endl;
            break;

        case 6:
            cout << "Preorder : ";
            nrec_pre(root);
            cout << endl << "Inorder  : ";
            nrec_in(root);
            cout << endl << "Postorder: ";
            nrec_post(root);
            cout << endl;
            break;

        case 7:
            cout << "Terminal nodes: ";
            showLeaves(root);
            cout << endl;
            root = delLeaves(root);
            cout << "Deleted. Tree now: ";
            inorder(root);
            cout << endl;
            break;

        case 8:
            cout << "Enter value (Roll No for students): ";
            cin >> x;
            succPred(root, x);
            break;

        case 9:
            cout << "Enter level (root is level 0): ";
            cin >> x;
            level(root, x);
            cout << endl;
            break;

        case 10:
            leftNodes(root);
            cout << endl;
            break;

        case 11:
            if (type == 3)
            {
                cout << "Roll\tName\tAge\tMarks" << endl;
                displayStudents(root);
            }
            break;
        case 12:
{
    int low, high;

    cout << "Enter lower limit: ";
    cin >> low;

    cout << "Enter upper limit: ";
    cin >> high;

    root = delRange(root, low, high);

    break;
}
        }
    } while (ch != 0);

    return root;
}
// balance() is called while returning through the ancestors, as in the book.
node* func::insert(node *root, int item)
{
    int ht_inc;
    ht_inc = 0;
    root = insert(root, item, &ht_inc);
    return root;
}
node* func::del(node *root, int item)
{
    node *parent, *location;
    int ht_dec;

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
        cout << "One copy deleted. Count of " << item
             << " is now " << location->count << endl;
        return root;
    }

    ht_dec = 0;
    root = del(root, item, &ht_dec);

    cout << item << " deleted" << endl;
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