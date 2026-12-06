#ifndef MLL_H
#define MLL_H

#include <iostream>
#include <string>

using namespace std;

struct DataMakanan {
    string idMakanan;
    string namaMakanan;
    float harga;
};

struct KategoriMakanan {
    string idKategori;
    string namaKategori;
};

typedef struct NodeMakanan *NodeParent;
typedef struct NodeKategori *NodeChild;

struct nodeChild {
    DataMakanan iddata;
    NodeChild next;
    NodeChild prev;
};

struct lisrAnak{
    NodeChild first;
    NodeChild last;
};

struct nodeParent {
    KategoriMakanan isidata;
    NodeParent next;
    NodeParent prev;
    lisrAnak child;
};

struct listInduk {
    NodeParent first;
    NodeParent last;
};

//isEmpty & createList
bool isEmptyInduk(listInduk LInduk);
bool isEmptyAnak(lisrAnak LAnak);
void createListInduk(listInduk &LInduk);
void createListAnak(lisrAnak &LAnak);

//alokasi & dealokasi
NodeParent alokasiNodeParent(string idKategori, string namaKategori);
NodeChild alokasiNodeChild(string idMakanan, string namaMakanan, float harga);
void dealokasiNodeParent(NodeParent &nodeInduk);
void dealokasiNodeChild(NodeChild &nodeAnak);

//operasi pada parent
void insertFirstInduk(listInduk &LInduk, NodeParent nodeBaruParent);
void insertLastInduk(listInduk &LInduk, NodeParent nodeBaruParent);
void insertAfterInduk(listInduk &LInduk, NodeParent nodeBaruParent, NodeParent nodePrevParent);
void deleteFirstInduk(listInduk &LInduk);
void deleteLastInduk(listInduk &LInduk);
void deleteAfterInduk(listInduk &LInduk, NodeParent nodePrevParent);
void findParentByID(listInduk LInduk, string idKategori);
void updateDataParentByID(listInduk &LInduk, string idKategori, string newNamaKategori);

//operasi pada child
void insertFirstChild(lisrAnak &LAnak, NodeChild nodeBaruChild);
void insertLastChild(lisrAnak &LAnak, NodeChild nodeBaruChild);
void insertAfterChild(lisrAnak &LAnak, NodeChild nodeBaruChild, NodeChild nodePrevChild);
void deleteFirstChild(lisrAnak &LAnak);
void deleteLastChild(lisrAnak &LAnak);
void deleteAfterChild(lisrAnak &LAnak, NodeChild nodePrevChild);
void findChildByID(lisrAnak LAnak, string idMakanan);
void updateDataChildByID(lisrAnak &LAnak, string idMakanan, string newNamaMakanan, float newHarga);

//operasi print
void printStrukturMLL(listInduk &LInduk);
void printListInduk(listInduk &LInduk);
void printListAnak(lisrAnak &LInduk, NodeParent nodeInduk);

// operasi hapus list
void hapusListInduk(listInduk &LInduk);
void hapusListAnak(lisrAnak &LAnak);    
#endif