#include "mll.h"
#include <iostream>
#include <iomanip>

// Membuat node Move baru (elemen anak MLL)
NodeMove* createNodeMove(const Move& m) {
    NodeMove* newNode = new NodeMove;
    newNode->info = m;
    newNode->next = NULL;
    return newNode;
}

// Membuat node Pokemon baru dengan list move anak kosong
NodePokemon* createNodePokemon(const Pokemon& p) {
    NodePokemon* newNode = new NodePokemon;
    newNode->info = p;
    newNode->headMove = NULL;
    newNode->jmlMove = 0;
    newNode->next = NULL;
    newNode->prev = NULL;
    return newNode;
}

// Menghapus seluruh list jurus milik satu Pokemon (dealokasi SLL anak)
void clearMoves(NodePokemon* pokemon) {
    if (pokemon == NULL) return;
    NodeMove* curr = pokemon->headMove;
    while (curr != NULL) {
        NodeMove* temp = curr;
        curr = curr->next;
        delete temp;
    }
    pokemon->headMove = NULL;
    pokemon->jmlMove = 0;
}

// Menghapus satu node Pokemon beserta seluruh jurusnya dari memori
void dealokasiPokemon(NodePokemon* node) {
    if (node == NULL) return;
    clearMoves(node);
    delete node;
}

// Menambahkan jurus baru ke Singly Linked List milik Pokemon (maksimal 4 jurus)
bool insertMove(NodePokemon* pokemon, const Move& newMove) {
    if (pokemon == NULL) return false;
    if (pokemon->jmlMove >= MAX_MOVES) {
        return false;
    }

    // Cek duplikasi idMove atau namaMove pada Pokemon yang sama
    NodeMove* cek = pokemon->headMove;
    while (cek != NULL) {
        if (cek->info.idMove == newMove.idMove ||
            toLowerStr(cek->info.namaMove) == toLowerStr(newMove.namaMove)) {
            return false;
        }
        cek = cek->next;
    }

    NodeMove* nodeBaru = createNodeMove(newMove);
    if (pokemon->headMove == NULL) {
        pokemon->headMove = nodeBaru;
    } else {
        NodeMove* curr = pokemon->headMove;
        while (curr->next != NULL) {
            curr = curr->next;
        }
        curr->next = nodeBaru;
    }
    pokemon->jmlMove++;
    return true;
}

// Menghapus jurus dari Pokemon berdasarkan ID Move
bool deleteMove(NodePokemon* pokemon, int idMove) {
    if (pokemon == NULL || pokemon->headMove == NULL) {
        return false;
    }

    NodeMove* curr = pokemon->headMove;
    NodeMove* prev = NULL;

    while (curr != NULL && curr->info.idMove != idMove) {
        prev = curr;
        curr = curr->next;
    }

    if (curr == NULL) {
        return false;
    }

    if (prev == NULL) {
        pokemon->headMove = curr->next;
    } else {
        prev->next = curr->next;
    }
    delete curr;
    pokemon->jmlMove--;
    return true;
}

// Menampilkan daftar jurus (traversal SLL anak)
void printMoves(const NodePokemon* pokemon) {
    if (pokemon == NULL) return;
    if (pokemon->headMove == NULL) {
        cout << "     (Belum memiliki move)\n";
        return;
    }

    cout << "     Moves (" << pokemon->jmlMove << "/" << MAX_MOVES << "):\n";
    cout << "     " << left
         << setw(6) << "ID"
         << setw(18) << "Nama Move"
         << setw(12) << "Tipe"
         << setw(8) << "Power"
         << setw(6) << "PP" << "\n";
    cout << "     " << string(50, '-') << "\n";

    NodeMove* curr = pokemon->headMove;
    while (curr != NULL) {
        cout << "     " << left
             << setw(6) << curr->info.idMove
             << setw(18) << curr->info.namaMove
             << setw(12) << curr->info.tipeMove
             << setw(8) << curr->info.power
             << setw(6) << curr->info.pp << "\n";
        curr = curr->next;
    }
}
