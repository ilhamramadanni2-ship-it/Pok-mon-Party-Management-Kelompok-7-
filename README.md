<div align="center">

# POKEMON PARTY MANAGEMENT

*Aplikasi manajemen Party, Moves, dan PC Box bergaya Lobby Arena & RPG klasik yang terinspirasi mekanik Pokemon FireRed / LeafGreen.*  
*Dibangun manual menggunakan C++ (tanpa container STL) dan antarmuka GUI Web/Win32 untuk Tugas Besar Struktur Data.*

[Cara Menjalankan](#-cara-menjalankan) • [Fitur](#fitur-utama) • [Pratinjau](#-pratinjau) • [Struktur Data](#-struktur-data) • [Arsitektur](#️-arsitektur) • [Anggota Tim](#-anggota-tim)

![C++](https://img.shields.io/badge/C%2B%2B-11%2B-00599C?style=flat-square&logo=cplusplus)
![GUI](https://img.shields.io/badge/GUI-Win32%20%2B%20HTML5-0ea5e9?style=flat-square)
![Platform](https://img.shields.io/badge/Platform-Windows-0078D6?style=flat-square)
![Status](https://img.shields.io/badge/Status-Playable%20Demo-f59e0b?style=flat-square)
![Bahasa](https://img.shields.io/badge/Bahasa-Indonesia-7c3aed?style=flat-square)
![Tugas Besar](https://img.shields.io/badge/Tugas%20Besar-Struktur%20Data-64748b?style=flat-square)

<br>

<img src="gui/assets/lobby_bg.jpg" alt="Lobby Arena Preview" width="760">

<br><br>

🎮 **Loading Screen & Tombol `START`** *(taman cerah dengan progress bar sebelum masuk lobi utama)*  
⚡ **Party Management (Maks 6 Slot)** *(tambah di awal/akhir, tukar posisi, urutkan level, cari ID/nama, release)*  
🔥 **Manajemen Moves (Maks 4 Jurus)** *(pelajari & hapus jurus yang terikat langsung pada tiap Pokemon)*  
📦 **Bill's PC Box Storage** *(transfer dua arah Withdraw & Deposit saat Party penuh atau longgar)*  
🧱 **Semua struktur data dibuat manual** *(tanpa container STL `std::vector`, `std::list`, `std::map`, `std::queue`, atau `std::stack`)*

</div>

<details>
<summary>Daftar Isi</summary>

- [Deskripsi](#-deskripsi)
- [Cara Menjalankan](#-cara-menjalankan)
- [Pratinjau](#-pratinjau)
- [Kontrol & Menu](#-kontrol--menu)
- [Struktur Data](#-struktur-data)
- [Arsitektur](#️-arsitektur)
- [Struktur Folder](#-struktur-folder)
- [Command Line](#-command-line)
- [Anggota Tim](#-anggota-tim)
- [Kredit & Lisensi](#-kredit--lisensi)

</details>

---

## 📖 Deskripsi

**Pokemon Party Management** adalah aplikasi manajemen tim Pokemon berbasis **C++** yang mereplikasi mekanik pengelolaan *Party*, daftar *Moves* (jurus), serta penyimpanan *PC Box* ala **Pokemon FireRed / LeafGreen**, dilengkapi dua mode penggunaan: **GUI Lobby Modern** (`pokemon_gui.exe`) dan **Console CLI** (`pokemon.exe`).

Pada versi GUI, aplikasi dibuka dengan **Loading Screen** bertema taman cerah hingga tombol **`★ START ★`** muncul. Setelah masuk ke **Lobby Arena**, hanya tombol ikon **Pokemon Management** (ikon Pokeball di sisi kanan) serta tombol kontrol musik (**BGM**) yang aktif dan dapat diklik untuk membuka panel manajemen tim; elemen HUD lobi lainnya (profil, daftar teman, koin/gem, ikon menu kanan atas, *Lobby Search*, dan *Unite Battle*) bersifat visual saja.

Aplikasi ini dibuat untuk **Tugas Besar mata kuliah Struktur Data**. Seluruh struktur data inti diimplementasikan secara manual menggunakan `struct` dan `pointer` dalam file terpisah (`dll`, `mll`, `sll`), sedangkan aset visual karakter dan musik latar dibuat secara original/prosedural agar bebas hak cipta.

---

## 🚀 Cara Menjalankan

### Cara paling mudah: jalankan file `.exe` yang sudah tersedia
1. Buka folder `TUBES STRUKDAT`.
2. Untuk mode **GUI Lobby**, klik dua kali `pokemon_gui.exe` (biarkan jendela terminal kecilnya tetap terbuka selama GUI digunakan; jendela aplikasi akan terbuka otomatis).
3. Untuk mode **Console**, klik dua kali `pokemon.exe` atau jalankan lewat terminal.

> [!NOTE]
> Jika muncul peringatan **Windows SmartScreen**, klik **More info** lalu **Run anyway**. Peringatan ini muncul karena file `.exe` hasil kompilasi lokal belum ditandatangani secara digital, bukan karena adanya virus.

### Kompilasi ulang dari source code (Windows MinGW / MSYS2)
```powershell
# Kompilasi versi GUI Lobby (static agar bebas error DLL)
g++ -static -Wall -Wextra -pedantic gui_server.cpp dll.cpp mll.cpp sll.cpp -lws2_32 -lshell32 -o pokemon_gui.exe

# Kompilasi versi Console
g++ -static -Wall -Wextra -pedantic main.cpp dll.cpp mll.cpp sll.cpp -o pokemon.exe
```

---

## 📸 Pratinjau

Aset karakter dan latar visual yang digunakan langsung di dalam `gui/assets/`:

| Komponen | Pratinjau |
| :--- | :--- |
| **Latar Lobby Arena**<br>Arena cyber-night tempat Trainer dan Lead Pokemon (Slot 1) berdiri | <img src="gui/assets/lobby_bg.jpg" width="380" alt="Lobby Arena"> |
| **Trainer & Potret Profil**<br>Karakter Trainer 3D di panggung utama dan kartu profil kiri atas | <img src="gui/assets/sprites/trainer.png" width="160" alt="Trainer 3D"> <img src="gui/assets/trainer_avatar.jpg" width="160" alt="Trainer Avatar"> |
| **Karakter Pokemon 3D (Sample Party)**<br>*Ignis Drake*, *Aero Wing*, dan *Volt Lynx* yang tampil di lobi & pemilihan karakter | <img src="gui/assets/sprites/fire-drake.png" width="120" alt="Fire Drake"> <img src="gui/assets/sprites/sky-bird.png" width="120" alt="Sky Bird"> <img src="gui/assets/sprites/spark-lynx.png" width="120" alt="Spark Lynx"> |
| **Karakter Pokemon 3D Tambahan**<br>*Sprout Shell*, *Aqua Fin*, dan *Shade Wisp* saat registrasi Pokemon baru | <img src="gui/assets/sprites/leaf-tort.png" width="120" alt="Leaf Tort"> <img src="gui/assets/sprites/aqua-fin.png" width="120" alt="Aqua Fin"> <img src="gui/assets/sprites/shade-wisp.png" width="120" alt="Shade Wisp"> |

---

## 🎮 Kontrol & Menu

### Kontrol di Mode GUI (`pokemon_gui.exe`)

| Elemen | Fungsi |
| :--- | :--- |
| Tombol **`★ START ★`** *(Loading Screen)* | Masuk dari layar loading ke Lobby Arena & memulai musik latar (BGM) |
| Tombol **BGM: ON / OFF** *(kanan atas)* | Memutar atau mematikan musik latar (`gui/assets/bgm.wav`) |
| Ikon **Pokemon Management** *(Pokeball di kanan)* | Satu-satunya menu lobi yang dapat diklik untuk membuka panel manajemen |
| Tab **Party** | Lihat seluruh slot (1–6), cari ID/Nama, urutkan Level (↑/↓), tukar posisi, jadikan Lead, kirim ke PC Box, atau Release |
| Tab **+ Tambah Pokemon** | Tambah Pokemon baru di slot pertama/terakhir, pilih karakter visual + *live preview*, isi move awal, atau kirim ke PC Box jika Party penuh |
| Tab **Kelola Moves** | Pilih Pokemon di Party untuk menambah (maks 4) atau menghapus jurus |
| Tab **PC Box** | Lihat daftar cadangan di *Bill's PC* dan pindahkan ke Party (*Withdraw*) |

### Menu di Mode Console (`pokemon.exe`)

| Pilihan | Fungsi |
| :--- | :--- |
| `1` | Tambah Pokemon ke Party (validasi maks 6; tawarkan kirim ke PC Box jika penuh) |
| `2` | Lihat seluruh isi Party beserta daftar moves masing-masing Pokemon |
| `3` | Cari Pokemon di Party berdasarkan ID atau Nama (*case-insensitive*) |
| `4` | Tukar posisi dua slot Pokemon di Party |
| `5` | Hapus (*Release*) Pokemon dari Party berdasarkan ID atau Nama |
| `6` | Kelola Moves (tambah / hapus jurus untuk Pokemon tertentu, maks 4) |
| `7` | Urutkan Party berdasarkan Level (*Ascending* / *Descending*) |
| `8` | Menu PC Box (Lihat isi, *Withdraw* ke Party, *Deposit* dari Party) |
| `0` | Keluar program dan membersihkan seluruh alokasi memori dinamis |

> [!NOTE]
> Saat program pertama kali dijalankan, sudah tersedia data awal agar semua fitur bisa langsung dicoba: **Charmander** (Lv.12), **Pidgey** (Lv.9), dan **Rattata** (Lv.7) di Party, serta **Pikachu** (Lv.10) di PC Box.

---

## 🧱 Struktur Data

Sesuai ketentuan tugas, **semua struktur data inti dibuat manual** menggunakan `struct` dan `pointer` tanpa memakai container STL (`std::vector`, `std::list`, `std::map`, `std::queue`, `std::stack`).

| Mekanik | Struktur Data | Jenis | Penggunaan di Aplikasi |
| :--- | :--- | :--- | :--- |
| **Party Pokemon** *(maks 6 slot)* | Doubly Linked List (`Party`, `NodePokemon`) | Linear | Menyimpan urutan Pokemon di Party. Mendukung penyisipan di awal/akhir, penghapusan di posisi mana pun, traversal maju, pengurutan level, dan pertukaran dua slot langsung lewat manipulasi pointer (`swapNodes`). |
| **Relasi Pokemon ↔ Moves** *(maks 4 jurus)* | Multi Linked List (`NodePokemon` → `NodeMove`) | Non-linear (Induk-Anak) | Setiap node Pokemon (induk) menyimpan pointer `headMove` ke Singly Linked List daftar moves (anak), sehingga daftar jurus terikat per Pokemon dan ikut didealokasi saat Pokemon dihapus. |
| **PC Box** *(Bill's PC)* | Singly Linked List (`PCBox`) | Linear | Menyimpan cadangan Pokemon secara dinamis tanpa batas kapasitas tetap ketika Party sudah penuh (6/6) atau saat pengguna memindahkan Pokemon dari Party ke Box. |

| File | ADT | Operasi yang Diimplementasikan |
| :--- | :--- | :--- |
| [dll.h](dll.h) / [dll.cpp](dll.cpp) | Doubly Linked List | `initParty`, `insertFirst`, `insertLast`, `deleteFirst`, `deleteLast`, `deleteAfter`, `swapNodes`, `getNodeBySlot`, `detachFromParty`, `cleanupParty` |
| [mll.h](mll.h) / [mll.cpp](mll.cpp) | Multi Linked List | `createNodeMove`, `createNodePokemon`, `insertMove`, `deleteMove`, `clearMoves`, `dealokasiPokemon`, `printMoves` |
| [sll.h](sll.h) / [sll.cpp](sll.cpp) | Singly Linked List | `initPCBox`, `insertLastPCBox`, `countPCBox`, `detachFromPCBox`, `cleanupPCBox`, `printPCBox` |

---

## 🏗️ Arsitektur

Kode aplikasi memisahkan modul struktur data inti dari antarmuka pengguna:

- **`types.h`, `dll.*`, `mll.*`, `sll.*`** memuat seluruh definisi `struct` dan manipulasi pointer DLL, MLL, dan SLL.
- **`gui_server.cpp`** menjalankan server HTTP lokal (Winsock2) yang memanggil modul DLL/MLL/SLL yang sama untuk melayani antarmuka web di folder `gui/`.
- **`main.cpp`** menjalankan modul DLL/MLL/SLL yang sama dalam bentuk aplikasi teks di terminal.

```text
+-------------------------------------------------------------------+
|                     GUI FRONTEND (gui/)                           |
|  Loading Screen (START) · Lobby Arena · Pokemon Management Modal  |
|  Audio BGM (bgm.wav) · 3D Sprites (assets/sprites/*.png)          |
+---------------------------------+---------------------------------+
                                  | HTTP + JSON (127.0.0.1:8765)
                                  v
+-------------------------------------------------------------------+
|                  BACKEND C++ (gui_server.cpp)                     |
|  Routing API (/api/state, /api/party/*, /api/moves/*, /api/pcbox) |
+---------------------------------+---------------------------------+
                                  |
                                  v
+-------------------------------------------------------------------+
|         CORE STRUKTUR DATA MANUAL (Tanpa Container STL)           |
|  types.h     -> Move, NodeMove, Pokemon, NodePokemon, Party, PCBox|
|  dll.h/.cpp  -> Doubly Linked List (Party Pokemon, maks 6)        |
|  mll.h/.cpp  -> Multi Linked List (Pokemon -> Moves, maks 4)      |
|  sll.h/.cpp  -> Singly Linked List (PC Box)                       |
+---------------------------------+---------------------------------+
                                  ^
                                  |
+---------------------------------+---------------------------------+
|                   CONSOLE APP (main.cpp)                          |
|  Menu Interaktif Teks Terminal (Pilihan 1-8 & 0)                  |
+-------------------------------------------------------------------+
```

---

## 📁 Struktur Folder

```text
TUBES STRUKDAT/
├── types.h                  # Definisi struct inti (Move, NodeMove, Pokemon, NodePokemon, Party, PCBox)
├── dll.h / dll.cpp          # Implementasi manual Doubly Linked List (Party)
├── mll.h / mll.cpp          # Implementasi manual Multi Linked List (Pokemon <-> Moves)
├── sll.h / sll.cpp          # Implementasi manual Singly Linked List (PC Box)
├── main.cpp                 # Entry point aplikasi mode Console
├── gui_server.cpp           # Server HTTP lokal C++ untuk menghubungkan GUI ke DLL/MLL/SLL
├── pokemon.exe              # Executable mode Console (static build)
├── pokemon_gui.exe          # Executable mode GUI Lobby (static build)
├── gui/
│   ├── index.html           # Struktur halaman Loading Screen, Lobby Arena, & Modal Management
│   ├── style.css            # Styling HUD Lobby, animasi loading, & panel manajemen
│   ├── app.js               # Logika UI, render karakter, kontrol BGM, & pemanggilan API C++
│   └── assets/
│       ├── bgm.wav          # Background music sintesis original (bebas hak cipta)
│       ├── lobby_bg.jpg     # Latar panggung lobby arena original
│       ├── trainer_avatar.jpg # Potret profil trainer original
│       └── sprites/         # Render karakter 3D PNG transparan (trainer & 6 karakter monster)
└── README.md
```

---

## ⌨️ Command Line

| Perintah | Keterangan |
| :--- | :--- |
| `.\pokemon_gui.exe` | Menjalankan server lokal dan otomatis membuka jendela GUI Lobby |
| `.\pokemon_gui.exe --no-open` | Menjalankan server GUI tanpa membuka jendela browser secara otomatis (akses manual via `http://127.0.0.1:8765`) |
| `.\pokemon.exe` | Menjalankan aplikasi versi Console di terminal |

---

## 👥 Anggota Tim

| No | Nama | NIM |
| :---: | :--- | :--- |
| 1 | **Raisya Valinda Febriani** | `109102500019` |
| 2 | **Ilham Ramadanni** | `109102500021` |
| 3 | **Yumna Dhiyaul Auliyah** | `109102500034` |

Dibuat untuk mata kuliah **Struktur Data**, semester ganjil 2026/2027.

### Penggunaan AI

Dalam pengerjaan kode struktur data modular, server HTTP C++, antarmuka GUI Lobby, aset visual original, musik latar sintesis, serta dokumentasi `README.md`, tim dibantu oleh AI untuk mempercepat pengembangan dan pengujian aplikasi guna memenuhi Tugas Besar Struktur Data.

---

## 📄 Kredit & Lisensi

Seluruh aset visual (`lobby_bg.jpg`, `trainer_avatar.jpg`, sprite 3D PNG, serta ilustrasi vektor SVG/Canvas) dan audio latar (`bgm.wav`) dibuat secara original/prosedural khusus untuk proyek ini agar bebas dari pelanggaran hak cipta aset komersial.
