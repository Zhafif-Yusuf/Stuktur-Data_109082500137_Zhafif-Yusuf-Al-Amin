# **Laporan Praktikum MODUL 10 - TREE (BAGIAN PERTAMA)**

# 

Zhafif Yusuf Al Amin \- 109082500137
## Dasar Teori

### A. Konsep Dasar Tree
#### 1. Definisi Tree
tree (pohon) adalah struktur data non-linier yang menyimpan data secara hierarkis. Berbeda dengan array, linked list, stack, dan queue yang datanya berurutan, data pada tree bercabang dari satu titik awal ke titik-titik di bawahnya. Tree tersusun dari node yang dihubungkan oleh garis (edge). Node paling atas disebut root, node yang berada tepat di bawah suatu node disebut child, dan node yang berada tepat di atasnya disebut parent. Node-node yang memiliki parent yang sama disebut sibling, sedangkan node yang tidak punya child disebut leaf.

#### 2. Binary Tree dan Binary Search Tree
Binary tree adalah tree yang setiap node-nya memiliki paling banyak dua child, yaitu child kiri (left) dan child kanan (right). Binary Search Tree (BST) adalah binary tree dengan aturan tambahan, yaitu semua nilai pada subtree kiri lebih kecil dari nilai node, dan semua nilai pada subtree kanan lebih besar dari nilai node. Aturan ini membuat pencarian data menjadi lebih cepat karena setiap perbandingan dapat membuang satu cabang tree. Pada praktikum ini, nilai yang sama (duplikat) tidak dimasukkan lagi ke dalam tree.

#### 3. Hubungan ADT dengan Struktur Data
Pada praktikum ini, BST diimplementasikan sebagai Abstract Data Type (ADT) menggunakan linked list yang dipisah menjadi beberapa file. File header (.h) berisi definisi tipe data dan deklarasi fungsi (prototype), file .cpp berisi implementasi fungsi-fungsi tersebut, dan main.cpp berisi program utama yang memanggil fungsi ADT. Setiap node dibuat dari struct yang berisi data (info) serta dua pointer, yaitu left dan right. Dengan pemisahan ini, program utama cukup memakai fungsi yang tersedia tanpa perlu tahu cara kerja tree di dalamnya.

### B. Operasi Dasar pada Binary Search Tree
#### 1.  Inisialisasi dan Alokasi Node
Fungsi createTree membuat tree dalam keadaan kosong dengan mengisi root dengan Nil (NULL). Fungsi isEmpty dipakai untuk mengecek apakah tree kosong. Setiap node dibuat secara dinamis dengan operator new pada fungsi alokasi, dengan left dan right diisi Nil, lalu dihapus dengan operator delete pada fungsi dealokasi agar memori kembali ke sistem.

#### 2. Operasi Penyisipan (Insert)
Insert menambahkan node baru pada posisi yang sesuai dengan aturan BST. Nilai baru dibandingkan dengan node saat ini. Jika lebih kecil, penelusuran lanjut ke kiri, dan jika lebih besar, lanjut ke kanan. Proses ini diulang secara rekursif sampai ditemukan posisi kosong (Nil), lalu node baru ditempatkan di sana. Karena bentuk BST ditentukan oleh urutan insert, urutan data yang berbeda dapat menghasilkan bentuk tree yang berbeda.

#### 3. Operasi Pencarian (Search)
Pencarian dimulai dari root. Jika nilai yang dicari lebih kecil dari node saat ini, pencarian lanjut ke kiri, dan jika lebih besar, lanjut ke kanan, sampai data ditemukan atau mencapai Nil. Pada guided, pencarian juga menampilkan parent, sibling, dan child dari node yang ditemukan.

#### 4. Operasi Penelusuran (Traversal)
Traversal adalah cara mengunjungi seluruh node pada tree. Ada tiga jenis traversal depth-first:
• Pre-order: root, child kiri, child kanan.
• In-order: child kiri, root, child kanan. Pada BST, hasil in-order selalu terurut naik.
• Post-order: child kiri, child kanan, root.

#### 5. Operasi Penghapusan (Delete)
Penghapusan node pada BST memiliki empat kasus. Pertama, node adalah leaf, sehingga langsung dihapus. Kedua, node hanya punya child kanan, sehingga digantikan oleh child kanannya. Ketiga, node hanya punya child kiri, sehingga digantikan oleh child kirinya. Keempat, node punya dua child, sehingga nilainya diganti dengan nilai successor (node paling kiri dari subtree kanan), lalu successor tersebut dihapus.

#### 6. Operasi Lain (Size, Height, Most Left, Most Right)
Size menghitung jumlah seluruh node, yaitu 1 ditambah size subtree kiri dan size subtree kanan. Height menghitung tinggi tree, yaitu jumlah level terdalam dari root. Mostleft adalah node paling kiri (nilai terkecil) dan mostright adalah node paling kanan (nilai terbesar).

## Guided 1

### 1. Queue

source code Guided 1
bst.h
```
#ifndef BST_H
#define BST_H
#define Nil NULL

#include <iostream>
using namespace std;

typedef struct BST *node;

struct BST
{
    int angka;
    node left, right;
};

typedef node BinTree;

bool isEmpty(BinTree tree);
void createTree(BinTree &tree);
node alokasi(int angka);
void dealokasi(node nodeHapus);

void insertNode(BinTree &tree, node nodeBaru);
void searchByData(BinTree tree, int angka);
void preOrder(BinTree tree);
void inOrder(BinTree tree);
void postOrder(BinTree tree);

bool deleteNode(BinTree &tree, int angka);
node mostRight(BinTree tree);
node mostLeft(BinTree tree);
void deleteTree(BinTree &tree);
int size(BinTree tree);
int height(BinTree tree);
#endif
```
bst.cpp
```
#include "bst.h"
#include <iostream>

using namespace std;
// NOTE : parameter tree disini maksudnya merujuk ke node; baik itu node root atau node lain dari tree

bool isEmpty(BinTree tree)
{
    if (tree == Nil)
    {
        return true;
    }
    else
    {
        return false;
    }
}

void createTree(BinTree &tree)
{
    tree = Nil;
}

node alokasi(int angkaInput)
{
    node nodeBaru = new BST;
    nodeBaru->angka = angkaInput;
    nodeBaru->left = Nil;
    nodeBaru->right = Nil;
    return nodeBaru;
}

void dealokasi(node nodeHapus)
{
    delete nodeHapus;
}

void insertNode(BinTree &tree, node nodeBaru)
{
    if (tree == Nil)
    {
        tree = nodeBaru;
        cout << "Node " << nodeBaru->angka << " berhasil ditambahkan ke dalam tree!" << endl;
        return;
    }
    else if (nodeBaru->angka < tree->angka)
    {
        insertNode(tree->left, nodeBaru);
    }
    else if (nodeBaru->angka > tree->angka)
    {
        insertNode(tree->right, nodeBaru);
    }
}

void searchByData(BinTree tree, int angkaCari)
{
    if (isEmpty(tree) == true)
    {
        cout << "Tree kosong!" << endl;
    }
    else
    {
        node nodeBantu = tree;
        node parent = Nil;
        bool ketemu = false;
        while (nodeBantu != Nil)
        {
            if (angkaCari < nodeBantu->angka)
            {
                parent = nodeBantu;
                nodeBantu = nodeBantu->left;
            }
            else if (angkaCari > nodeBantu->angka)
            {
                parent = nodeBantu;
                nodeBantu = nodeBantu->right;
            }
            else if (angkaCari == nodeBantu->angka)
            {
                ketemu = true;
                break;
            }
        }
        if (ketemu == false)
        {
            cout << "Data tidak ditemukan" << endl;
        }
        else if (ketemu == true)
        {
            cout << "Data ditemukan didalam tree!" << endl;
            cout << "Data Angka : " << nodeBantu->angka << endl;

            // menampilkan parentnya & pengecekan sibling
            node sibling = Nil;
            if (parent != Nil)
            {
                cout << "Parent : " << parent->angka << endl;
                if (parent->left == nodeBantu)
                {
                    sibling = parent->right;
                }
                else if (parent->right == nodeBantu)
                {
                    sibling = parent->left;
                }
            }
            else
            {
                cout << "Parent : - (node root)" << endl;
            }

            // menampilkan siblingnya
            if (sibling != Nil)
            {
                cout << "Sibling : " << sibling->angka << endl;
            }
            else
            {
                cout << "Sibling : - " << endl;
            }

            // menampilkan childnya
            if (nodeBantu->left != Nil)
            {
                cout << "Child kiri : " << nodeBantu->left->angka << endl;
            }
            else if (nodeBantu->left == Nil)
            {
                cout << "Child kiri : -" << endl;
            }
            if (nodeBantu->right != Nil)
            {
                cout << "Child kanan : " << nodeBantu->right->angka << endl;
            }
            else if (nodeBantu->right == Nil)
            {
                cout << "Child kanan : -" << endl;
            }
        }
    }
}

void preOrder(BinTree tree)
{ // tengah - kiri - kanan atau root - child kiri - child kanan
    if (tree == Nil)
    {
        return;
    }
    cout << tree->angka << " - ";
    preOrder(tree->left);
    preOrder(tree->right);
}

void inOrder(BinTree tree)
{ // kiri - tengah - kanan atau child kiri - root - child kanan
    if (tree == Nil)
    {
        return;
    }
    inOrder(tree->left);
    cout << tree->angka << " - ";
    inOrder(tree->right);
}

void postOrder(BinTree tree)
{ // kiri - kanan - tengah atau child kiri - child kanan - root
    if (tree == Nil)
    {
        return;
    }
    postOrder(tree->left);
    postOrder(tree->right);
    cout << tree->angka << " - ";
}

bool deleteNode(BinTree &tree, int angka)
{
    if (tree == Nil)
    {
        return false; // data tidak ditemukan di subtree ini
    }
    else
    {
        if (angka < tree->angka)
        {
            return deleteNode(tree->left, angka);
        }
        else if (angka > tree->angka)
        {
            return deleteNode(tree->right, angka);
        }
        else
        {
            // jika node yang mau dihapus ditemukan
            // Case 1 : node yang mau dihapus adalah leaf
            if (tree->left == Nil && tree->right == Nil)
            {
                node tmp = tree;
                tree = Nil;
                dealokasi(tmp);
            }
            // Case 2 : node yang mau dihapus hanya punya right child
            else if (tree->left == Nil)
            {
                node tmp = tree;
                tree = tree->right;
                dealokasi(tmp);
            }
            // Case 3 : node yang mau dihapus hanya punya left child
            else if (tree->right == Nil)
            {
                node tmp = tree;
                tree = tree->left;
                dealokasi(tmp);
            }
            // Case 4 : jika node yang mau dihapus punya dua child, maka ambil mostleft dari subtree kanan untuk menggantikan node yang mau dihapus
            else
            {
                // mostleft dari subtree kanan = node successor (node penerus)
                node successor = mostLeft(tree->right);
                // salin data successor ke node saat ini
                tree->angka = successor->angka;
                // hapus successor pada subtree kanan
                return deleteNode(tree->right, successor->angka);
            }
            return true; // berhasil dihapus
        }
    }
}

node mostRight(BinTree tree)
{
    while (tree->right != Nil)
    {
        tree = tree->right;
    }
    return tree;
}

node mostLeft(BinTree tree)
{
    while (tree->left != Nil)
    {
        tree = tree->left;
    }
    return tree;
}

void deleteTree(BinTree &tree)
{
    if (tree == Nil)
    {
        return;
    }
    else
    {
        deleteTree(tree->left);
        deleteTree(tree->right);
        dealokasi(tree);
        tree = Nil;
    }
}

int size(BinTree tree)
{ // mengembalikan jumlah semua node
    if (isEmpty(tree) == true)
    {
        return 0;
    }
    else
    {
        return 1 + size(tree->left) + size(tree->right);
    }
    cout << endl;
}

int height(BinTree tree)
{ // mengembalikan jumlah level tree
    if (isEmpty(tree) == true)
    {
        return -1; // tree kosong jika height = -1
    }
    else
    {
        int hl = height(tree->left);
        int hr = height(tree->right);
        int maxHeight;
        if (hl > hr)
        {
            maxHeight = hl;
        }
        else
        {
            maxHeight = hr;
        }
        return 1 + maxHeight;
    }
    cout << endl;
}
```
main.cpp
```
#include <iostream>
#include "bst.h"

using namespace std;

int main()
{
    BinTree tree;
    createTree(tree);

    int pilih, angka;

    do
    {
        cout << "========= MENU BST =========" << endl;
        cout << "1. Insert Node" << endl;
        cout << "2. Delete Node" << endl;
        cout << "3. Search Data" << endl;
        cout << "4. Tampilkan PreOrder" << endl;
        cout << "5. Tampilkan InOrder" << endl;
        cout << "6. Tampilkan PostOrder" << endl;
        cout << "7. Size Tree (jumlah node)" << endl;
        cout << "8. Height Tree (tinggi level)" << endl;
        cout << "9. Tampilkan mostright" << endl;
        cout << "10. Tampilkan mostleft" << endl;
        cout << "11. Delete Seluruh Tree" << endl;
        cout << "0. Keluar" << endl;
        cout << "pilihan anda : ";
        cin >> pilih;
        cout << endl;

        switch (pilih)
        {
        case 1:
            cout << "Masukkan angka: ";
            cin >> angka;
            insertNode(tree, alokasi(angka));
            cout << endl;
            break;

        case 2:
            if (isEmpty(tree) == true)
            {
                cout << "Tree kosong!" << endl;
            }
            else
            {
                cout << "Masukkan angka yang ingin dihapus: ";
                cin >> angka;
                if (deleteNode(tree, angka))
                {
                    cout << "Data " << angka << " berhasil dihapus!" << endl;
                }
                else
                {
                    cout << "Data " << angka << " tidak ditemukan!" << endl;
                }
            }
            cout << endl;
            break;

        case 3:
            if (isEmpty(tree) == true)
            {
                cout << "Tree kosong!" << endl;
            }
            else
            {
                cout << "Masukkan angka yang ingin dicari: ";
                cin >> angka;
                searchByData(tree, angka);
            }
            cout << endl;
            break;

        case 4:
            if (isEmpty(tree) == true)
            {
                cout << "Tree kosong!" << endl;
            }
            else
            {
                cout << "PreOrder : ";
                preOrder(tree);
                cout << endl;
            }
            cout << endl;
            break;

        case 5:
            if (isEmpty(tree) == true)
            {
                cout << "Tree kosong!" << endl;
            }
            else
            {
                cout << "InOrder : ";
                inOrder(tree);
                cout << endl;
            }
            cout << endl;
            break;

        case 6:
            if (isEmpty(tree) == true)
            {
                cout << "Tree kosong!" << endl;
            }
            else
            {
                cout << "PostOrder : ";
                postOrder(tree);
                cout << endl;
            }
            cout << endl;
            break;

        case 7:
            cout << "Size Tree = " << size(tree) << endl;
            cout << endl;
            break;

        case 8:
            cout << "Height Tree = " << height(tree) << endl;
            cout << endl;
            break;

        case 9:
            if (isEmpty(tree) == true)
            {
                cout << "Tree kosong!" << endl;
                cout << endl;
            }
            else
            {
                cout << "Mostright : " << mostRight(tree)->angka << endl;
                cout << endl;
            }
            break;

        case 10:
            if (isEmpty(tree) == true)
            {
                cout << "Tree kosong!" << endl;
                cout << endl;
            }
            else
            {
                cout << "Mostleft : " << mostLeft(tree)->angka << endl;
                cout << endl;
            }
            break;

        case 11:
            if (isEmpty(tree) == true)
            {
                cout << "Tree kosong!" << endl;
            }
            else
            {
                deleteTree(tree);
                cout << "Seluruh tree berhasil dihapus!" << endl;
            }
            cout << endl;
            break;

        case 0:
            cout << "Keluar dari program..." << endl;
            break;

        default:
            cout << "Pilihan tidak valid!" << endl;
            break;
        }

    } while (pilih != 0);

    return 0;
}
```
Sebuah program berbasis menu yang dimana Binary Search Tree dibuat dengan representasi pointer (linked list), tiap node berisi angka serta pointer left dan right. Lewat menu, pengguna dapat menambah node (insertNode), menghapus node (deleteNode, dengan empat kasus: leaf, hanya punya child kanan, hanya punya child kiri, dan punya dua child), serta mencari data (searchByData) yang akan menampilkan parent, sibling, dan child dari node yang ditemukan. Program juga dapat menampilkan isi tree secara PreOrder, InOrder, dan PostOrder, menghitung jumlah node (size) dan tinggi tree (height), menampilkan node paling kanan (mostRight) dan paling kiri (mostLeft), serta menghapus seluruh tree (deleteTree). Nilai yang sama dengan node yang sudah ada tidak dimasukkan lagi ke dalam tree.


## Unguided

### 1\.

source code unguided 1
bstree.h
```
#ifndef BSTREE_H
#define BSTREE_H
#define Nil NULL

#include <iostream>
using namespace std;

typedef int infotype;
typedef struct Node *address;

struct Node
{
    infotype info;
    address left, right;
};

address alokasi(infotype x);
void insertNode(address &root, infotype x);
address findNode(infotype x, address root);
void printInorder(address root);

int hitungJumlahNode(address root);
int hitungTotalInfo(address root, int start);
int hitungKedalaman(address root, int start);

void printPreorder(address root);
void printPostorder(address root);

#endif
```
bstree.cpp
```
#include "bstree.h"

address alokasi(infotype x)
{
    address nodeBaru = new Node;
    nodeBaru->info = x;
    nodeBaru->left = Nil;
    nodeBaru->right = Nil;
    return nodeBaru;
}

void insertNode(address &root, infotype x)
{
    if (root == Nil)
    {
        root = alokasi(x);
    }
    else if (x < root->info)
    {
        insertNode(root->left, x);
    }
    else if (x > root->info)
    {
        insertNode(root->right, x);
    }
}

address findNode(infotype x, address root)
{
    if (root == Nil || root->info == x)
    {
        return root;
    }
    else if (x < root->info)
    {
        return findNode(x, root->left);
    }
    else
    {
        return findNode(x, root->right);
    }
}

void printInorder(address root)
{
    if (root != Nil)
    {
        printInorder(root->left);
        cout << root->info << " - ";
        printInorder(root->right);
    }
}

int hitungJumlahNode(address root)
{
    if (root == Nil)
    {
        return 0;
    }
    return 1 + hitungJumlahNode(root->left) + hitungJumlahNode(root->right);
}

int hitungTotalInfo(address root, int start)
{ 
    if (root == Nil)
    {
        return start;
    }
    start = start + root->info;
    start = hitungTotalInfo(root->left, start);
    start = hitungTotalInfo(root->right, start);
    return start;
}

int hitungKedalaman(address root, int start)
{ 
    if (root == Nil)
    {
        return start;
    }
    int kiri = hitungKedalaman(root->left, start + 1);
    int kanan = hitungKedalaman(root->right, start + 1);
    if (kiri > kanan)
    {
        return kiri;
    }
    return kanan;
}

void printPreorder(address root)
{ 
    if (root != Nil)
    {
        cout << root->info << " - ";
        printPreorder(root->left);
        printPreorder(root->right);
    }
}

void printPostorder(address root)
{ 
    if (root != Nil)
    {
        printPostorder(root->left);
        printPostorder(root->right);
        cout << root->info << " - ";
    }
}
```
main.cpp
```
#include <iostream>
#include "bstree.h"

using namespace std;

int main()
{
    cout << "Hello World" << endl;
    address root = Nil;
    insertNode(root, 1);
    insertNode(root, 2);
    insertNode(root, 6);
    insertNode(root, 4);
    insertNode(root, 5);
    insertNode(root, 3);
    insertNode(root, 6);
    insertNode(root, 7);
    printInorder(root);
    cout << "\n";
    cout << "kedalaman : " << hitungKedalaman(root, 0) << endl;
    cout << "jumlah Node : " << hitungJumlahNode(root) << endl;
    cout << "total : " << hitungTotalInfo(root, 0) << endl;

    

    
    cout << "\n=== Soal 3 ===" << endl;
    address tree = Nil;
    insertNode(tree, 6);
    insertNode(tree, 4);
    insertNode(tree, 7);
    insertNode(tree, 2);
    insertNode(tree, 5);
    insertNode(tree, 1);
    insertNode(tree, 3);

    cout << "Pre-order  : ";
    printPreorder(tree);
    cout << endl;
    cout << "Post-order : ";
    printPostorder(tree);
    cout << endl;

    return 0;
}
```
### Output Unguided 1 :

##### Output 1

![Screenshot Output Unguided 1_1](https://raw.githubusercontent.com/Zhafif-Yusuf/Stuktur-Data_109082500137_Zhafif-Yusuf-Al-Amin/main/Modul%2010/output/OutputSoal1.png)

pada soal 1, adt binary search tree berbasis linked list (bstree.h, bstree.cpp, dan main.cpp) menggunakan struct node (info, left, right) dengan fungsi alokasi, insertnode rekursif, findnode (mengembalikan alamat node atau nil), serta printinorder (kiri–root–kanan); pemasukan data 1, 2, 6, 4, 5, 3, 6, 7 mengabaikan duplikasi 6 kedua sehingga menghasilkan urutan menaik 1 - 2 - 3 - 4 - 5 - 6 - 7. selanjutnya pada soal 2, hitungjumlahnode mengembalikan 1 ditambah jumlah node subtree kiri dan kanan (7), hitungtotalinfo menjumlahkan seluruh info mulai dari start (0) menjadi 28, dan hitungkedalaman mengambil maksimum kedalaman subtree kiri dan kanan dengan start + 1 menghasilkan 5 (jalur terdalam 1 - 2 - 6 - 4 - 5) yang semuanya sesuai output soal. terakhir pada soal 3, penyisipan data dengan urutan 6, 4, 7, 2, 5, 1, 3 membentuk struktur tree sesuai gambar sehingga printpreorder (root–kiri–kanan) menghasilkan 6 - 4 - 2 - 1 - 3 - 5 - 7 dan printpostorder (kiri–kanan–root) menghasilkan 1 - 3 - 2 - 5 - 4 - 7 - 6, keduanya selaras dengan penelusuran manual

## Kesimpulan 
Dari praktikum Modul 10, dipahami bahwa tree adalah struktur data hierarkis yang terdiri dari node dengan hubungan parent dan child, dan Binary Search Tree adalah binary tree yang nilai subtree kirinya lebih kecil dan subtree kanannya lebih besar dari node. Lewat representasi pointer (linked list), dipelajari cara membuat node dengan alokasi, menambah data dengan insertNode, mencari data dengan findNode, serta menghapus node pada empat kasus yang berbeda. Dipelajari juga bahwa traversal pre-order, in-order, dan post-order menghasilkan urutan berbeda dari tree yang sama, dan in-order pada BST selalu terurut naik. Selain itu, fungsi rekursif untuk menghitung jumlah node, total info, dan kedalaman tree menunjukkan bahwa sebagian besar operasi pada tree dapat diselesaikan dengan memecah masalah menjadi subtree kiri dan kanan. Yang paling penting, bentuk BST ditentukan oleh urutan insert, dan pointer left dan right harus dijaga dengan teliti supaya tidak terjadi akses ke node yang kosong (Nil).

## Referensi 
Laboratorium Informatika Telkom University. (2026). Modul 07 Praktikum Struktur Data: Queue. Bandung: Fakultas Informatika Telkom University.

Cormen, T. H., Leiserson, C. E., Rivest, R. L., & Stein, C. (2009). Introduction to Algorithms (3rd ed.). MIT Press.

Stroustrup, B. (2013). The C++ Programming Language (4th ed.). Addison-Wesley.

