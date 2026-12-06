#include "circularlist.h"

bool isEmpty(List L) {
    if (L.First == Nil) {
        return true;
    } else {
        return false;
    }
}

void createList(List &L) {
    L.First = Nil;
}

address alokasi(infotype x) {
    address nodeBaru = new ElmList;
    nodeBaru->info = x;
    nodeBaru->next = Nil;
    return nodeBaru;
}

void dealokasi(address &nodeHapus) {
    if (nodeHapus != Nil) {
        nodeHapus->next = Nil;
        delete nodeHapus;
        nodeHapus = Nil;
    }
}

void insertFirst(List &L, address nodeBaru) {
    if (isEmpty(L)) {
        L.First = nodeBaru;
        nodeBaru->next = L.First;
    } else {
        address nodeBantu = L.First;
        while (nodeBantu->next != L.First) {
            nodeBantu = nodeBantu->next;
        }
        nodeBaru->next = L.First;
        nodeBantu->next = nodeBaru;
        L.First = nodeBaru;
    }
}

void insertAfter(List &L, address nodePrev, address nodeBaru) {
    if (nodePrev == Nil) {
        cout << "Node prev tidak valid!" << endl;
    } else {
        if (nodePrev->next == L.First) {
            insertLast(L, nodeBaru);
            return;
        } else {
            nodeBaru->next = nodePrev->next;
            nodePrev->next = nodeBaru;
        }
    }
}

void insertLast(List &L, address nodeBaru) {
    if (isEmpty(L)) {
        L.First = nodeBaru;
        nodeBaru->next = L.First;
    } else {
        address nodeBantu = L.First;
        while (nodeBantu->next != L.First) {
            nodeBantu = nodeBantu->next;
        }
        nodeBantu->next = nodeBaru;
        nodeBaru->next = L.First;
    }
}

void deleteFirst(List &L, address &nodeHapus) {
    if (isEmpty(L)) {
        cout << "List kosong!" << endl;
    } else {
        nodeHapus = L.First;
        if (L.First->next == L.First) {
            L.First = Nil;
            nodeHapus->next = Nil;
        } else {
            address nodeBantu = L.First;
            while (nodeBantu->next != L.First) {
                nodeBantu = nodeBantu->next;
            }
            L.First = L.First->next;
            nodeBantu->next = L.First;
            nodeHapus->next = Nil;
        }
    }
}

void deleteAfter(List &L, address nodePrev, address &nodeHapus) {
    if (isEmpty(L)) {
        cout << "List kosong!" << endl;
    } else {
        if (nodePrev != Nil && nodePrev->next != Nil) {
            nodeHapus = nodePrev->next;
            if (nodeHapus == L.First && nodeHapus->next == L.First) {
                L.First = Nil;
                nodeHapus->next = Nil;
            } else {
                if (nodeHapus == L.First) {
                    deleteFirst(L, nodeHapus);
                    return;
                }
                nodePrev->next = nodeHapus->next;
                nodeHapus->next = Nil;
            }
        } else {
            cout << "Node prev tidak valid!" << endl;
        }
    }
}

void deleteLast(List &L, address &nodeHapus) {
    if (isEmpty(L)) {
        cout << "List kosong!" << endl;
    } else {
        if (L.First->next == L.First) {
            nodeHapus = L.First;
            L.First = Nil;
            nodeHapus->next = Nil;
        } else {
            address nodeBantu = L.First;
            while (nodeBantu->next->next != L.First) {
                nodeBantu = nodeBantu->next;
            }
            nodeHapus = nodeBantu->next;
            nodeBantu->next = L.First;
            nodeHapus->next = Nil;
        }
    }
}

address findElm(List L, infotype x) {
    if (isEmpty(L)) {
        return Nil;
    } else {
        address nodeBantu = L.First;
        do {
            if (nodeBantu->info.nim == x.nim) {
                return nodeBantu;
            }
            nodeBantu = nodeBantu->next;
        } while (nodeBantu != L.First);
        return Nil;
    }
}

void printInfo(List L) {
    if (isEmpty(L)) {
        cout << "List kosong!" << endl;
    } else {
        address nodeBantu = L.First;
        do {
            cout << "Nama : " << nodeBantu->info.nama << endl;
            cout << "NIM  : " << nodeBantu->info.nim << endl;
            cout << "L/P  : " << nodeBantu->info.jenis_kelamin << endl;
            cout << "IPK  : " << nodeBantu->info.ipk << endl << endl;
            nodeBantu = nodeBantu->next;
        } while (nodeBantu != L.First);
    }
}