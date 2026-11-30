#include "dll.h"
#include "mll.h"

// Inisialisasi Doubly Linked List Party kosong
void initParty(Party& party) {
    party.head = NULL;
    party.tail = NULL;
    party.jumlah = 0;
}

// Menyisipkan node Pokemon di awal Party (slot 1)
bool insertFirst(Party& party, NodePokemon* newNode) {
    if (newNode == NULL || party.jumlah >= MAX_PARTY) {
        return false;
    }
    newNode->prev = NULL;
    newNode->next = NULL;

    if (party.head == NULL) {
        party.head = newNode;
        party.tail = newNode;
    } else {
        newNode->next = party.head;
        party.head->prev = newNode;
        party.head = newNode;
    }
    party.jumlah++;
    return true;
}

// Menyisipkan node Pokemon di akhir Party
bool insertLast(Party& party, NodePokemon* newNode) {
    if (newNode == NULL || party.jumlah >= MAX_PARTY) {
        return false;
    }
    newNode->prev = NULL;
    newNode->next = NULL;

    if (party.head == NULL) {
        party.head = newNode;
        party.tail = newNode;
    } else {
        party.tail->next = newNode;
        newNode->prev = party.tail;
        party.tail = newNode;
    }
    party.jumlah++;
    return true;
}

// Menghapus (melepas) node pertama dari Party dan mengembalikan pointernya via outNode
bool deleteFirst(Party& party, NodePokemon*& outNode) {
    if (party.head == NULL) {
        outNode = NULL;
        return false;
    }
    outNode = party.head;
    if (party.head == party.tail) {
        party.head = NULL;
        party.tail = NULL;
    } else {
        party.head = party.head->next;
        party.head->prev = NULL;
    }
    outNode->next = NULL;
    outNode->prev = NULL;
    party.jumlah--;
    return true;
}

// Menghapus (melepas) node terakhir dari Party dan mengembalikan pointernya via outNode
bool deleteLast(Party& party, NodePokemon*& outNode) {
    if (party.tail == NULL) {
        outNode = NULL;
        return false;
    }
    outNode = party.tail;
    if (party.head == party.tail) {
        party.head = NULL;
        party.tail = NULL;
    } else {
        party.tail = party.tail->prev;
        party.tail->next = NULL;
    }
    outNode->next = NULL;
    outNode->prev = NULL;
    party.jumlah--;
    return true;
}

// Menghapus (melepas) node setelah node `prec` pada DLL
bool deleteAfter(Party& party, NodePokemon* prec, NodePokemon*& outNode) {
    if (party.head == NULL || prec == NULL || prec->next == NULL) {
        outNode = NULL;
        return false;
    }
    outNode = prec->next;
    if (outNode == party.tail) {
        prec->next = NULL;
        party.tail = prec;
    } else {
        prec->next = outNode->next;
        outNode->next->prev = prec;
    }
    outNode->next = NULL;
    outNode->prev = NULL;
    party.jumlah--;
    return true;
}

/**
 * Menukar posisi dua node (nodeA dan nodeB) di dalam Doubly Linked List
 * secara langsung melalui manipulasi pointer, sehingga identitas node beserta
 * pointer list jurus (headMove) tetap utuh.
 */
bool swapNodes(Party& party, NodePokemon* nodeA, NodePokemon* nodeB) {
    if (nodeA == NULL || nodeB == NULL || nodeA == nodeB) {
        return false;
    }

    if (nodeB->next == nodeA) {
        NodePokemon* temp = nodeA;
        nodeA = nodeB;
        nodeB = temp;
    }

    NodePokemon* prevA = nodeA->prev;
    NodePokemon* nextA = nodeA->next;
    NodePokemon* prevB = nodeB->prev;
    NodePokemon* nextB = nodeB->next;

    if (nodeA->next == nodeB) {
        // Kasus 1: nodeA dan nodeB bersebelahan
        nodeB->prev = prevA;
        nodeB->next = nodeA;
        nodeA->prev = nodeB;
        nodeA->next = nextB;

        if (prevA != NULL) {
            prevA->next = nodeB;
        } else {
            party.head = nodeB;
        }

        if (nextB != NULL) {
            nextB->prev = nodeA;
        } else {
            party.tail = nodeA;
        }
    } else {
        // Kasus 2: nodeA dan nodeB tidak bersebelahan
        nodeA->prev = prevB;
        nodeA->next = nextB;
        nodeB->prev = prevA;
        nodeB->next = nextA;

        if (prevA != NULL) {
            prevA->next = nodeB;
        } else {
            party.head = nodeB;
        }
        if (nextA != NULL) {
            nextA->prev = nodeB;
        } else {
            party.tail = nodeB;
        }

        if (prevB != NULL) {
            prevB->next = nodeA;
        } else {
            party.head = nodeA;
        }
        if (nextB != NULL) {
            nextB->prev = nodeA;
        } else {
            party.tail = nodeA;
        }
    }
    return true;
}

// Mengambil node Pokemon berdasarkan nomor slot (1..jumlah)
NodePokemon* getNodeBySlot(const Party& party, int slot) {
    if (slot < 1 || slot > party.jumlah) {
        return NULL;
    }
    NodePokemon* curr = party.head;
    int idx = 1;
    while (curr != NULL && idx < slot) {
        curr = curr->next;
        idx++;
    }
    return curr;
}

// Helper untuk melepas node target dari Party menggunakan primitif DLL yang sesuai
bool detachFromParty(Party& party, NodePokemon* target, NodePokemon*& outNode) {
    if (target == NULL || party.head == NULL) {
        outNode = NULL;
        return false;
    }
    if (target == party.head) {
        return deleteFirst(party, outNode);
    }
    if (target == party.tail) {
        return deleteLast(party, outNode);
    }
    return deleteAfter(party, target->prev, outNode);
}

// Membersihkan seluruh memori Party
void cleanupParty(Party& party) {
    NodePokemon* curr = party.head;
    while (curr != NULL) {
        NodePokemon* temp = curr;
        curr = curr->next;
        dealokasiPokemon(temp);
    }
    party.head = NULL;
    party.tail = NULL;
    party.jumlah = 0;
}
