#include <iostream>
using namespace std;

struct NodeS {
    int key;
    NodeS* next;
};

struct NodeD {
    int key;
    NodeD* next;
    NodeD* prev;
};

NodeS* sHead = NULL;
NodeD* dHead = NULL;

//ОДНОНАПРАВЛЕННЫЙ_СПИСОК

void sAddEnd(int v) {
    NodeS* n = new NodeS;
    n->key = v;
    n->next = NULL;
    if (sHead == NULL) {
        sHead = n;
    } else {
        NodeS* p = sHead;
        while (p->next != NULL) p = p->next;
        p->next = n;
    }
}

void sAddBegin(int v) {
    NodeS* n = new NodeS;
    n->key = v;
    n->next = sHead;
    sHead = n;
}

void sAddIdx(int idx, int v) {
    if (idx <= 0) { sAddBegin(v); return; }
    NodeS* p = sHead;
    for (int i = 0; i < idx - 1 && p != NULL; i++) p = p->next;
    if (p == NULL) { sAddEnd(v); return; }
    NodeS* n = new NodeS;
    n->key = v;
    n->next = p->next;
    p->next = n;
}

void sAddBefore(int val, int v) {
    if (sHead == NULL) return;
    if (sHead->key == val) { sAddBegin(v); return; }
    NodeS* p = sHead;
    while (p->next != NULL && p->next->key != val) p = p->next;
    if (p->next != NULL) {
        NodeS* n = new NodeS;
        n->key = v;
        n->next = p->next;
        p->next = n;
    }
}

void sAddAfter(int val, int v) {
    NodeS* p = sHead;
    while (p != NULL && p->key != val) p = p->next;
    if (p != NULL) {
        NodeS* n = new NodeS;
        n->key = v;
        n->next = p->next;
        p->next = n;
    }
}

void sDelIdx(int idx) {
    if (sHead == NULL || idx < 0) return;
    if (idx == 0) {
        NodeS* p = sHead;
        sHead = sHead->next;
        delete p;
        return;
    }
    NodeS* p = sHead;
    for (int i = 0; i < idx - 1 && p->next != NULL; i++) p = p->next;
    if (p->next != NULL) {
        NodeS* q = p->next;
        p->next = q->next;
        delete q;
    }
}

void sDelK(int idx, int k) {
    for (int i = 0; i < k; i++) sDelIdx(idx);
}

void sAddK(int idx, int k) {
    for (int i = 0; i < k; i++) sAddIdx(idx, 100 + i);
}

void sSort() {
    NodeS* sorted = NULL;
    while (sHead != NULL) {
        NodeS* cur = sHead;
        sHead = sHead->next;
        cur->next = NULL;

        if (sorted == NULL || cur->key < sorted->key) {
            cur->next = sorted;
            sorted = cur;
        } else {
            NodeS* p = sorted;
            while (p->next != NULL && p->next->key < cur->key) p = p->next;
            cur->next = p->next;
            p->next = cur;
        }
    }
    sHead = sorted;
}

void sDouble() {
    NodeS* p = sHead;
    while (p != NULL) {
        NodeS* n = new NodeS;
        n->key = p->key;
        n->next = p->next;
        p->next = n;
        p = p->next->next;
    }
}

void sPrint() {
    if (sHead == NULL) { cout << "Singly: empty\n"; return; }
    cout << "Singly: ";
    NodeS* p = sHead;
    while (p != NULL) {
        cout << p->key << " ";
        p = p->next;
    }
    cout << endl;
}

//ДВУНАПРАВЛЕННЫЙ_СПИСОК

void dAddEnd(int v) {
    NodeD* n = new NodeD;
    n->key = v;
    n->next = NULL;
    if (dHead == NULL) {
        n->prev = NULL;
        dHead = n;
    } else {
        NodeD* p = dHead;
        while (p->next != NULL) p = p->next;
        p->next = n;
        n->prev = p;
    }
}

void dAddBegin(int v) {
    NodeD* n = new NodeD;
    n->key = v;
    n->next = dHead;
    n->prev = NULL;
    if (dHead != NULL) dHead->prev = n;
    dHead = n;
}

void dAddIdx(int idx, int v) {
    if (idx <= 0) { dAddBegin(v); return; }
    NodeD* p = dHead;
    for (int i = 0; i < idx - 1 && p != NULL; i++) p = p->next;
    if (p == NULL) { dAddEnd(v); return; }
    NodeD* n = new NodeD;
    n->key = v;
    n->next = p->next;
    n->prev = p;
    if (p->next != NULL) p->next->prev = n;
    p->next = n;
}

void dAddBefore(int val, int v) {
    NodeD* p = dHead;
    while (p != NULL && p->key != val) p = p->next;
    if (p == NULL) return;
    NodeD* n = new NodeD;
    n->key = v;
    n->prev = p->prev;
    n->next = p;
    if (p->prev != NULL) p->prev->next = n;
    else dHead = n;
    p->prev = n;
}

void dAddAfter(int val, int v) {
    NodeD* p = dHead;
    while (p != NULL && p->key != val) p = p->next;
    if (p == NULL) return;
    NodeD* n = new NodeD;
    n->key = v;
    n->prev = p;
    n->next = p->next;
    if (p->next != NULL) p->next->prev = n;
    p->next = n;
}

void dDelIdx(int idx) {
    if (dHead == NULL || idx < 0) return;
    NodeD* p = dHead;
    for (int i = 0; i < idx && p != NULL; i++) p = p->next;
    if (p == NULL) return;

    if (p->prev != NULL) p->prev->next = p->next;
    else dHead = p->next;
    if (p->next != NULL) p->next->prev = p->prev;
    delete p;
}

void dDelK(int idx, int k) {
    for (int i = 0; i < k; i++) dDelIdx(idx);
}

void dAddK(int idx, int k) {
    for (int i = 0; i < k; i++) dAddIdx(idx, 200 + i);
}

void dSort() {
    NodeD* sorted = NULL;
    while (dHead != NULL) {
        NodeD* cur = dHead;
        dHead = dHead->next;
        cur->next = NULL;
        cur->prev = NULL;

        if (sorted == NULL || cur->key < sorted->key) {
            cur->next = sorted;
            if (sorted != NULL) sorted->prev = cur;
            sorted = cur;
        } else {
            NodeD* p = sorted;
            while (p->next != NULL && p->next->key < cur->key) p = p->next;
            cur->next = p->next;
            if (p->next != NULL) p->next->prev = cur;
            cur->prev = p;
            p->next = cur;
        }
    }
    dHead = sorted;
}

void dDouble() {
    NodeD* p = dHead;
    while (p != NULL) {
        NodeD* n = new NodeD;
        n->key = p->key;
        n->next = p->next;
        n->prev = p;
        if (p->next != NULL) p->next->prev = n;
        p->next = n;
        p = n->next;
    }
}

void dPrint() {
    if (dHead == NULL) { cout << "Doubly: empty\n"; return; }
    cout << "Doubly: ";
    NodeD* p = dHead;
    while (p != NULL) {
        cout << p->key << " ";
        p = p->next;
    }
    cout << endl;
}

//ОСНОВА_ОСНОВ_ПО_ЗАДАНИЮ

int main() {
    int arr[] = {5, 2, 8, 1, 9};
    for (int i = 0; i < 5; i++) {
        sAddEnd(arr[i]);
        dAddEnd(arr[i]);
    }

    cout << "--- OSNOVA ---\n";
    sPrint();
    dPrint();

    cout << "\n--- Add begin / end / index ---\n";
    sAddBegin(0);  dAddBegin(0);
    sAddEnd(10);   dAddEnd(10);
    sAddIdx(2, 77); dAddIdx(2, 77);
    sPrint();
    dPrint();

    cout << "\n--- Add before / after value 5 ---\n";
    sAddBefore(5, 55); sAddAfter(5, 66);
    dAddBefore(5, 55); dAddAfter(5, 66);
    sPrint();
    dPrint();

    cout << "\n--- Delete K=2 from index 1 ---\n";
    sDelK(1, 2);
    dDelK(1, 2);
    sPrint();
    dPrint();

    cout << "\n--- Add K=2 from index 1 ---\n";
    sAddK(1, 2);
    dAddK(1, 2);
    sPrint();
    dPrint();

    cout << "\n--- Sort ---\n";
    sSort();
    dSort();
    sPrint();
    dPrint();

    cout << "\n--- Double ---\n";
    sDouble();
    dDouble();
    sPrint();
    dPrint();

    return 0;
}