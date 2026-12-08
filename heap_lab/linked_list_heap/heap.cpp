#include "heap.h"

// =====================================================
//        HEAP FUNCTIONS (SINGLY LINKED LIST, MAX HEAP)
// =====================================================

// getnode(): walk k links from start and return the address of node k.
// In the array version this was simply arr[k].
node* func::getnode(int k)
{
    node *ptr;
    int count;

    ptr = start;
    for (count = 0; count < k; count++)
        ptr = ptr->link;
    return ptr;
} /*End of getnode( )*/

// insert(): same logic as the book.
// If loc is a new position (loc == n), first a new node is added
// at the end of the list (book step 1: add the node at the end).
// Then every parent smaller than num is moved down one level,
// and num goes in the place that is left.
void func::insert(int num, int loc)
{
    int par;
    node *tmp, *ptr, *pptr;

    if (loc == n)                  // add a new node at the end of the list
    {
        tmp = new node;
        tmp->info = num;
        tmp->link = NULL;
        if (start == NULL)         // list empty
            start = tmp;
        else
        {
            ptr = getnode(n - 1);  // last node
            ptr->link = tmp;
        }
    }

    while (loc > 0)
    {
        par = (loc - 1) / 2;
        pptr = getnode(par);       // node of parent    (arr[par])
        ptr = getnode(loc);        // node of the hole  (arr[loc])
        if (num <= pptr->info)
        {
            ptr->info = num;
            return;
        }
        ptr->info = pptr->info;    // arr[loc]=arr[par]
        loc = par;
    } /*End of while*/
    start->info = num;             /*assign num to the root node */
} /*End of insert( )*/

// del(): find num, put the last node's value in its place,
// remove the last node from the list, then keep that value at the right place.
//   1. If it is bigger than its parent, move it up (insert).
//   2. Otherwise swap it down with the greater child.
void func::del(int num)
{
    int left, right, i, temp, par;
    node *ptr, *last, *prev, *pptr, *lptr, *rptr;

    ptr = start;
    for (i = 0; i < n; i++)
    {
        if (num == ptr->info)
            break;
        ptr = ptr->link;
    }
    if (i == n)                    // loop finished without finding num
    {
        cout << num << " not found in heap" << endl;
        return;
    }
    // now ptr is node i

    last = getnode(n - 1);
    ptr->info = last->info;        // arr[i]=arr[n-1]
    if (n == 1)                    // only one node in the list
        start = NULL;
    else
    {
        prev = getnode(n - 2);     // second last node
        prev->link = NULL;
    }
    delete last;                   // the last node is removed from memory
    n = n - 1;
    if (i == n)                    /* deleted node was the last node, nothing to fix */
        return;

    par = (i - 1) / 2;             /*find parent of node i */
    pptr = getnode(par);
    if (ptr->info > pptr->info)
    {
        insert(ptr->info, i);
        return;
    }
    left = 2 * i + 1;              /*left child of i*/
    right = 2 * i + 2;             /* right child of i*/
    while (right < n)
    {
        lptr = getnode(left);
        rptr = getnode(right);
        if (ptr->info >= lptr->info && ptr->info >= rptr->info)
            return;
        if (rptr->info <= lptr->info)
        {
            temp = ptr->info;
            ptr->info = lptr->info;
            lptr->info = temp;
            i = left;
            ptr = lptr;
        }
        else
        {
            temp = ptr->info;
            ptr->info = rptr->info;
            rptr->info = temp;
            i = right;
            ptr = rptr;
        }
        left = 2 * i + 1;
        right = 2 * i + 2;
    } /*End of while*/
    if (left == n - 1 && ptr->info < getnode(left)->info)   /* right==n */
    {
        lptr = getnode(left);
        temp = ptr->info;
        ptr->info = lptr->info;
        lptr->info = temp;
    }
} /*End of del( )*/

// display(): print the list from the first node to the last
void func::display()
{
    node *ptr;

    if (n == 0)
    {
        cout << "Heap is empty" << endl;
        return;
    }
    ptr = start;
    while (ptr != NULL)
    {
        cout << ptr->info << " ";
        ptr = ptr->link;
    }
    cout << endl;
} /*End of display( )*/

// =====================================================
//                        MENU
// =====================================================

void func::menu()
{
    int ch, num;

    start = NULL;
    n = 0;             /*Represents number of nodes in the heap*/
    do
    {
        cout << "\n===== HEAP (SINGLY LINKED LIST) =====" << endl;
        cout << "1. Insert" << endl;
        cout << "2. Delete" << endl;
        cout << "3. Display" << endl;
        cout << "0. Exit" << endl;
        cout << "Enter choice: ";
        cin >> ch;

        switch (ch)
        {
        case 1:
            cout << "Enter the number to be inserted: ";
            cin >> num;
            insert(num, n);
            n = n + 1;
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

        case 0:
            break;

        default:
            cout << "Wrong choice" << endl;
        } /*End of switch */
    } while (ch != 0);
} /*End of menu( )*/
