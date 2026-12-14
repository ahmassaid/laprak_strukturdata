#include "multilist.h"

int main() {
    listinduk L;
    CreateList(L);

    insertFirst(L, alokasi(1));
    insertLast(L, alokasi(3));
    insertAfter(L, alokasi(2), findElm(L, 1));

    address P = findElm(L, 1);
    insertFirstAnak(P->lanak, alokasiAnak(10));
    insertLastAnak(P->lanak, alokasiAnak(30));
    insertAfterAnak(P->lanak, alokasiAnak(20), findElm(P->lanak, 10));

    P = findElm(L, 3);
    insertLastAnak(P->lanak, alokasiAnak(40));

    printInfo(L);
    cout << "Jumlah induk: " << nbList(L) << endl;

    delPAnak(findElm(L, 1)->lanak, 20);
    delp(L, 3);

    cout << "\nSetelah hapus:" << endl;
    printInfo(L);

    delAll(L);
    return 0;
}