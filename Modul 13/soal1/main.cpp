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