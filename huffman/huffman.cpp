#include "huffman.h"

// =====================================================
//            HUFFMAN CODING (ITERATIVE)
// =====================================================

// insert(): make a leaf for the symbol and add it at the end of the list
void func::insert(char sym, int w)
{
    node *tmp, *ptr;

    tmp = new node;
    tmp->symbol = sym;
    tmp->weight = w;
    tmp->left = NULL;
    tmp->right = NULL;
    tmp->parent = NULL;
    tmp->link = NULL;
    tmp->next = NULL;

    if (start == NULL)             // list empty
        start = tmp;
    else
    {
        ptr = start;
        while (ptr->link != NULL)  // go to the last leaf
            ptr = ptr->link;
        ptr->link = tmp;
    }
    n = n + 1;
} /*End of insert( )*/

// gencode(): build the Huffman tree, then print the code of every symbol.
//  Build (book's algorithm, with a loop):
//    take the 2 smallest weights, make them the children of a new node
//    (smallest = left = 0, second smallest = right = 1),
//    put the new node back in the list, repeat until one node is left.
//  Codes (no recursion):
//    from each leaf go up by parent; left child gives 0, right child gives 1.
//    The bits come out from leaf to root, so they are printed in reverse.
void func::gencode()
{
    node *forest, *ptr, *prev, *min1, *min2, *tmp;
    char code[100];
    int count, i;

    if (start == NULL)
    {
        cout << "No symbols inserted" << endl;
        return;
    }

    // working list starts with all the leaves
    ptr = start;
    while (ptr != NULL)
    {
        ptr->parent = NULL;
        ptr->next = ptr->link;
        ptr = ptr->link;
    }
    forest = start;

    // ---------- build the tree ----------
    while (forest->next != NULL)   // more than one tree in the list
    {
        // find the smallest (min1) and second smallest (min2)
        min1 = forest;
        min2 = NULL;
        ptr = forest->next;
        while (ptr != NULL)
        {
            if (ptr->weight < min1->weight)
            {
                min2 = min1;
                min1 = ptr;
            }
            else if (min2 == NULL || ptr->weight < min2->weight)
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
        tmp = new node;
        tmp->symbol = '*';
        tmp->weight = min1->weight + min2->weight;
        tmp->left = min1;
        tmp->right = min2;
        tmp->parent = NULL;
        tmp->link = NULL;
        tmp->next = NULL;
        min1->parent = tmp;
        min2->parent = tmp;

        cout << "Taking " << min1->weight << " and " << min2->weight
             << " -> " << tmp->weight << endl;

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
    } /*End of while*/

    cout << "Root weight = " << forest->weight << endl;

    // ---------- print the codes ----------
    cout << "\nSymbol\tWeight\tCode" << endl;
    ptr = start;
    while (ptr != NULL)
    {
        count = 0;
        tmp = ptr;
        while (tmp->parent != NULL)       // go up to the root
        {
            if (tmp == tmp->parent->left)
                code[count] = '0';
            else
                code[count] = '1';
            count = count + 1;
            tmp = tmp->parent;
        }

        cout << ptr->symbol << "\t" << ptr->weight << "\t";
        if (count == 0)                   // only one symbol in the tree
            cout << "0";
        for (i = count - 1; i >= 0; i--)  // print in reverse (root to leaf)
            cout << code[i];
        cout << endl;

        ptr = ptr->link;
    }
} /*End of gencode( )*/

// =====================================================
//                        MENU
// =====================================================

void func::menu()
{
    int ch, w;
    char sym;

    start = NULL;
    n = 0;             /*Represents number of symbols*/
    do
    {
        cout << "\n===== HUFFMAN CODING =====" << endl;
        cout << "1. Insert symbol" << endl;
        cout << "2. Generate codes" << endl;
        cout << "0. Exit" << endl;
        cout << "Enter choice: ";
        cin >> ch;

        switch (ch)
        {
        case 1:
            cout << "Enter the symbol: ";
            cin >> sym;
            cout << "Enter its weight: ";
            cin >> w;
            insert(sym, w);
            break;

        case 2:
            gencode();
            break;

        case 0:
            break;

        default:
            cout << "Wrong choice" << endl;
        } /*End of switch */
    } while (ch != 0);
} /*End of menu( )*/
