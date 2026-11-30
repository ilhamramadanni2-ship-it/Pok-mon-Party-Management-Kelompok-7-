#include "sll.h"
#include "mll.h"
#include <iostream>
#include <iomanip>

// Inisialisasi PC Box kosong
void initPCBox(PCBox& box) {
    box.head = NULL;
}

// Menyimpan node Pokemon ke akhir PC Box (Singly Linked List)
void insertLastPCBox(PCBox& box, NodePokemon* node) {
    if (node == NULL) return;
    node->next = NULL;
    node->prev = NULL;

    if (box.head == NULL) {
        box.head = node;
    } else {
        NodePokemon* curr = box.head;
        while (curr->next != NULL) {
            curr = curr->next;
        }
        curr->next = node;
    }
}

// Menghitung jumlah Pokemon yang tersimpan di PC Box
int countPCBox(const PCBox& box) {
    int count = 0;
    NodePokemon* curr = box.head;
    while (curr != NULL) {
        count++;
        curr = curr->next;
    }
    return count;
}

// Mengeluarkan node Pokemon dari PC Box berdasarkan posisi urut (1..N)
NodePokemon* detachFromPCBox(PCBox& box, int index) {
    if (box.head == NULL || index < 1) return NULL;

    NodePokemon* curr = box.head;
    NodePokemon* prev = NULL;
    int pos = 1;

    while (curr != NULL && pos < index) {
        prev = curr;
        curr = curr->next;
        pos++;
    }

    if (curr == NULL) return NULL;

    if (prev == NULL) {
        box.head = curr->next;
    } else {
        prev->next = curr->next;
    }
    curr->next = NULL;
    curr->prev = NULL;
    return curr;
}

// Membersihkan seluruh memori PC Box
void cleanupPCBox(PCBox& box) {
    NodePokemon* curr = box.head;
    while (curr != NULL) {
        NodePokemon* temp = curr;
        curr = curr->next;
        dealokasiPokemon(temp);
    }
    box.head = NULL;
}

// Menampilkan seluruh isi PC Box
void printPCBox(const PCBox& box) {
    cout << "\n=== ISI PC BOX (BILL'S PC) ===\n";
    if (box.head == NULL) {
        cout << "PC Box saat ini kosong.\n";
        return;
    }
    cout << left
         << setw(6) << "No"
         << setw(6) << "ID"
         << setw(16) << "Nama"
         << setw(14) << "Tipe"
         << setw(8) << "Lv"
         << setw(12) << "HP"
         << setw(8) << "Moves" << "\n";
    cout << string(70, '-') << "\n";

    NodePokemon* curr = box.head;
    int no = 1;
    while (curr != NULL) {
        string hpStr = to_string(curr->info.hp) + "/" + to_string(curr->info.maxHP);
        cout << left
             << setw(6) << no
             << setw(6) << curr->info.idPokemon
             << setw(16) << curr->info.namaPokemon
             << setw(14) << curr->info.tipe
             << setw(8) << curr->info.level
             << setw(12) << hpStr
             << setw(8) << (to_string(curr->jmlMove) + "/4") << "\n";
        curr = curr->next;
        no++;
    }
}
