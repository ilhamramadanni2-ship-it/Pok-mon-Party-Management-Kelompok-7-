/**
 * ============================================================================
 *  POKEMON PARTY MANAGEMENT SYSTEM (Console Version)
 *  Menggunakan modul struktur data manual terpisah:
 *  - dll.h / dll.cpp : Doubly Linked List (Party Pokemon, maks 6)
 *  - mll.h / mll.cpp : Multi Linked List (Relasi Pokemon -> Moves, maks 4)
 *  - sll.h / sll.cpp : Singly Linked List (PC Box)
 * ============================================================================
 */

#include <iostream>
#include <string>
#include <iomanip>

#include "types.h"
#include "dll.h"
#include "mll.h"
#include "sll.h"

using namespace std;

// ============================================================================
// HELPER INPUT & TAMPILAN
// ============================================================================

void clearInputBuffer() {
    cin.clear();
    cin.ignore(10000, '\n');
}

int inputInt(const string& prompt, int minVal, int maxVal) {
    int nilai;
    while (true) {
        cout << prompt;
        if (cin >> nilai) {
            clearInputBuffer();
            if (nilai >= minVal && nilai <= maxVal) {
                return nilai;
            }
            cout << "[!] Input harus berada di antara " << minVal
                 << " sampai " << maxVal << ".\n";
        } else {
            if (cin.eof()) {
                return minVal;
            }
            cout << "[!] Input tidak valid! Harap masukkan angka.\n";
            clearInputBuffer();
        }
    }
}

string inputNonEmptyString(const string& prompt) {
    string teks;
    while (true) {
        cout << prompt;
        if (!getline(cin, teks)) {
            return "";
        }
        size_t start = 0;
        while (start < teks.length() && (teks[start] == ' ' || teks[start] == '\t')) {
            start++;
        }
        size_t end = teks.length();
        while (end > start && (teks[end - 1] == ' ' || teks[end - 1] == '\t' || teks[end - 1] == '\r')) {
            end--;
        }
        teks = teks.substr(start, end - start);
        if (!teks.empty()) {
            return teks;
        }
        cout << "[!] Input tidak boleh kosong.\n";
    }
}

bool isPokemonIdExists(const Party& party, const PCBox& box, int id) {
    NodePokemon* curr = party.head;
    while (curr != NULL) {
        if (curr->info.idPokemon == id) return true;
        curr = curr->next;
    }
    curr = box.head;
    while (curr != NULL) {
            if (curr->info.idPokemon == id) return true;
        curr = curr->next;
    }
    return false;
}

void tampilkanDetailPokemon(const NodePokemon* node, int slot) {
    if (node == NULL) return;
    if (slot > 0) {
        cout << "[Slot " << slot << "] ";
    }
    cout << "#" << node->info.idPokemon << " " << node->info.namaPokemon
         << " | Tipe: " << node->info.tipe
         << " | Lv." << node->info.level
         << " | HP: " << node->info.hp << "/" << node->info.maxHP << "\n";
    printMoves(node);
}

void printPartySummary(const Party& party, bool showMoveCount) {
    NodePokemon* curr = party.head;
    int idx = 1;
    while (curr != NULL) {
        cout << "  Slot " << idx << ": #" << curr->info.idPokemon
             << " " << curr->info.namaPokemon << " (Lv." << curr->info.level << ")";
        if (showMoveCount) {
            cout << " [" << curr->jmlMove << "/" << MAX_MOVES << " moves]";
        }
        cout << "\n";
        curr = curr->next;
        idx++;
    }
}

void initDummyData(Party& party, PCBox& box) {
    NodePokemon* charmander = createNodePokemon({4, "Charmander", "Fire", 12, 35, 35, "fire-drake"});
    insertMove(charmander, {10, "Scratch", "Normal", 40, 35});
    insertMove(charmander, {52, "Ember", "Fire", 40, 25});
    insertMove(charmander, {232, "Metal Claw", "Steel", 50, 35});
    insertLast(party, charmander);

    NodePokemon* pidgey = createNodePokemon({16, "Pidgey", "Normal/Flying", 9, 28, 28, "sky-bird"});
    insertMove(pidgey, {33, "Tackle", "Normal", 35, 35});
    insertMove(pidgey, {16, "Gust", "Flying", 40, 35});
    insertMove(pidgey, {98, "Quick Attack", "Normal", 40, 30});
    insertLast(party, pidgey);

    NodePokemon* rattata = createNodePokemon({19, "Rattata", "Normal", 7, 22, 22, "swift-fox"});
    insertMove(rattata, {33, "Tackle", "Normal", 35, 35});
    insertMove(rattata, {39, "Tail Whip", "Normal", 0, 30});
    insertMove(rattata, {98, "Quick Attack", "Normal", 40, 30});
    insertLast(party, rattata);

    NodePokemon* pikachu = createNodePokemon({25, "Pikachu", "Electric", 10, 30, 30, "spark-lynx"});
    insertMove(pikachu, {84, "ThunderShock", "Electric", 40, 30});
    insertMove(pikachu, {98, "Quick Attack", "Normal", 40, 30});
    insertLastPCBox(box, pikachu);
}

// ============================================================================
// SUBPROGRAM UTAMA
// ============================================================================

void tambahPokemonKeParty(Party& party, PCBox& box) {
    cout << "\n--- TAMBAH POKEMON BARU ---\n";
    Pokemon p;
    while (true) {
        p.idPokemon = inputInt("Masukkan ID Pokedex/Pokemon (1-9999): ", 1, 9999);
        if (!isPokemonIdExists(party, box, p.idPokemon)) {
            break;
        }
        cout << "[!] ID Pokemon " << p.idPokemon << " sudah terdaftar di Party/PC Box. Gunakan ID lain.\n";
    }

    p.namaPokemon = inputNonEmptyString("Masukkan Nama Pokemon: ");
    p.tipe = inputNonEmptyString("Masukkan Tipe Pokemon (misal: Fire, Water, Electric): ");
    p.level = inputInt("Masukkan Level (1-100): ", 1, 100);
    p.maxHP = inputInt("Masukkan Max HP (1-999): ", 1, 999);
    p.hp = inputInt("Masukkan HP Saat Ini (0-" + to_string(p.maxHP) + "): ", 0, p.maxHP);
    p.sprite = "";

    NodePokemon* newNode = createNodePokemon(p);

    int jmlAwal = inputInt("Berapa move awal yang ingin ditambahkan? (0-4): ", 0, MAX_MOVES);
    for (int i = 1; i <= jmlAwal; i++) {
        cout << "  -> Input Move ke-" << i << ":\n";
        Move m;
        m.idMove = inputInt("     ID Move (1-9999): ", 1, 9999);
        m.namaMove = inputNonEmptyString("     Nama Move: ");
        m.tipeMove = inputNonEmptyString("     Tipe Move: ");
        m.power = inputInt("     Power (0-300): ", 0, 300);
        m.pp = inputInt("     PP (1-40): ", 1, 40);

        if (!insertMove(newNode, m)) {
            cout << "     [!] Gagal menambahkan move (ID/Nama duplikat). Ulangi move ke-" << i << ".\n";
            i--;
        }
    }

    if (party.jumlah >= MAX_PARTY) {
        cout << "\n[!] Party penuh (6/6 Pokemon)!\n";
        int kirim = inputInt("Kirim " + p.namaPokemon + " ke PC Box? (1 = Ya, 0 = Batal): ", 0, 1);
        if (kirim == 1) {
            insertLastPCBox(box, newNode);
            cout << "[OK] " << p.namaPokemon << " berhasil dikirim ke PC Box!\n";
        } else {
            dealokasiPokemon(newNode);
            cout << "[Info] Penambahan Pokemon dibatalkan.\n";
        }
        return;
    }

    int pos = 2;
    if (party.jumlah > 0) {
        pos = inputInt("Tambahkan di posisi mana? (1 = Slot Pertama, 2 = Slot Terakhir): ", 1, 2);
    }

    if (pos == 1) {
        insertFirst(party, newNode);
        cout << "[OK] " << p.namaPokemon << " berhasil ditambahkan ke slot 1!\n";
    } else {
        insertLast(party, newNode);
        cout << "[OK] " << p.namaPokemon << " berhasil ditambahkan ke slot " << party.jumlah << "!\n";
    }
}

void tampilkanParty(const Party& party) {
    cout << "\n=== PARTY POKEMON SAAT INI (" << party.jumlah << "/" << MAX_PARTY << ") ===\n";
    if (party.head == NULL) {
        cout << "Party kosong! Tambahkan Pokemon atau ambil dari PC Box.\n";
        return;
    }

    NodePokemon* curr = party.head;
    int slot = 1;
    while (curr != NULL) {
        cout << string(60, '=') << "\n";
        tampilkanDetailPokemon(curr, slot);
        curr = curr->next;
        slot++;
    }
    cout << string(60, '=') << "\n";
}

void cariPokemon(const Party& party) {
    cout << "\n--- CARI POKEMON DI PARTY ---\n";
    if (party.head == NULL) {
        cout << "[!] Party masih kosong.\n";
        return;
    }

    int metode = inputInt("Cari berdasarkan: (1 = ID Pokemon, 2 = Nama Pokemon): ", 1, 2);
    bool ketemu = false;

    if (metode == 1) {
        int targetId = inputInt("Masukkan ID Pokemon yang dicari: ", 1, 9999);
        NodePokemon* curr = party.head;
        int slot = 1;
        while (curr != NULL) {
            if (curr->info.idPokemon == targetId) {
                cout << "\n[Ditemukan]\n";
                tampilkanDetailPokemon(curr, slot);
                ketemu = true;
                break;
            }
            curr = curr->next;
            slot++;
        }
    } else {
        string targetNama = toLowerStr(inputNonEmptyString("Masukkan Nama Pokemon (atau sebagian nama): "));
        NodePokemon* curr = party.head;
        int slot = 1;
        while (curr != NULL) {
            if (toLowerStr(curr->info.namaPokemon).find(targetNama) != string::npos) {
                if (!ketemu) cout << "\n[Hasil Pencarian]\n";
                tampilkanDetailPokemon(curr, slot);
                cout << "\n";
                ketemu = true;
            }
            curr = curr->next;
            slot++;
        }
    }

    if (!ketemu) {
        cout << "[!] Pokemon tidak ditemukan di dalam Party.\n";
    }
}

void tukarPosisiPokemon(Party& party) {
    cout << "\n--- TUKAR POSISI POKEMON ---\n";
    if (party.jumlah < 2) {
        cout << "[!] Minimal dibutuhkan 2 Pokemon di Party untuk menukar posisi.\n";
        return;
    }

    printPartySummary(party, false);

    int slot1 = inputInt("Pilih slot pertama (1-" + to_string(party.jumlah) + "): ", 1, party.jumlah);
    int slot2 = inputInt("Pilih slot kedua (1-" + to_string(party.jumlah) + "): ", 1, party.jumlah);

    if (slot1 == slot2) {
        cout << "[Info] Slot yang dipilih sama, tidak ada pertukaran dilakukan.\n";
        return;
    }

    NodePokemon* nodeA = getNodeBySlot(party, slot1);
    NodePokemon* nodeB = getNodeBySlot(party, slot2);
    string namaA = nodeA->info.namaPokemon;
    string namaB = nodeB->info.namaPokemon;

    if (swapNodes(party, nodeA, nodeB)) {
        cout << "[OK] Posisi " << namaA << " (Slot " << slot1 << ") dan "
             << namaB << " (Slot " << slot2 << ") berhasil ditukar!\n";
    } else {
        cout << "[!] Gagal menukar posisi Pokemon.\n";
    }
}

void hapusPokemonDariParty(Party& party) {
    cout << "\n--- HAPUS POKEMON DARI PARTY ---\n";
    if (party.head == NULL) {
        cout << "[!] Party kosong, tidak ada Pokemon yang dapat dihapus.\n";
        return;
    }

    int metode = inputInt("Hapus berdasarkan: (1 = ID Pokemon, 2 = Nama Pokemon): ", 1, 2);
    NodePokemon* target = NULL;

    if (metode == 1) {
        int idCari = inputInt("Masukkan ID Pokemon yang akan dihapus: ", 1, 9999);
        NodePokemon* curr = party.head;
        while (curr != NULL) {
            if (curr->info.idPokemon == idCari) {
                target = curr;
                break;
            }
            curr = curr->next;
        }
    } else {
        string namaCari = toLowerStr(inputNonEmptyString("Masukkan Nama persis Pokemon yang akan dihapus: "));
        NodePokemon* curr = party.head;
        while (curr != NULL) {
            if (toLowerStr(curr->info.namaPokemon) == namaCari) {
                target = curr;
                break;
            }
            curr = curr->next;
        }
    }

    if (target == NULL) {
        cout << "[!] Pokemon tidak ditemukan di Party.\n";
        return;
    }

    string namaHapus = target->info.namaPokemon;
    NodePokemon* removed = NULL;

    if (detachFromParty(party, target, removed) && removed != NULL) {
        dealokasiPokemon(removed);
        cout << "[OK] " << namaHapus << " berhasil dihapus (release) dari Party!\n";
    } else {
        cout << "[!] Gagal menghapus Pokemon.\n";
    }
}

void kelolaMoves(Party& party) {
    cout << "\n--- KELOLA MOVES POKEMON ---\n";
    if (party.head == NULL) {
        cout << "[!] Party masih kosong.\n";
        return;
    }

    printPartySummary(party, true);

    int slot = inputInt("Pilih slot Pokemon (1-" + to_string(party.jumlah) + "): ", 1, party.jumlah);
    NodePokemon* target = getNodeBySlot(party, slot);

    while (true) {
        cout << "\n--- Moves milik " << target->info.namaPokemon << " ---\n";
        printMoves(target);
        cout << "\nOpsi Kelola Move:\n";
        cout << "1. Tambah Move Baru\n";
        cout << "2. Hapus Move (berdasarkan ID Move)\n";
        cout << "0. Kembali ke Menu Utama\n";
        int aksi = inputInt("Pilihan: ", 0, 2);

        if (cin.eof() || aksi == 0) {
            break;
        } else if (aksi == 1) {
            if (target->jmlMove >= MAX_MOVES) {
                cout << "[!] " << target->info.namaPokemon << " sudah memiliki maksimal "
                     << MAX_MOVES << " moves! Hapus salah satu move terlebih dahulu.\n";
                continue;
            }
            Move m;
            m.idMove = inputInt("ID Move (1-9999): ", 1, 9999);
            m.namaMove = inputNonEmptyString("Nama Move: ");
            m.tipeMove = inputNonEmptyString("Tipe Move: ");
            m.power = inputInt("Power (0-300): ", 0, 300);
            m.pp = inputInt("PP (1-40): ", 1, 40);

            if (insertMove(target, m)) {
                cout << "[OK] Move " << m.namaMove << " berhasil dipelajari oleh "
                     << target->info.namaPokemon << "!\n";
            } else {
                cout << "[!] Gagal menambahkan move (ID atau Nama Move sudah ada).\n";
            }
        } else if (aksi == 2) {
            if (target->jmlMove == 0) {
                cout << "[!] Pokemon ini belum memiliki move untuk dihapus.\n";
                continue;
            }
            int idHapus = inputInt("Masukkan ID Move yang akan dihapus: ", 1, 9999);
            if (deleteMove(target, idHapus)) {
                cout << "[OK] Move dengan ID " << idHapus << " berhasil dilupakan.\n";
            } else {
                cout << "[!] Move dengan ID " << idHapus << " tidak ditemukan.\n";
            }
        }
    }
}

void urutkanPartyBerdasarkanLevel(Party& party) {
    cout << "\n--- URUTKAN PARTY BERDASARKAN LEVEL ---\n";
    if (party.jumlah < 2) {
        cout << "[Info] Party memiliki kurang dari 2 Pokemon, tidak perlu diurutkan.\n";
        return;
    }

    int arah = inputInt("Urutan: (1 = Tertinggi ke Terendah / Desc, 2 = Terendah ke Tertinggi / Asc): ", 1, 2);
    bool descending = (arah == 1);

    bool swapped;
    do {
        swapped = false;
        NodePokemon* curr = party.head;
        while (curr != NULL && curr->next != NULL) {
            NodePokemon* nextNode = curr->next;
            bool perluTukar = descending
                ? (curr->info.level < nextNode->info.level)
                : (curr->info.level > nextNode->info.level);

            if (perluTukar) {
                swapNodes(party, curr, nextNode);
                swapped = true;
            } else {
                curr = curr->next;
            }
        }
    } while (swapped);

    cout << "[OK] Party berhasil diurutkan berdasarkan level ("
         << (descending ? "Tertinggi -> Terendah" : "Terendah -> Tertinggi") << ")!\n";
}

void kelolaPCBox(Party& party, PCBox& box) {
    while (true) {
        cout << "\n=== BILL'S PC BOX MENU ===\n";
        cout << "1. Lihat Isi PC Box\n";
        cout << "2. Ambil Pokemon dari PC Box ke Party (Withdraw)\n";
        cout << "3. Kirim Pokemon dari Party ke PC Box (Deposit)\n";
        cout << "0. Kembali ke Menu Utama\n";
        int pilih = inputInt("Pilihan: ", 0, 3);

        if (cin.eof() || pilih == 0) {
            break;
        } else if (pilih == 1) {
            printPCBox(box);
        } else if (pilih == 2) {
            int totalBox = countPCBox(box);
            if (totalBox == 0) {
                cout << "[!] PC Box kosong.\n";
                continue;
            }
            if (party.jumlah >= MAX_PARTY) {
                cout << "[!] Party sudah penuh (6/6)! Kirim atau hapus Pokemon dari Party dulu.\n";
                continue;
            }
            printPCBox(box);
            int no = inputInt("Pilih nomor urut Pokemon di PC Box (1-" + to_string(totalBox) + "): ", 1, totalBox);
            NodePokemon* diambil = detachFromPCBox(box, no);
            if (diambil != NULL) {
                insertLast(party, diambil);
                cout << "[OK] " << diambil->info.namaPokemon << " berhasil dipindahkan ke Party (Slot "
                     << party.jumlah << ")!\n";
            } else {
                cout << "[!] Gagal mengambil Pokemon dari PC Box.\n";
            }
        } else if (pilih == 3) {
            if (party.jumlah == 0) {
                cout << "[!] Party kosong, tidak ada Pokemon untuk dikirim ke PC Box.\n";
                continue;
            }
            cout << "\nDaftar Pokemon di Party:\n";
            printPartySummary(party, false);
            int slot = inputInt("Pilih slot Pokemon yang akan dikirim ke PC Box (1-" + to_string(party.jumlah) + "): ", 1, party.jumlah);
            NodePokemon* target = getNodeBySlot(party, slot);
            NodePokemon* detached = NULL;

            if (detachFromParty(party, target, detached) && detached != NULL) {
                insertLastPCBox(box, detached);
                cout << "[OK] " << detached->info.namaPokemon << " berhasil dikirim ke PC Box!\n";
            } else {
                cout << "[!] Gagal memindahkan Pokemon ke PC Box.\n";
            }
        }
    }
}

int main() {
    Party party;
    PCBox box;

    initParty(party);
    initPCBox(box);
    initDummyData(party, box);

    int pilihan = -1;
    while (pilihan != 0) {
        cout << "\n=== POKEMON PARTY MANAGEMENT ===\n";
        cout << "1. Tambah Pokemon ke Party\n";
        cout << "2. Lihat Party\n";
        cout << "3. Cari Pokemon\n";
        cout << "4. Tukar Posisi Pokemon\n";
        cout << "5. Hapus Pokemon dari Party\n";
        cout << "6. Kelola Moves\n";
        cout << "7. Urutkan Party berdasarkan Level\n";
        cout << "8. PC Box (Lihat, Ambil, Kirim)\n";
        cout << "0. Keluar\n";

        pilihan = inputInt("Pilihan: ", 0, 8);
        if (cin.eof()) break;

        switch (pilihan) {
            case 1: tambahPokemonKeParty(party, box); break;
            case 2: tampilkanParty(party); break;
            case 3: cariPokemon(party); break;
            case 4: tukarPosisiPokemon(party); break;
            case 5: hapusPokemonDariParty(party); break;
            case 6: kelolaMoves(party); break;
            case 7: urutkanPartyBerdasarkanLevel(party); break;
            case 8: kelolaPCBox(party, box); break;
            case 0: cout << "Terima kasih telah menggunakan Pokemon Party Management System!\n"; break;
        }
    }

    cleanupParty(party);
    cleanupPCBox(box);
    return 0;
}
