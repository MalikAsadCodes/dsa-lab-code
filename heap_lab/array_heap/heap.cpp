#include "heap.h"

// =====================================================
//            HEAP FUNCTIONS (ARRAY, MAX HEAP)
// =====================================================

// insert(): num is placed at index loc (the end of the array),
// then moved up. Every parent smaller than num is moved down
// one level, and num goes in the place that is left.
void func::insert(int num, int loc)
{
    int par;

    while (loc > 0)
    {
        par = (loc - 1) / 2;
        if (num <= arr[par])
        {
            arr[loc] = num;
            return;
        }
        arr[loc] = arr[par];
        loc = par;
    } /*End of while*/
    arr[0] = num;      /*assign num to the root node */
} /*End of insert( )*/

// del(): find num, put the last node in its place, then
// keep that node at the right place.
//   1. If it is bigger than its parent, move it up (insert).
//   2. Otherwise swap it down with the greater child.
void func::del(int num)
{
    int left, right, i, temp, par;

    for (i = 0; i < n; i++)
    {
        if (num == arr[i])
            break;
    }
    if (i == n)        // loop finished without finding num
    {
        cout << num << " not found in heap" << endl;
        return;
    }
    arr[i] = arr[n - 1];
    n = n - 1;
    par = (i - 1) / 2;         /*find parent of node i */
    if (arr[i] > arr[par])
    {
        insert(arr[i], i);
        return;
    }
    left = 2 * i + 1;          /*left child of i*/
    right = 2 * i + 2;         /* right child of i*/
    while (right < n)
    {
        if (arr[i] >= arr[left] && arr[i] >= arr[right])
            return;
        if (arr[right] <= arr[left])
        {
            temp = arr[i];
            arr[i] = arr[left];
            arr[left] = temp;
            i = left;
        }
        else
        {
            temp = arr[i];
            arr[i] = arr[right];
            arr[right] = temp;
            i = right;
        }
        left = 2 * i + 1;
        right = 2 * i + 2;
    } /*End of while*/
    if (left == n - 1 && arr[i] < arr[left])   /* right==n */
    {
        temp = arr[i];
        arr[i] = arr[left];
        arr[left] = temp;
    }
} /*End of del( )*/

// display(): print the array from arr[0] to arr[n-1]
void func::display()
{
    int i;

    if (n == 0)
    {
        cout << "Heap is empty" << endl;
        return;
    }
    for (i = 0; i < n; i++)
        cout << arr[i] << " ";
    cout << endl;
} /*End of display( )*/

// =====================================================
//                        MENU
// =====================================================

void func::menu()
{
    int ch, num;

    n = 0;             /*Represents number of nodes in the heap*/
    do
    {
        cout << "\n===== HEAP (ARRAY) =====" << endl;
        cout << "1. Insert" << endl;
        cout << "2. Delete" << endl;
        cout << "3. Display" << endl;
        cout << "0. Exit" << endl;
        cout << "Enter choice: ";
        cin >> ch;

        switch (ch)
        {
        case 1:
            if (n == MAX)
            {
                cout << "Heap is full" << endl;
                break;
            }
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
