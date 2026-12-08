#include <iostream>
#include "multilist.h"
using namespace std;

void tampil(const char *judul, listinduk L) {
    cout << "\n== " << judul << " ==" << endl;
    printInfo(L);
}

int main() {
    listinduk L;
    CreateList(L);

    insertFirst(L, alokasi(2));
    insertFirst(L, alokasi(1));
    insertLast(L, alokasi(4));
    insertAfter(L, alokasi(3), findElm(L, 2));
    insertLast(L, alokasi(5));
    tampil("Insert induk", L);

    address induk = findElm(L, 1);
    insertFirstAnak(induk->lanak, alokasiAnak(11));
    insertLastAnak(induk->lanak, alokasiAnak(14));
    insertAfterAnak(induk->lanak, alokasiAnak(12), findElm(induk->lanak, 11));
    insertAfterAnak(induk->lanak, alokasiAnak(13), findElm(induk->lanak, 12));
    insertLastAnak(induk->lanak, alokasiAnak(15));
    insertLastAnak(findElm(L, 3)->lanak, alokasiAnak(31));
    tampil("Insert anak", L);

    address_anak A = findElm(induk->lanak, 13);
    cout << "\nJumlah induk: " << nbList(L) << endl;
    cout << "Jumlah anak induk 1: " << nbListAnak(induk->lanak) << endl;
    cout << "Induk 1 ada di list: " << (fFindElm(L, induk) ? "ya" : "tidak") << endl;
    cout << "Anak 13 ada di list: " << (fFindElmanak(induk->lanak, A) ? "ya" : "tidak") << endl;
    cout << "Sebelum induk 3: " << findBefore(L, findElm(L, 3))->info << endl;
    cout << "Sebelum anak 13: " << findBeforeAnak(induk->lanak, 1, A)->info << endl;

    address_anak Q;
    delFirstAnak(induk->lanak, Q);
    dealokasiAnak(Q);
    delLastAnak(induk->lanak, Q);
    dealokasiAnak(Q);
    delAfterAnak(induk->lanak, Q, findElm(induk->lanak, 12));
    dealokasiAnak(Q);
    delPAnak(induk->lanak, 14);
    tampil("Delete anak", L);

    address P;
    delFirst(L, P);
    dealokasi(P);
    delLast(L, P);
    dealokasi(P);
    delAfter(L, P, findElm(L, 2));
    dealokasi(P);
    delP(L, 4);
    tampil("Delete induk", L);

    delAll(L);
    tampil("Delete all", L);
    return 0;
}
