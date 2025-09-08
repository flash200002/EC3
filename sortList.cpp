#include <iostream>
using namespace std;

struct ListNode {
    int val;
    ListNode *next;
    ListNode(int x) : val(x), next(nullptr) {}
};

class Solution {
public:
    // Ordena la lista con Merge Sort
    ListNode* sortList(ListNode* head) {
        // Caso base: lista vacía o de un solo nodo
        if (!head || !head->next) return head;

        // Encontrar el punto medio
        ListNode* mid = getMiddle(head);
        ListNode* right = mid->next;
        mid->next = nullptr; // cortar lista

        // Ordenar recursivamente cada mitad
        ListNode* leftSorted = sortList(head);
        ListNode* rightSorted = sortList(right);

        // Combinar las dos mitades ordenadas
        return merge(leftSorted, rightSorted);
    }

private:
    // Encuentra el nodo del medio
    ListNode* getMiddle(ListNode* head) {
        ListNode* slow = head;
        ListNode* fast = head->next; 
        while (fast && fast->next) {
            slow = slow->next;
            fast = fast->next->next;
        }
        return slow;
    }

    // Une dos listas ordenadas
    ListNode* merge(ListNode* l1, ListNode* l2) {
        ListNode dummy(0);
        ListNode* tail = &dummy;

        while (l1 && l2) {
            if (l1->val < l2->val) {
                tail->next = l1;
                l1 = l1->next;
            } else {
                tail->next = l2;
                l2 = l2->next;
            }
            tail = tail->next;
        }

        // Agregar lo que quede
        if (l1) tail->next = l1;
        if (l2) tail->next = l2;

        return dummy.next;
    }
};
// Función auxiliar para imprimir la lista
void printList(ListNode* head) {
    while (head) {
        cout << head->val << " ";
        head = head->next;
    }
    cout << endl;
}

int main() {
    // Lista: 4 -> 2 -> 1 -> 3
    ListNode* head = new ListNode(4);
    head->next = new ListNode(2);
    head->next->next = new ListNode(1);
    head->next->next->next = new ListNode(3);

    Solution s;
    ListNode* sorted = s.sortList(head);

    // Resultado esperado: 1 -> 2 -> 3 -> 4
    printList(sorted);

    return 0;
}
