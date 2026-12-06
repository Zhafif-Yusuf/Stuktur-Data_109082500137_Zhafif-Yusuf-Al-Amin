# **Laporan Praktikum MODUL 13 - MULTI LINKED LIST**

# 

Zhafif Yusuf Al Amin \- 109082500137
## Dasar Teori

### A. Konsep Dasar Multi Linked List
#### 1. Definisi Multi Linked List
Multi Linked List (MLL) adalah struktur data yang tersusun dari beberapa linked list yang saling terhubung. Setiap node pada list utama (list induk atau parent) memiliki list sendiri (list anak atau child). Dengan begitu, data yang berhubungan secara satu ke banyak (one to many) dapat disimpan dalam satu struktur, misalnya satu kategori makanan yang memiliki banyak menu makanan. Berbeda dengan linked list biasa yang hanya punya satu deret node, pada MLL setiap node induk membawa deretan node anaknya sendiri.

#### 2. Struktur Parent dan Child
Pada praktikum ini, list induk dan list anak sama-sama berupa doubly linked list, sehingga setiap node memiliki pointer next dan prev, dan setiap list memiliki pointer first dan last. Node induk (nodeParent) berisi data kategori (id dan nama kategori), pointer next dan prev, serta satu list anak (L_Anak). Node anak (nodeChild) berisi data makanan (id, nama, dan harga) serta pointer next dan prev. List kosong ditandai dengan first bernilai NULL.

#### 3. Hubungan ADT dengan Struktur Data
MLL diimplementasikan sebagai Abstract Data Type (ADT) yang dipisah menjadi beberapa file. File mll.h berisi definisi tipe data dan deklarasi fungsi (prototype), file mll.cpp berisi implementasi fungsi-fungsi tersebut, dan main.cpp berisi program utama yang memanggil fungsi ADT. Dengan pemisahan ini, program utama cukup memakai fungsi yang tersedia tanpa perlu tahu cara kerja list di dalamnya.

### B. Operasi Dasar pada Multi Linked List
#### 1. Inisialisasi dan Alokasi Node
Fungsi createListInduk dan createListAnak membuat list dalam keadaan kosong dengan mengisi first dan last dengan NULL. Fungsi isEmptyInduk dan isEmptyAnak dipakai untuk mengecek apakah list kosong. Node dibuat secara dinamis dengan operator new pada fungsi alokasiNodeParent dan alokasiNodeChild, lalu dihapus dengan operator delete pada fungsi dealokasi agar memori kembali ke sistem. Saat node parent dialokasikan, list anaknya langsung dibuat kosong.

#### 2. Operasi Penyisipan (Insert)
Penyisipan dapat dilakukan pada list induk maupun list anak dengan tiga cara, yaitu insert first (di awal), insert last (di akhir), dan insert after (setelah node tertentu). Jika list masih kosong, first dan last sama-sama menunjuk ke node baru. Jika sudah berisi, pointer next dan prev dari node di sekitarnya disambungkan ke node baru. Untuk menambah anak ke suatu kategori, list anak dari node parent tersebut dipakai, misalnya insertFirstChild(Kat1->L_Anak, node).

#### 3. Operasi Penghapusan (Delete)
Penghapusan juga memiliki tiga cara, yaitu delete first, delete last, dan delete after. Kasus khusus terjadi saat list hanya berisi satu node, sehingga first dan last dikembalikan ke NULL. Pada list induk, node parent yang dihapus harus menghapus seluruh anaknya terlebih dahulu dengan fungsi hapusListAnak, supaya tidak terjadi memory leak.

#### 4. Operasi Pencarian dan Pembaruan (Find dan Update)
Pencarian parent dilakukan dengan menelusuri list induk sampai id yang dicari ditemukan. Pencarian child lebih panjang karena child tersimpan di dalam parent, sehingga penelusuran dilakukan bertingkat, yaitu setiap parent ditelusuri satu per satu, lalu list anak di dalamnya ditelusuri. Pembaruan data (update) memakai cara penelusuran yang sama, lalu mengganti data pada node yang ditemukan.

#### 5. Operasi Penelusuran (Print)
Fungsi printStrukturMLL menampilkan seluruh isi MLL, yaitu setiap parent beserta anak-anaknya. Fungsi printListInduk hanya menampilkan list induk, dan printListAnak menampilkan list anak dari satu node parent. Jika list kosong, ditampilkan pesan bahwa list kosong.

#### 6. Operasi Lain (Size, Height, Most Left, Most Right) edit
edit Size menghitung jumlah seluruh node, yaitu 1 ditambah size subtree kiri dan size subtree kanan. Height menghitung tinggi tree, yaitu jumlah level terdalam dari root. Mostleft adalah node paling kiri (nilai terkecil) dan mostright adalah node paling kanan (nilai terbesar).

## Guided 1

### 1. Queue

source code Guided 1
mll.h
```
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
```
mll.cpp
```
#include "mll.h"
#include <iostream>
#include <string>

using namespace std;

// isEmpty & create list
bool isEmptyInduk(listInduk LInduk)
{
    if (LInduk.first == NULL)
    {
        return true;
    }
    else
    {
        return false;
    }
}

bool isEmptyAnak(listAnak LAnak)
{
    if (LAnak.first == NULL)
    {
        return true;
    }
    else
    {
        return false;
    }
}

void createListInduk(listInduk &LInduk)
{
    LInduk.first = LInduk.last = NULL;
}

void createListAnak(listAnak &LAnak)
{
    LAnak.first = LAnak.last = NULL;
}

// alokasi & dealokasi
NodeParent alokasiNodeParent(string idKategori, string namaKategori)
{
    NodeParent nodeBaruParent = new nodeParent;
    nodeBaruParent->isidata.idKategori = idKategori;
    nodeBaruParent->isidata.namaKategori = namaKategori;
    nodeBaruParent->next = NULL;
    nodeBaruParent->prev = NULL;
    createListAnak(nodeBaruParent->L_Anak);
    return nodeBaruParent;
}

NodeChild alokasiNodeChild(string idMakanan, string namaMakanan, float harga)
{
    NodeChild nodeBaruChild = new nodeChild;
    nodeBaruChild->isidata.idMakanan = idMakanan;
    nodeBaruChild->isidata.namaMakanan = namaMakanan;
    nodeBaruChild->isidata.harga = harga;
    nodeBaruChild->next = NULL;
    nodeBaruChild->prev = NULL;
    return nodeBaruChild;
}

void dealokasiNodeChild(NodeChild &nodeAnak)
{
    if (nodeAnak != NULL)
    {
        nodeAnak->next = nodeAnak->prev = NULL;
        delete nodeAnak;
        nodeAnak = NULL;
    }
}

void dealokasiNodeParent(NodeParent &nodeInduk)
{
    if (nodeInduk != NULL)
    {
        nodeInduk->next = nodeInduk->prev = NULL;
        delete nodeInduk;
        nodeInduk = NULL;
    }
}

// operasi pada parent
void insertFirstParent(listInduk &LInduk, NodeParent nodeBaruParent)
{
    if (isEmptyInduk(LInduk) == true)
    {
        LInduk.first = LInduk.last = nodeBaruParent;
    }
    else
    {
        nodeBaruParent->next = LInduk.first;
        LInduk.first->prev = nodeBaruParent;
        LInduk.first = nodeBaruParent;
    }
    cout << "Node parent " << nodeBaruParent->isidata.namaKategori << " berhasil ditambahkan kedalam urutan pertama di list Induk!" << endl;
}

void insertLastParent(listInduk &LInduk, NodeParent nodeBaruParent)
{
    if (isEmptyInduk(LInduk) == true)
    {
        LInduk.first = LInduk.last = nodeBaruParent;
    }
    else
    {
        nodeBaruParent->prev = LInduk.last;
        LInduk.last->next = nodeBaruParent;
        LInduk.last = nodeBaruParent;
    }
    cout << "Node parent " << nodeBaruParent->isidata.namaKategori << " berhasil ditambahkan kedalam urutan terakhir di list Induk!" << endl;
}

void insertAfterParent(listInduk &LInduk, NodeParent nodeBaruParent, NodeParent nodePrevParent)
{
    if (nodePrevParent == NULL)
    {
        cout << "Node Prev Parent tidak valid!" << endl;
    }
    else
    {
        if (nodePrevParent == LInduk.last)
        {
            insertLastParent(LInduk, nodeBaruParent);
            return;
        }
        else
        {
            nodeBaruParent->next = nodePrevParent->next;
            nodeBaruParent->prev = nodePrevParent;
            (nodePrevParent->next)->prev = nodeBaruParent;
            nodePrevParent->next = nodeBaruParent;
            cout << "Node parent " << nodeBaruParent->isidata.namaKategori << " berhasil ditambahkan kedalam list induk setelah node parent " << nodePrevParent->isidata.namaKategori << endl;
        }
    }
}

void deleteFirstParent(listInduk &LInduk)
{
    if (isEmptyInduk(LInduk) == true)
    {
        cout << "List Induk kosong!" << endl;
    }
    else
    {
        NodeParent nodeHapus = LInduk.first;
        if (LInduk.first == LInduk.last)
        { // KASUS KHUSUS 1 ELEMEN
            LInduk.first = NULL;
            LInduk.last = NULL;
        }
        else
        {
            LInduk.first = LInduk.first->next;
            LInduk.first->prev = NULL;
            nodeHapus->next = NULL;
        }
        if (nodeHapus->L_Anak.first != NULL)
        {
            hapusListAnak(nodeHapus->L_Anak);
        }
        dealokasiNodeParent(nodeHapus);
        cout << "Node pertama list induk berhasil dihapus beserta anak-anaknya!" << endl;
    }
}

void deleteLastParent(listInduk &LInduk)
{
    if (isEmptyInduk(LInduk) == true)
    {
        cout << "List Induk kosong!" << endl;
    }
    else
    {
        NodeParent nodeHapus = LInduk.last;
        if (LInduk.first == LInduk.last)
        {
            LInduk.first = NULL;
            LInduk.last = NULL;
        }
        else
        {
            LInduk.last = LInduk.last->prev;
            nodeHapus->prev = NULL;
            LInduk.last->next = NULL;
        }
        if (nodeHapus->L_Anak.first != NULL)
        {
            hapusListAnak(nodeHapus->L_Anak);
        }
        dealokasiNodeParent(nodeHapus);
        cout << "Node terakhir list induk berhasil dihapus beserta anak-anaknya!" << endl;
    }
}

void deleteAfterParent(listInduk &LInduk, NodeParent nodePrev)
{
    if (isEmptyInduk(LInduk) == true)
    {
        cout << "List induk kosong!" << endl;
    }
    else
    {
        if (nodePrev != NULL && nodePrev->next != NULL)
        {
            NodeParent nodeHapus = nodePrev->next;
            nodePrev->next = nodeHapus->next;
            if (nodeHapus->next != NULL)
            {
                (nodeHapus->next)->prev = nodePrev;
            }
            else
            {
                LInduk.last = nodePrev;
            }
            nodeHapus->next = NULL;
            if (nodeHapus->L_Anak.first != NULL)
            {
                hapusListAnak(nodeHapus->L_Anak);
            }
            dealokasiNodeParent(nodeHapus);
            cout << "Node parent setelah node " << nodePrev->isidata.namaKategori << " berhasil dihapus beserta anak-anaknya!" << endl;
        }
        else
        {
            cout << "Node prev tidak valid!" << endl;
        }
    }
}

void findParentByID(listInduk &LInduk, string IDCari)
{
    if (isEmptyInduk(LInduk) == true)
    {
        cout << "List induk kosong!" << endl;
    }
    else
    {
        NodeParent nodeBantu = LInduk.first;
        int index = 1;
        int ketemu = false;
        while (nodeBantu != NULL)
        {
            if (nodeBantu->isidata.idKategori == IDCari)
            {
                cout << "Data ID parent ditemukan pada list induk posisi ke-" << index << "!" << endl;
                cout << "ID : " << nodeBantu->isidata.idKategori << endl;
                cout << "Posisi dalam list induk : posisi ke-" << index << endl;
                cout << "Nama Kategori : " << nodeBantu->isidata.namaKategori << endl;
                ketemu = true;
                break;
            }
            else
            {
                nodeBantu = nodeBantu->next;
                index++;
            }
        }
        if (!ketemu)
        {
            cout << "Data ID parent tidak ditemukan didalam list induk!" << endl;
        }
    }
}

void updateDataParentByID(listInduk &LInduk, string IDCari, string newNamaKategori)
{
    if (isEmptyInduk(LInduk) == true)
    {
        cout << "List Induk kosong!" << endl;
    }
    else
    {
        NodeParent nodeBantu = LInduk.first;
        bool ketemu = false;
        while (nodeBantu != NULL)
        {
            if (nodeBantu->isidata.idKategori == IDCari)
            {
                // Proses Update
                nodeBantu->isidata.namaKategori = newNamaKategori;
                cout << "Update Parent Berhasil!" << endl;
                cout << "Node parent dengan ID " << IDCari << " berhasil diupdate menjadi : " << endl;
                cout << "Nama Kategori baru  : " << newNamaKategori << endl;
                ketemu = true;
                break;
            }
            else
            {
                nodeBantu = nodeBantu->next;
            }
        }
        if (!ketemu)
        {
            cout << "Parent dengan ID " << IDCari << " tidak ditemukan" << endl;
        }
    }
}

// operasi pada child
void insertFirstChild(listAnak &LAnak, NodeChild nodeBaruChild)
{
    if (isEmptyAnak(LAnak))
    {
        LAnak.first = LAnak.last = nodeBaruChild;
    }
    else
    {
        nodeBaruChild->next = LAnak.first;
        LAnak.first->prev = nodeBaruChild;
        LAnak.first = nodeBaruChild;
    }
    cout << "Node child " << nodeBaruChild->isidata.namaMakanan << " berhasil ditambahkan kedalam urutan pertama di list Anak!" << endl;
}

void insertLastChild(listAnak &LAnak, NodeChild nodeBaruChild)
{
    if (isEmptyAnak(LAnak))
    {
        LAnak.first = LAnak.last = nodeBaruChild;
    }
    else
    {
        nodeBaruChild->prev = LAnak.last;
        LAnak.last->next = nodeBaruChild;
        LAnak.last = nodeBaruChild;
    }
    cout << "Node child " << nodeBaruChild->isidata.namaMakanan << " berhasil ditambahkan kedalam urutan terakhir di list Anak!" << endl;
}

void insertAfterChild(listAnak &LAnak, NodeChild nodeBaruChild, NodeChild nodePrevChild)
{
    if (nodePrevChild == NULL)
    {
        cout << "Node Prev Parent tidak valid!" << endl;
    }
    else
    {
        if (nodePrevChild == LAnak.last)
        {
            insertLastChild(LAnak, nodeBaruChild);
            return;
        }
        else
        {
            nodeBaruChild->next = nodePrevChild->next;
            nodeBaruChild->prev = nodePrevChild;
            (nodePrevChild->next)->prev = nodeBaruChild;
            nodePrevChild->next = nodeBaruChild;
            cout << "Node child " << nodeBaruChild->isidata.namaMakanan << " berhasil ditambahkan kedalam list anak setelah node child " << nodePrevChild->isidata.namaMakanan << endl;
        }
    }
}

void deleteFirstChild(listAnak &LAnak)
{
    if (isEmptyAnak(LAnak) == true)
    {
        cout << "List anak kosong!" << endl;
    }
    else
    {
        NodeChild nodeHapus = LAnak.first;
        if (LAnak.first == LAnak.last)
        { // KASUS KHUSUS 1 ELEMEN
            LAnak.first = NULL;
            LAnak.last = NULL;
        }
        else
        {
            LAnak.first = LAnak.first->next;
            LAnak.first->prev = NULL;
            nodeHapus->next = NULL;
        }
        dealokasiNodeChild(nodeHapus);
        cout << "Node pertama list anak berhasil dihapus!" << endl;
    }
}

void deleteLastChild(listAnak &LAnak)
{
    if (isEmptyAnak(LAnak) == true)
    {
        cout << "List anak kosong!" << endl;
    }
    else
    {
        NodeChild nodeHapus = LAnak.last;
        if (LAnak.first == LAnak.last)
        {
            LAnak.first = NULL;
            LAnak.last = NULL;
        }
        else
        {
            LAnak.last = LAnak.last->prev;
            nodeHapus->prev = NULL;
            LAnak.last->next = NULL;
        }
        dealokasiNodeChild(nodeHapus);
        cout << "Node terakhir list anak berhasil dihapus!" << endl;
    }
}

void deleteAfterChild(listAnak &LAnak, NodeChild nodePrev)
{
    if (isEmptyAnak(LAnak) == true)
    {
        cout << "List induk kosong!" << endl;
    }
    else
    {
        if (nodePrev != NULL && nodePrev->next != NULL)
        {
            NodeChild nodeHapus = nodePrev->next;
            nodePrev->next = nodeHapus->next;
            if (nodeHapus->next != NULL)
            {
                (nodeHapus->next)->prev = nodePrev;
            }
            else
            {
                LAnak.last = nodePrev;
            }
            nodeHapus->next = NULL;
            dealokasiNodeChild(nodeHapus);
            cout << "Node child setelah node " << nodePrev->isidata.namaMakanan << " berhasil dihapus!" << endl;
        }
        else
        {
            cout << "Node prev tidak valid!" << endl;
        }
    }
}

void findChildByID(listInduk &LInduk, string IDCari)
{
    if (isEmptyInduk(LInduk) == true)
    {
        cout << "List induk kosong!" << endl;
    }
    else
    {
        NodeParent nodeBantuParent = LInduk.first;
        int indexParent = 1;
        int ketemu = false;
        while (nodeBantuParent != NULL)
        {
            NodeChild nodeBantuChild = nodeBantuParent->L_Anak.first;
            int indexChild = 1;
            while (nodeBantuChild != NULL)
            {
                if (nodeBantuChild->isidata.idMakanan == IDCari)
                {
                    cout << "Data ID child ditemukan pada list anak dari node parent " << nodeBantuParent->isidata.namaKategori << " pada posisi ke-" << indexChild << "!" << endl;
                    cout << "--- Data Child ---" << endl;
                    cout << "ID Child : " << nodeBantuChild->isidata.idMakanan << endl;
                    cout << "Posisi dalam list anak : posisi ke-" << indexChild << endl;
                    cout << "Nama Makanan : " << nodeBantuChild->isidata.namaMakanan << endl;
                    cout << "Harga : " << nodeBantuChild->isidata.harga << endl;
                    cout << "---------------------------" << endl;
                    cout << "--- Data Parent ---" << endl;
                    cout << "ID Parent : " << nodeBantuParent->isidata.idKategori << endl;
                    cout << "Posisi dalam list induk : posisi ke-" << indexParent << endl;
                    cout << "Nama kategori : " << nodeBantuParent->isidata.namaKategori << endl;
                    ketemu = true;
                    break;
                }
                else
                {
                    nodeBantuChild = nodeBantuChild->next;
                    indexChild++;
                }
            }
            if (ketemu)
            {
                break;
            }
            else
            {
                nodeBantuParent = nodeBantuParent->next;
                indexParent++;
            }
        }
        if (!ketemu)
        {
            cout << "Data ID child tidak ditemukan didalam list anak!" << endl;
        }
    }
}

void updateDataChildByID(listInduk &LInduk, string IDCari, string newNamaMakanan, float newHarga)
{
    if (isEmptyInduk(LInduk) == true)
    {
        cout << "List Induk kosong!" << endl;
    }
    else
    {
        NodeParent nodeBantuParent = LInduk.first;
        bool ketemu = false;
        // Loop Parent (karena child ada di dalam parent)
        while (nodeBantuParent != NULL)
        {
            NodeChild nodeBantuChild = nodeBantuParent->L_Anak.first;
            // Loop Child
            while (nodeBantuChild != NULL)
            {
                if (nodeBantuChild->isidata.idMakanan == IDCari)
                {
                    // Proses Update
                    nodeBantuChild->isidata.namaMakanan = newNamaMakanan;
                    nodeBantuChild->isidata.harga = newHarga;
                    cout << "Update Child Berhasil!" << endl;
                    cout << "Lokasi : Ada di dalam Parent " << nodeBantuParent->isidata.namaKategori << endl;
                    cout << "Node child dengan ID " << IDCari << " berhasil diupdate menjadi : " << endl;
                    cout << "Nama Makanan Baru  : " << newNamaMakanan << endl;
                    cout << "Harga Baru : " << newHarga << endl;
                    ketemu = true;
                    break; // Break loop child
                }
                else
                {
                    nodeBantuChild = nodeBantuChild->next;
                }
            }
            if (ketemu)
            {
                break; // Break loop parent jika sudah ketemu di dalam
            }
            else
            {
                nodeBantuParent = nodeBantuParent->next;
            }
        }
        if (!ketemu)
        {
            cout << "Child dengan ID " << IDCari << " tidak ditemukan di parent manapun." << endl;
        }
    }
}

// operasi print
void printStrukturMLL(listInduk &LInduk)
{
    if (isEmptyInduk(LInduk))
    {
        cout << "List induk kosong!" << endl;
    }
    else
    {
        NodeParent nodeBantuParent = LInduk.first;
        int indexParent = 1;
        while (nodeBantuParent != NULL)
        {
            cout << "=== Parent " << indexParent << " ===" << endl;
            cout << "ID Kategori : " << nodeBantuParent->isidata.idKategori << endl;
            cout << "Nama Kategori : " << nodeBantuParent->isidata.namaKategori << endl;

            // print list anak dari node parentnya
            NodeChild nodeBantuChild = nodeBantuParent->L_Anak.first;
            if (nodeBantuChild == NULL)
            {
                cout << "  (tidak ada child)" << endl;
            }
            else
            {
                int indexChild = 1;
                while (nodeBantuChild != NULL)
                {
                    cout << "  - Child " << indexChild << " :" << endl;
                    cout << "      ID Makanan : " << nodeBantuChild->isidata.idMakanan << endl;
                    cout << "      Nama Makanan : " << nodeBantuChild->isidata.namaMakanan << endl;
                    cout << "      Harga : " << nodeBantuChild->isidata.harga << endl;
                    nodeBantuChild = nodeBantuChild->next;
                    indexChild++;
                }
            }
            cout << "---------------------------" << endl;
            nodeBantuParent = nodeBantuParent->next;
            indexParent++;
        }
    }
}

void printListInduk(listInduk &LInduk)
{
    if (isEmptyInduk(LInduk))
    {
        cout << "List induk Kosong!" << endl;
    }
    else
    {
        NodeParent nodeBantuParent = LInduk.first;
        int index = 1;
        while (nodeBantuParent != NULL)
        {
            cout << "=== Parent " << index << " ===" << endl;
            cout << "ID Kategori : " << nodeBantuParent->isidata.idKategori << endl;
            cout << "Nama Kategori : " << nodeBantuParent->isidata.namaKategori << endl;
            cout << "---------------------------" << endl;
            nodeBantuParent = nodeBantuParent->next;
            index++;
        }
    }
}

void printListAnak(listInduk &LInduk, NodeParent nodeInduk)
{
    if (isEmptyInduk(LInduk) == true || nodeInduk == NULL)
    {
        cout << "List induk kosong atau node induk tidak valid!" << endl;
    }
    else
    {
        NodeChild nodeBantuChild = nodeInduk->L_Anak.first;
        if (nodeBantuChild == NULL)
        {
            cout << "node parent " << nodeInduk->isidata.namaKategori << " tidak memiliki list anak!" << endl;
        }
        else
        {
            cout << "=== List Anak Node Parent " << nodeInduk->isidata.namaKategori << " ===" << endl;
            int index = 1;
            while (nodeBantuChild != NULL)
            {
                cout << "Child " << index << " :" << endl;
                cout << "ID Makanan : " << nodeBantuChild->isidata.idMakanan << endl;
                cout << "Nama Makanan : " << nodeBantuChild->isidata.namaMakanan << endl;
                cout << "Harga : " << nodeBantuChild->isidata.harga << endl;
                cout << "---------------------------" << endl;
                nodeBantuChild = nodeBantuChild->next;
                index++;
            }
        }
    }
}

// operasi hapus list
void hapusListInduk(listInduk &LInduk)
{
    NodeParent nodeBantu = LInduk.first;
    while (nodeBantu != NULL)
    {
        NodeParent nodeHapus = nodeBantu;
        nodeBantu = nodeBantu->next;
        // panggil prosedur hapusListAnak() untuk menghapus child-child nya
        hapusListAnak(nodeHapus->L_Anak);
        dealokasiNodeParent(nodeHapus);
    }
    LInduk.first = LInduk.last = NULL;
}

void hapusListAnak(listAnak &LAnak)
{
    NodeChild nodeBantu = LAnak.first;
    while (nodeBantu != NULL)
    {
        NodeChild nodeHapus = nodeBantu;
        nodeBantu = nodeBantu->next;
        dealokasiNodeChild(nodeHapus);
    }
    LAnak.first = LAnak.last = NULL;
}
```
main.cpp
```
#include "mll.h"
#include <iostream>

using namespace std;

int main()
{
    // 1. Inisialisasi List
    listInduk L;
    createListInduk(L);
    cout << "=== MENU RESTORAN DIBUAT ===" << endl
         << endl;

    // 2. Membuat Data Parent (Kategori Makanan)
    // Kita simpan pointer-nya agar mudah memasukkan anak nanti
    NodeParent Kat1 = alokasiNodeParent("K01", "Makanan Berat");
    insertFirstParent(L, Kat1);

    NodeParent Kat2 = alokasiNodeParent("K02", "Minuman");
    insertAfterParent(L, Kat2, Kat1);

    NodeParent Kat3 = alokasiNodeParent("K03", "Dessert");
    insertLastParent(L, Kat3);

    cout << endl;

    // 3. Memasukkan Data Child (Menu Makanan) ke Kategori Tertentu

    // --> Isi Kategori Makanan Berat (K01)
    NodeChild Mkn1 = alokasiNodeChild("M01", "Nasi Goreng Spesial", 25000);
    insertFirstChild(Kat1->L_Anak, Mkn1);

    NodeChild Mkn2 = alokasiNodeChild("M02", "Ayam Bakar Madu", 30000);
    insertLastChild(Kat1->L_Anak, Mkn2);

    // --> Isi Kategori Minuman (K02)
    NodeChild Min1 = alokasiNodeChild("D01", "Es Teh Manis", 5000);
    insertLastChild(Kat2->L_Anak, Min1);

    NodeChild Min2 = alokasiNodeChild("D02", "Jus Alpukat", 15000);
    insertFirstChild(Kat2->L_Anak, Min2);

    // --> Isi Kategori Dessert (K03)
    NodeChild Des1 = alokasiNodeChild("S01", "Puding Coklat", 10000);
    insertLastChild(Kat3->L_Anak, Des1);
    cout << endl;

    cout << "=== TAMPILAN AWAL MENU ===" << endl;
    printStrukturMLL(L);
    cout << endl;

    // 4. Test Pencarian (Find)
    cout << "=== TEST PENCARIAN ===" << endl;
    findParentByID(L, "K02"); // Cari Kategori Minuman
    cout << "---------------------------" << endl;
    findChildByID(L, "M01"); // Cari Nasi Goreng
    cout << "---------------------------" << endl;
    findChildByID(L, "X99"); // Cari data ngawur (harus not found)
    cout << "---------------------------" << endl;
    cout << endl;

    // 5. Test Update Data
    cout << "=== TEST UPDATE ===" << endl;
    // Update Nama Kategori (Parent)
    // Mengubah "Dessert" menjadi "Makanan Penutup"
    updateDataParentByID(L, "K03", "Makanan Penutup");
    cout << "---------------------------" << endl;

    // Update Data Makanan (Child)
    // Mengubah "Nasi Goreng Spesial" jadi "Nasgor Gila", harga naik jadi 28000
    updateDataChildByID(L, "M01", "Nasgor Gila", 28000);
    cout << "---------------------------" << endl;

    cout << "\n=== SETELAH UPDATE ===" << endl;
    // Kita cek apakah data berubah
    printListInduk(L); // Cek nama kategori saja
    cout << endl;
    printListAnak(L, Kat1); // Cek list anak di kategori 1
    cout << endl;

    // 6. Test Penghapusan (Delete)
    cout << "=== TEST DELETE ===" << endl;

    // Hapus Child: Hapus Jus Alpukat (D02) dari Minuman
    cout << "> Menghapus Child D02..." << endl;
    deleteFirstChild(Kat2->L_Anak);

    // Hapus Parent: Hapus Kategori Dessert/Makanan Penutup (K03)
    // DeleteLastParent akan menghapus elemen terakhir (K03)
    cout << "> Menghapus Parent Terakhir (K03)..." << endl;
    deleteLastParent(L);

    cout << "\n=== TAMPILAN AKHIR MENU ===" << endl;
    printStrukturMLL(L);

    return 0;
}
```
Sebuah program yang dimana Multi Linked List dibuat untuk menyimpan menu restoran, dengan kategori makanan sebagai parent dan menu makanan sebagai child. Awalnya dibuat tiga parent, yaitu Makanan Berat (K01), Minuman (K02), dan Dessert (K03), lalu masing-masing diisi child dengan insertFirstChild dan insertLastChild, sehingga urutan child bergantung pada cara penyisipannya (misalnya Jus Alpukat masuk di depan Es Teh Manis). Setelah struktur ditampilkan dengan printStrukturMLL, program menguji pencarian (findParentByID dan findChildByID, termasuk ID X99 yang tidak ditemukan), pembaruan data (K03 menjadi Makanan Penutup dan M01 menjadi Nasgor Gila dengan harga 28000), lalu penghapusan child D02 dengan deleteFirstChild dan parent terakhir K03 dengan deleteLastParent. Pada tampilan akhir, Minuman hanya berisi Es Teh Manis dan kategori Makanan Penutup sudah hilang beserta anaknya.


## Unguided

### 1\.

source code unguided 1
circularlist.h
```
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
```
circularlist.cpp
```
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
```
main.cpp
```
#include "circularlist.h"

address createData(string nama, string nim, char jenis_kelamin, float ipk) {
    infotype dataMhs;
    dataMhs.nama = nama;
    dataMhs.nim = nim;
    dataMhs.jenis_kelamin = jenis_kelamin;
    dataMhs.ipk = ipk;
    address nodeBaru = alokasi(dataMhs);
    return nodeBaru;
}

int main() {
    cout << "Zhafif Yusuf Al Amin" << endl;
    cout << "109082500137" << endl << endl;

    List L, A, B, L2;
    address node1 = Nil;
    address node2 = Nil;
    infotype dataCari;
    createList(L);

    cout << "coba insert first, last, dan after" << endl;
    node1 = createData("Danu", "04", 'l', 4.0);
    insertFirst(L, node1);

    node1 = createData("Fahmi", "06", 'l', 3.45);
    insertLast(L, node1);

    node1 = createData("Bobi", "02", 'l', 3.71);
    insertFirst(L, node1);

    node1 = createData("Ali", "01", 'l', 3.3);
    insertFirst(L, node1);

    node1 = createData("Gita", "07", 'p', 3.75);
    insertLast(L, node1);

    dataCari.nim = "07";
    node1 = findElm(L, dataCari);
    node2 = createData("Cindi", "03", 'p', 3.5);
    insertAfter(L, node1, node2);

    dataCari.nim = "02";
    node1 = findElm(L, dataCari);
    node2 = createData("Hilmi", "08", 'p', 3.3);
    insertAfter(L, node1, node2);

    dataCari.nim = "04";
    node1 = findElm(L, dataCari);
    node2 = createData("Eli", "05", 'p', 3.4);
    insertAfter(L, node1, node2);

    printInfo(L);
    return 0;
}
```
### Output Unguided 1 :

##### Output 1

![Screenshot Output Unguided 1_1](https://raw.githubusercontent.com/Zhafif-Yusuf/Stuktur-Data_109082500137_Zhafif-Yusuf-Al-Amin/main/Modul%2013/output/OutputSoal1.png)

Program ini membuat ADT Circular Linked List untuk data mahasiswa, yaitu list yang pointer next node terakhirnya menunjuk kembali ke node pertama (First), sehingga penelusuran berhenti saat kembali ke First (do-while). Di main.cpp, data dimasukkan dengan insertFirst, insertLast, dan insertAfter, dengan posisi node dicari lewat findElm berdasarkan NIM. Hasil akhirnya, printInfo menampilkan urutan Ali, Bobi, Hilmi, Danu, Eli, Fahmi, Gita, dan Cindi.


## Kesimpulan 
Dari praktikum Modul 13, dipahami bahwa Multi Linked List adalah gabungan beberapa linked list, yaitu list induk yang setiap node-nya memiliki list anak sendiri, sehingga cocok untuk data yang berhubungan satu ke banyak seperti kategori dan menu makanan. Lewat ADT yang dibuat di mll.h, mll.cpp, dan main.cpp, dipelajari cara menyisipkan, menghapus, mencari, memperbarui, dan menampilkan data pada list induk maupun list anak. Dipelajari juga bahwa pencarian dan pembaruan child harus menelusuri setiap parent terlebih dahulu, dan bahwa penghapusan parent harus ikut menghapus seluruh anaknya agar tidak terjadi memory leak. Yang paling penting, pointer next, prev, first, dan last pada kedua level list harus dijaga dengan teliti, terutama pada kasus list yang hanya berisi satu node.

## Referensi 
Laboratorium Informatika Telkom University. (2026). Modul 07 Praktikum Struktur Data: Queue. Bandung: Fakultas Informatika Telkom University.

Cormen, T. H., Leiserson, C. E., Rivest, R. L., & Stein, C. (2009). Introduction to Algorithms (3rd ed.). MIT Press.

Stroustrup, B. (2013). The C++ Programming Language (4th ed.). Addison-Wesley.

