#ifndef CIRCULARLIST_H
#define CIRCULARLIST_H

#include <iostream>
#include <string>

using namespace std;

#define Nil NULL

struct mahasiswa {
    string nama;
    string nim;
    char jenis_kelamin;
    float ipk;
};

typedef mahasiswa infotype;
typedef struct ElmList *address;

struct ElmList {
    infotype info;
    address next;
};

struct List {
    address First;
};

// isEmpty & createList
bool isEmpty(List L);
void createList(List &L);

// alokasi & dealokasi
address alokasi(infotype x);
void dealokasi(address &nodeHapus);

// operasi insert
void insertFirst(List &L, address nodeBaru);
void insertAfter(List &L, address nodePrev, address nodeBaru);
void insertLast(List &L, address nodeBaru);

// operasi delete
void deleteFirst(List &L, address &nodeHapus);
void deleteAfter(List &L, address nodePrev, address &nodeHapus);
void deleteLast(List &L, address &nodeHapus);

// operasi cari & cetak
address findElm(List L, infotype x);
void printInfo(List L);

#endif