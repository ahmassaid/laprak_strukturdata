# <h1 align="center">Laporan Praktikum Modul 10 - tree(Bagian Pertama)</h1>
<p align="center">Ahmas Sa'id - 109082500045</p>

## Dasar Teori

Tree adalah struktur data non-linear yang tersusun dari node-node dengan hubungan induk dan anak. Binary Search Tree (BST) adalah tree biner dengan aturan tertentu: setiap node memiliki paling banyak dua anak, nilai pada subtree kiri selalu lebih kecil dari nilai node, dan nilai pada subtree kanan selalu lebih besar. Aturan ini membuat proses penyisipan dan pencarian data dapat mengikuti satu jalur dari akar ke bawah. Karena struktur tree bersifat berulang (setiap subtree juga sebuah tree), operasinya umumnya ditulis secara rekursif, yaitu fungsi yang memanggil dirinya sendiri sampai mencapai kondisi berhenti.

## Unguided

### 1. bstree.h

```cpp
#ifndef BSTREE_H
#define BSTREE_H

#include <iostream>

#define Nil NULL

typedef int infotype;

struct Node {
    infotype info;
    Node *left;
    Node *right;
};

typedef Node* address;

address alokasi(infotype x);
void insertNode(address &root, infotype x);
address findNode(infotype x, address root);

void printInorder(address root);
void printPreorder(address root);
void printPostorder(address root);

int hitungJumlahNode(address root);
int hitungTotalInfo(address root, int start);
int hitungKedalaman(address root, int start);

#endif
```
File `bstree.h` adalah file header yang memuat deklarasi tipe data dan fungsi. Struct `Node` terdiri dari `info` untuk menyimpan nilai, serta `left` dan `right` yang menunjuk ke anak kiri dan anak kanan. `typedef Node* address` dipakai agar penulisan pointer lebih ringkas, dan `Nil` didefinisikan sebagai `NULL` untuk menandai node kosong. Di bagian bawah terdapat deklarasi fungsi untuk membuat node (`alokasi`), menyisipkan dan mencari data (`insertNode`, `findNode`), menampilkan tree dengan tiga cara penelusuran, serta menghitung jumlah node, total nilai, dan kedalaman. Dengan memisahkan deklarasi ke header, kode program menjadi lebih terstruktur dan mudah dipakai ulang.

### 2. bstree.cpp

```cpp
#include <iostream>
#include "bstree.h"

using namespace std;

address alokasi(infotype x) {
    address p = new Node;
    p->info = x;
    p->left = Nil;
    p->right = Nil;
    return p;
}

void insertNode(address &root, infotype x) {
    if (root == Nil) {
        root = alokasi(x);
    } else if (x < root->info) {
        insertNode(root->left, x);
    } else if (x > root->info) {
        insertNode(root->right, x);
    }
}

address findNode(infotype x, address root) {
    if (root == Nil) {
        return Nil;
    } else if (x == root->info) {
        return root;
    } else if (x < root->info) {
        return findNode(x, root->left);
    } else {
        return findNode(x, root->right);
    }
}

void printInorder(address root) {
    if (root != Nil) {
        printInorder(root->left);
        cout << root->info << " - ";
        printInorder(root->right);
    }
}

void printPreorder(address root) {
    if (root != Nil) {
        cout << root->info << " - ";
        printPreorder(root->left);
        printPreorder(root->right);
    }
}

void printPostorder(address root) {
    if (root != Nil) {
        printPostorder(root->left);
        printPostorder(root->right);
        cout << root->info << " - ";
    }
}

int hitungJumlahNode(address root) {
    if (root == Nil) {
        return 0;
    }
    return 1 + hitungJumlahNode(root->left) + hitungJumlahNode(root->right);
}

int hitungTotalInfo(address root, int start) {
    if (root == Nil) {
        return start;
    }
    start += root->info;
    start = hitungTotalInfo(root->left, start);
    start = hitungTotalInfo(root->right, start);
    return start;
}

int hitungKedalaman(address root, int start) {
    if (root == Nil) {
        return start;
    }
    int kiri = hitungKedalaman(root->left, start + 1);
    int kanan = hitungKedalaman(root->right, start + 1);
    return (kiri > kanan) ? kiri : kanan;
}
```
File `bstree.cpp` berisi isi (implementasi) dari semua fungsi yang dideklarasikan di header. Fungsi `alokasi` membuat node baru dengan `new` dan mengosongkan kedua anaknya. Fungsi `insertNode` membandingkan nilai baru dengan nilai node saat ini: jika lebih kecil, penyisipan dilanjutkan ke kiri, dan jika lebih besar ke kanan, sampai ditemukan posisi kosong. Fungsi `findNode` bekerja dengan pola yang sama dan mengembalikan alamat node yang dicari, atau `Nil` jika tidak ada. Ketiga fungsi cetak hanya berbeda pada urutan: inorder (kiri, akar, kanan), preorder (akar, kiri, kanan), dan postorder (kiri, kanan, akar). Pada `hitungJumlahNode`, setiap node dihitung satu lalu ditambah jumlah node di subtree kiri dan kanan. `hitungTotalInfo` menjumlahkan nilai seluruh node dengan membawa hasil sementara di parameter `start`. `hitungKedalaman` menambah hitungan satu tingkat setiap turun ke anak, lalu mengambil nilai yang paling besar antara sisi kiri dan kanan.

### 3. main.cpp

```cpp
#include <iostream>
#include "bstree.h"

using namespace std;

int main() {
    address root = Nil;

    insertNode(root, 6);
    insertNode(root, 4);
    insertNode(root, 7);
    insertNode(root, 2);
    insertNode(root, 5);
    insertNode(root, 1);
    insertNode(root, 3);

    cout << "=== PROGRAM BINARY SEARCH TREE ===" << endl;

    cout << "\nInorder   : ";
    printInorder(root);

    cout << "\nPreorder  : ";
    printPreorder(root);

    cout << "\nPostorder : ";
    printPostorder(root);

    cout << "\n\nJumlah Node : " << hitungJumlahNode(root);
    cout << "\nTotal Nilai : " << hitungTotalInfo(root, 0);
    cout << "\nKedalaman   : " << hitungKedalaman(root, 0);

    cout << endl;
    return 0;
}
```
### Output Unguided 1 :

##### Output 1
![Screenshot Output Unguided 1](https://github.com/ahmassaid/laprak_strukturdata/blob/main/MODUL8/UNGUIDED3/output_unguided3.png)

File `main.cpp` adalah program utama yang memakai fungsi-fungsi di atas. Variabel `root` dibuat dengan nilai awal `Nil`, lalu tujuh data (6, 4, 7, 2, 5, 1, 3) disisipkan berurutan sehingga membentuk tree dengan 6 sebagai akar. Program kemudian mencetak isi tree dalam tiga urutan. Hasil inorder selalu terurut naik (1 - 2 - 3 - 4 - 5 - 6 - 7), preorder menghasilkan 6 - 4 - 2 - 1 - 3 - 5 - 7, dan postorder menghasilkan 1 - 3 - 2 - 5 - 4 - 7 - 6. Setelah itu ditampilkan jumlah node sebanyak 7, total nilai 28, dan kedalaman tree 4 tingkat.

## Kesimpulan

Praktikum ini menunjukkan cara membangun Binary Search Tree dengan C++ yang dipecah menjadi tiga file: header untuk deklarasi, file implementasi untuk logika fungsi, dan file utama untuk pengujian. Penyisipan dan pencarian data mengikuti aturan BST, sedangkan inorder, preorder, dan postorder memberi tiga urutan berbeda untuk membaca isi tree yang sama. Fungsi penghitung jumlah node, total nilai, dan kedalaman memperlihatkan bahwa rekursi cocok dipakai untuk memproses struktur tree.

## Referensi

[1] Triase. (2020). Diktat Edisi Revisi : STRUKTUR DATA. Medan: Universitas Islam Negeri Sumatera Utara Medan.  
[2] Indahyati, Uce., Rahmawati Yunianita. (2020). "Buku Ajar Algoritma dan Pemrograman dalam Bahasa C++". Sidoarjo: Umsida Press. https://doi.org/10.21070/2020/978-623-6833-67-4
