#include <iostream>
#include <string>
using namespace std;

const int SIZE = 10;

struct Node {
    int kodeProduk;   
    int stok;         
    Node* next;
};

void initTable(Node* table[]) {
    for (int i = 0; i < SIZE; i++)
        table[i] = nullptr;
}

int hashFunction(int key) {
    return (key % SIZE + SIZE) % SIZE;
}

void tambahProduk(Node* table[], int kode, int stok) {
    int index = hashFunction(kode);
    Node* cur = table[index];

    while (cur != nullptr) {
        if (cur->kodeProduk == kode) {
            cur->stok = stok;
            cout << "Produk " << kode << " diperbarui, stok = " << stok << endl;
            return;
        }
        cur = cur->next;
    }

    Node* baru = new Node{kode, stok, table[index]};
    table[index] = baru;
    cout << "Produk " << kode << " ditambahkan, stok = " << stok << endl;
}

Node* cariProduk(Node* table[], int kode) {
    int index = hashFunction(kode);
    Node* cur = table[index];
    while (cur != nullptr) {
        if (cur->kodeProduk == kode)
            return cur;
        cur = cur->next;
    }
    return nullptr;
}

void hapusProduk(Node* table[], int kode) {
    int index = hashFunction(kode);
    Node* cur = table[index];
    Node* prev = nullptr;

    while (cur != nullptr) {
        if (cur->kodeProduk == kode) {
            if (prev == nullptr)
                table[index] = cur->next;
            else
                prev->next = cur->next;
            delete cur;
            cout << "Produk " << kode << " dihapus.\n";
            return;
        }
        prev = cur;
        cur = cur->next;
    }

    cout << "Produk " << kode << " tidak ditemukan.\n";
}

void tampilkan(Node* table[]) {
    cout << "\n=== Daftar Inventaris Produk ===\n";
    for (int i = 0; i < SIZE; i++) {
        cout << "[" << i << "] ";
        Node* cur = table[i];
        while (cur != nullptr) {
            cout << "(" << cur->kodeProduk << ", " << cur->stok << ") -> ";
            cur = cur->next;
        }
        cout << "NULL\n";
    }
    cout << "===============================\n";
}

int main() {
    Node* table[SIZE];
    initTable(table);

    tambahProduk(table, 101, 50);
    tambahProduk(table, 112, 30);
    tambahProduk(table, 121, 20);
    tambahProduk(table, 102, 15);

    tampilkan(table);

    cout << "\nCari produk 112:\n";
    Node* hasil = cariProduk(table, 112);
    if (hasil != nullptr)
        cout << "Ditemukan, stok = " << hasil->stok << endl;
    else
        cout << "Produk tidak ditemukan.\n";

    cout << "\nHapus produk 112:\n";
    hapusProduk(table, 112);

    tampilkan(table);

    return 0;
}

