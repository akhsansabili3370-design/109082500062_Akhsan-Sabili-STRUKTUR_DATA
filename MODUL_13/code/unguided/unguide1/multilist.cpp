#include <iostream>
#include "multilist.h"
using namespace std;

boolean ListEmpty(listinduk L) { return L.first == Nil; }
boolean ListEmptyAnak(listanak L) { return L.first == Nil; }

void CreateList(listinduk &L) { L.first = Nil; L.last = Nil; }
void CreateListAnak(listanak &L) { L.first = Nil; L.last = Nil; }

address alokasi(infotypeinduk X) {
    address P = new elemen_list_induk;
    if (P != Nil) {
        P->info = X;
        CreateListAnak(P->lanak);
        P->next = Nil;
        P->prev = Nil;
    }
    return P;
}

address_anak alokasiAnak(infotypeanak X) {
    address_anak P = new elemen_list_anak;
    if (P != Nil) {
        P->info = X;
        P->next = Nil;
        P->prev = Nil;
    }
    return P;
}

void dealokasi(address P) {
    if (P == Nil) return;
    address_anak Q;
    while (!ListEmptyAnak(P->lanak)) {
        delFirstAnak(P->lanak, Q);
        dealokasiAnak(Q);
    }
    delete P;
}

void dealokasiAnak(address_anak P) { delete P; }

address findElm(listinduk L, infotypeinduk X) {
    address P = L.first;
    while (P != Nil && P->info != X) P = P->next;
    return P;
}

address_anak findElm(listanak Lanak, infotypeanak X) {
    address_anak P = Lanak.first;
    while (P != Nil && P->info != X) P = P->next;
    return P;
}

boolean fFindElm(listinduk L, address P) {
    address Q = L.first;
    while (Q != Nil && Q != P) Q = Q->next;
    return Q != Nil;
}

boolean fFindElmanak(listanak Lanak, address_anak P) {
    address_anak Q = Lanak.first;
    while (Q != Nil && Q != P) Q = Q->next;
    return Q != Nil;
}

address findBefore(listinduk L, address P) {
    return fFindElm(L, P) ? P->prev : Nil;
}

address_anak findBeforeAnak(listanak Lanak, infotypeinduk, address_anak P) {
    return fFindElmanak(Lanak, P) ? P->prev : Nil;
}

void insertFirst(listinduk &L, address P) {
    if (P == Nil) return;
    P->prev = Nil;
    P->next = L.first;
    if (ListEmpty(L)) L.last = P;
    else L.first->prev = P;
    L.first = P;
}

void insertAfter(listinduk &L, address P, address Prec) {
    if (P == Nil || Prec == Nil) return;
    P->prev = Prec;
    P->next = Prec->next;
    if (Prec->next == Nil) L.last = P;
    else Prec->next->prev = P;
    Prec->next = P;
}

void insertLast(listinduk &L, address P) {
    if (ListEmpty(L)) insertFirst(L, P);
    else insertAfter(L, P, L.last);
}

void insertFirstAnak(listanak &L, address_anak P) {
    if (P == Nil) return;
    P->prev = Nil;
    P->next = L.first;
    if (ListEmptyAnak(L)) L.last = P;
    else L.first->prev = P;
    L.first = P;
}

void insertAfterAnak(listanak &L, address_anak P, address_anak Prec) {
    if (P == Nil || Prec == Nil) return;
    P->prev = Prec;
    P->next = Prec->next;
    if (Prec->next == Nil) L.last = P;
    else Prec->next->prev = P;
    Prec->next = P;
}

void insertLastAnak(listanak &L, address_anak P) {
    if (ListEmptyAnak(L)) insertFirstAnak(L, P);
    else insertAfterAnak(L, P, L.last);
}

void delFirst(listinduk &L, address &P) {
    P = L.first;
    if (P == Nil) return;
    L.first = P->next;
    if (L.first == Nil) L.last = Nil;
    else L.first->prev = Nil;
    P->next = Nil;
}

void delLast(listinduk &L, address &P) {
    P = L.last;
    if (P == Nil) return;
    L.last = P->prev;
    if (L.last == Nil) L.first = Nil;
    else L.last->next = Nil;
    P->prev = Nil;
}

void delAfter(listinduk &L, address &P, address Prec) {
    P = (Prec == Nil) ? Nil : Prec->next;
    if (P == Nil) return;
    Prec->next = P->next;
    if (P->next == Nil) L.last = Prec;
    else P->next->prev = Prec;
    P->next = Nil;
    P->prev = Nil;
}

void delP(listinduk &L, infotypeinduk X) {
    address P = findElm(L, X);
    if (P == Nil) return;
    if (P == L.first) delFirst(L, P);
    else delAfter(L, P, P->prev);
    dealokasi(P);
}

void delFirstAnak(listanak &L, address_anak &P) {
    P = L.first;
    if (P == Nil) return;
    L.first = P->next;
    if (L.first == Nil) L.last = Nil;
    else L.first->prev = Nil;
    P->next = Nil;
}

void delLastAnak(listanak &L, address_anak &P) {
    P = L.last;
    if (P == Nil) return;
    L.last = P->prev;
    if (L.last == Nil) L.first = Nil;
    else L.last->next = Nil;
    P->prev = Nil;
}

void delAfterAnak(listanak &L, address_anak &P, address_anak Prec) {
    P = (Prec == Nil) ? Nil : Prec->next;
    if (P == Nil) return;
    Prec->next = P->next;
    if (P->next == Nil) L.last = Prec;
    else P->next->prev = Prec;
    P->next = Nil;
    P->prev = Nil;
}

void delPAnak(listanak &L, infotypeanak X) {
    address_anak P = findElm(L, X);
    if (P == Nil) return;
    if (P == L.first) delFirstAnak(L, P);
    else delAfterAnak(L, P, P->prev);
    dealokasiAnak(P);
}

void printInfo(listinduk L) {
    if (ListEmpty(L)) cout << "(list induk kosong)" << endl;
    for (address P = L.first; P != Nil; P = P->next) {
        cout << "Induk " << P->info << " -> anak: ";
        printInfoAnak(P->lanak);
    }
}

int nbList(listinduk L) {
    int n = 0;
    for (address P = L.first; P != Nil; P = P->next) n++;
    return n;
}

void printInfoAnak(listanak Lanak) {
    if (ListEmptyAnak(Lanak)) cout << "(kosong)";
    for (address_anak P = Lanak.first; P != Nil; P = P->next) cout << P->info << " ";
    cout << endl;
}

int nbListAnak(listanak Lanak) {
    int n = 0;
    for (address_anak P = Lanak.first; P != Nil; P = P->next) n++;
    return n;
}

void delAll(listinduk &L) {
    address P;
    while (!ListEmpty(L)) {
        delFirst(L, P);
        dealokasi(P);
    }
}
