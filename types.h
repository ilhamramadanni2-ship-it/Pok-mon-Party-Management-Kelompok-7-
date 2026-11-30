#ifndef TYPES_H
#define TYPES_H

#include <string>

using namespace std;

// Konstanta batas kapasitas sesuai mekanik Pokemon FireRed/LeafGreen
const int MAX_PARTY = 6;
const int MAX_MOVES = 4;

// Move (Jurus)
struct Move {
    int idMove;
    string namaMove;
    string tipeMove;
    int power;
    int pp;
};

// Node untuk List Jurus (Anak pada MLL - Singly Linked List)
struct NodeMove {
    Move info;
    NodeMove* next;
};

// Pokemon
struct Pokemon {
    int idPokemon;
    string namaPokemon;
    string tipe;
    int level;
    int hp;
    int maxHP;
    string sprite; // Kunci visual karakter Pokemon di GUI
};

// Node untuk Party (Induk pada DLL & MLL, juga dipakai di PC Box SLL)
struct NodePokemon {
    Pokemon info;
    NodeMove* headMove; // Pointer ke head list jurus (anak)
    int jmlMove;        // Jumlah jurus saat ini (maksimal 4)
    NodePokemon* next;
    NodePokemon* prev;
};

// Party (Doubly Linked List)
struct Party {
    NodePokemon* head;
    NodePokemon* tail;
    int jumlah; // Maksimal 6
};

// PC Box (Singly Linked List)
struct PCBox {
    NodePokemon* head;
};

// Helper utilitas string case-insensitive (tanpa library tambahan)
inline string toLowerStr(const string& s) {
    string hasil = s;
    for (size_t i = 0; i < hasil.length(); i++) {
        if (hasil[i] >= 'A' && hasil[i] <= 'Z') {
            hasil[i] = static_cast<char>(hasil[i] - 'A' + 'a');
        }
    }
    return hasil;
}

#endif // TYPES_H
