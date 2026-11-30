/**
 * ============================================================================
 *  POKEMON PARTY MANAGEMENT SYSTEM - GUI BACKEND SERVER (Win32 + Winsock2)
 * ============================================================================
 *  Menghubungkan antarmuka GUI Web/App modern secara langsung dengan struktur
 *  data manual C++ pada file terpisah:
 *  - dll.h / dll.cpp : Doubly Linked List (Party Pokemon, maks 6)
 *  - mll.h / mll.cpp : Multi Linked List (Relasi Pokemon -> Moves, maks 4)
 *  - sll.h / sll.cpp : Singly Linked List (PC Box)
 *  Tanpa library/container STL (vector, list, map, queue, stack).
 * ============================================================================
 */

#ifndef _WIN32_WINNT
#define _WIN32_WINNT 0x0601
#endif

#include <winsock2.h>
#include <ws2tcpip.h>
#include <windows.h>
#include <shellapi.h>

#include <iostream>
#include <fstream>
#include <sstream>
#include <string>

#include "types.h"
#include "dll.h"
#include "mll.h"
#include "sll.h"

using namespace std;

// State global struktur data aplikasi
static Party g_party;
static PCBox g_box;
static string g_baseDir;

// ============================================================================
// HELPER STRING, URL-DECODE, JSON ESCAPE
// ============================================================================

string getExeDirectory() {
    char buf[MAX_PATH];
    DWORD len = GetModuleFileNameA(NULL, buf, MAX_PATH);
    if (len == 0) return ".";
    string full(buf, len);
    size_t pos = full.find_last_of("\\/");
    if (pos == string::npos) return ".";
    return full.substr(0, pos);
}

string escapeJson(const string& s) {
    string out;
    for (size_t i = 0; i < s.length(); i++) {
        char c = s[i];
        if (c == '"') out += "\\\"";
        else if (c == '\\') out += "\\\\";
        else if (c == '\n') out += "\\n";
        else if (c == '\r') out += "\\r";
        else if (c == '\t') out += "\\t";
        else out += c;
    }
    return out;
}

int hexVal(char c) {
    if (c >= '0' && c <= '9') return c - '0';
    if (c >= 'a' && c <= 'f') return c - 'a' + 10;
    if (c >= 'A' && c <= 'F') return c - 'A' + 10;
    return -1;
}

string urlDecode(const string& s) {
    string out;
    for (size_t i = 0; i < s.length(); i++) {
        if (s[i] == '+') {
            out += ' ';
        } else if (s[i] == '%' && i + 2 < s.length()) {
            int h1 = hexVal(s[i + 1]);
            int h2 = hexVal(s[i + 2]);
            if (h1 >= 0 && h2 >= 0) {
                out += static_cast<char>((h1 << 4) | h2);
                i += 2;
            } else {
                out += s[i];
            }
        } else {
            out += s[i];
        }
    }
    return out;
}

// Mengambil nilai parameter dari query / body application/x-www-form-urlencoded
string getParam(const string& data, const string& key) {
    size_t pos = 0;
    while (pos < data.length()) {
        size_t amp = data.find('&', pos);
        string pair = (amp == string::npos) ? data.substr(pos) : data.substr(pos, amp - pos);
        size_t eq = pair.find('=');
        if (eq != string::npos) {
            string k = urlDecode(pair.substr(0, eq));
            if (k == key) {
                return urlDecode(pair.substr(eq + 1));
            }
        }
        if (amp == string::npos) break;
        pos = amp + 1;
    }
    return "";
}

bool parseIntSafe(const string& s, int& outVal) {
    if (s.empty()) return false;
    size_t i = 0;
    bool neg = false;
    if (s[0] == '-') {
        neg = true;
        i = 1;
    }
    if (i >= s.length()) return false;
    long long acc = 0;
    for (; i < s.length(); i++) {
        if (s[i] < '0' || s[i] > '9') return false;
        acc = acc * 10 + (s[i] - '0');
        if (acc > 1000000) return false;
    }
    outVal = static_cast<int>(neg ? -acc : acc);
    return true;
}

// ============================================================================
// SERIALISASI JSON MANUAL DARI LINKED LIST (DLL, MLL, SLL)
// ============================================================================

string serializePokemonNode(const NodePokemon* node, int slot) {
    ostringstream oss;
    oss << "{"
        << "\"slot\":" << slot << ","
        << "\"idPokemon\":" << node->info.idPokemon << ","
        << "\"namaPokemon\":\"" << escapeJson(node->info.namaPokemon) << "\","
        << "\"tipe\":\"" << escapeJson(node->info.tipe) << "\","
        << "\"level\":" << node->info.level << ","
        << "\"hp\":" << node->info.hp << ","
        << "\"maxHP\":" << node->info.maxHP << ","
        << "\"sprite\":\"" << escapeJson(node->info.sprite) << "\","
        << "\"jmlMove\":" << node->jmlMove << ","
        << "\"moves\":[";

    NodeMove* m = node->headMove;
    bool firstMove = true;
    while (m != NULL) {
        if (!firstMove) oss << ",";
        oss << "{"
            << "\"idMove\":" << m->info.idMove << ","
            << "\"namaMove\":\"" << escapeJson(m->info.namaMove) << "\","
            << "\"tipeMove\":\"" << escapeJson(m->info.tipeMove) << "\","
            << "\"power\":" << m->info.power << ","
            << "\"pp\":" << m->info.pp
            << "}";
        firstMove = false;
        m = m->next;
    }
    oss << "]}";
    return oss.str();
}

string serializeFullState(const string& message = "", bool ok = true, bool full = false) {
    ostringstream oss;
    oss << "{"
        << "\"ok\":" << (ok ? "true" : "false") << ","
        << "\"full\":" << (full ? "true" : "false") << ","
        << "\"message\":\"" << escapeJson(message) << "\","
        << "\"maxParty\":" << MAX_PARTY << ","
        << "\"maxMoves\":" << MAX_MOVES << ","
        << "\"partyCount\":" << g_party.jumlah << ","
        << "\"pcBoxCount\":" << countPCBox(g_box) << ","
        << "\"party\":[";

    NodePokemon* curr = g_party.head;
    int slot = 1;
    bool first = true;
    while (curr != NULL) {
        if (!first) oss << ",";
        oss << serializePokemonNode(curr, slot);
        first = false;
        curr = curr->next;
        slot++;
    }

    oss << "],\"pcbox\":[";
    curr = g_box.head;
    int idx = 1;
    first = true;
    while (curr != NULL) {
        if (!first) oss << ",";
        oss << serializePokemonNode(curr, idx);
        first = false;
        curr = curr->next;
        idx++;
    }
    oss << "]}";
    return oss.str();
}

bool isPokemonIdExists(int id) {
    NodePokemon* curr = g_party.head;
    while (curr != NULL) {
        if (curr->info.idPokemon == id) return true;
        curr = curr->next;
    }
    curr = g_box.head;
    while (curr != NULL) {
        if (curr->info.idPokemon == id) return true;
        curr = curr->next;
    }
    return false;
}

void initDummyData() {
    NodePokemon* charmander = createNodePokemon({4, "Charmander", "Fire", 12, 35, 35, "fire-drake"});
    insertMove(charmander, {10, "Scratch", "Normal", 40, 35});
    insertMove(charmander, {52, "Ember", "Fire", 40, 25});
    insertMove(charmander, {232, "Metal Claw", "Steel", 50, 35});
    insertLast(g_party, charmander);

    NodePokemon* pidgey = createNodePokemon({16, "Pidgey", "Normal/Flying", 9, 28, 28, "sky-bird"});
    insertMove(pidgey, {33, "Tackle", "Normal", 35, 35});
    insertMove(pidgey, {16, "Gust", "Flying", 40, 35});
    insertMove(pidgey, {98, "Quick Attack", "Normal", 40, 30});
    insertLast(g_party, pidgey);

    NodePokemon* rattata = createNodePokemon({19, "Rattata", "Normal", 7, 22, 22, "swift-fox"});
    insertMove(rattata, {33, "Tackle", "Normal", 35, 35});
    insertMove(rattata, {39, "Tail Whip", "Normal", 0, 30});
    insertMove(rattata, {98, "Quick Attack", "Normal", 40, 30});
    insertLast(g_party, rattata);

    NodePokemon* pikachu = createNodePokemon({25, "Pikachu", "Electric", 10, 30, 30, "spark-lynx"});
    insertMove(pikachu, {84, "ThunderShock", "Electric", 40, 30});
    insertMove(pikachu, {98, "Quick Attack", "Normal", 40, 30});
    insertLastPCBox(g_box, pikachu);
}

// ============================================================================
// ROUTER HTTP & STATIC FILE SERVING
// ============================================================================

string getMimeType(const string& path) {
    string lower = toLowerStr(path);
    if (lower.rfind(".html") == lower.length() - 5) return "text/html; charset=utf-8";
    if (lower.rfind(".css") == lower.length() - 4) return "text/css; charset=utf-8";
    if (lower.rfind(".js") == lower.length() - 3) return "application/javascript; charset=utf-8";
    if (lower.rfind(".jpg") == lower.length() - 4 || lower.rfind(".jpeg") == lower.length() - 5) return "image/jpeg";
    if (lower.rfind(".png") == lower.length() - 4) return "image/png";
    if (lower.rfind(".svg") == lower.length() - 4) return "image/svg+xml";
    if (lower.rfind(".wav") == lower.length() - 4) return "audio/wav";
    return "application/octet-stream";
}

void sendHttpResponse(SOCKET client, int statusCode, const string& statusText,
                      const string& contentType, const string& body) {
    ostringstream header;
    header << "HTTP/1.1 " << statusCode << " " << statusText << "\r\n"
           << "Content-Type: " << contentType << "\r\n"
           << "Content-Length: " << body.size() << "\r\n"
           << "Cache-Control: no-cache\r\n"
           << "Connection: close\r\n\r\n";

    string hdrStr = header.str();
    send(client, hdrStr.c_str(), static_cast<int>(hdrStr.size()), 0);
    if (!body.empty()) {
        size_t sentTotal = 0;
        while (sentTotal < body.size()) {
            int chunk = static_cast<int>(body.size() - sentTotal);
            int n = send(client, body.data() + sentTotal, chunk, 0);
            if (n <= 0) break;
            sentTotal += static_cast<size_t>(n);
        }
    }
}

string handleApiRequest(const string& method, const string& path, const string& body) {
    if (method == "GET" && path == "/api/state") {
        return serializeFullState("OK", true, false);
    }

    if (method == "GET" && path.find("/api/search") == 0) {
        size_t qPos = path.find('?');
        string queryStr = (qPos != string::npos) ? path.substr(qPos + 1) : "";
        string q = toLowerStr(getParam(queryStr, "q"));
        int qId = -1;
        bool isNum = parseIntSafe(q, qId);

        ostringstream oss;
        oss << "{\"ok\":true,\"results\":[";
        NodePokemon* curr = g_party.head;
        int slot = 1;
        bool first = true;
        while (curr != NULL) {
            bool match = false;
            if (q.empty()) {
                match = true;
            } else if (isNum && curr->info.idPokemon == qId) {
                match = true;
            } else if (toLowerStr(curr->info.namaPokemon).find(q) != string::npos ||
                       toLowerStr(curr->info.tipe).find(q) != string::npos) {
                match = true;
            }
            if (match) {
                if (!first) oss << ",";
                oss << serializePokemonNode(curr, slot);
                first = false;
            }
            curr = curr->next;
            slot++;
        }
        oss << "]}";
        return oss.str();
    }

    if (method == "POST" && path == "/api/party/add") {
        int id = 0, level = 0, hp = 0, maxHP = 0;
        string nama = getParam(body, "nama");
        string tipe = getParam(body, "tipe");
        string sprite = getParam(body, "sprite");
        string pos = getParam(body, "pos");
        string toBox = getParam(body, "toBox");

        if (!parseIntSafe(getParam(body, "id"), id) || id < 1 || id > 9999) {
            return serializeFullState("ID Pokemon harus angka 1-9999.", false);
        }
        if (isPokemonIdExists(id)) {
            return serializeFullState("ID Pokemon sudah terdaftar di Party atau PC Box!", false);
        }
        if (nama.empty() || tipe.empty()) {
            return serializeFullState("Nama dan Tipe Pokemon tidak boleh kosong.", false);
        }
        if (!parseIntSafe(getParam(body, "level"), level) || level < 1 || level > 100) {
            return serializeFullState("Level harus antara 1-100.", false);
        }
        if (!parseIntSafe(getParam(body, "maxHP"), maxHP) || maxHP < 1 || maxHP > 999) {
            return serializeFullState("Max HP harus antara 1-999.", false);
        }
        if (!parseIntSafe(getParam(body, "hp"), hp) || hp < 0 || hp > maxHP) {
            return serializeFullState("HP harus antara 0 sampai Max HP.", false);
        }

        NodePokemon* newNode = createNodePokemon({id, nama, tipe, level, hp, maxHP, sprite});

        // Opsional move awal saat tambah Pokemon
        string moveNama = getParam(body, "moveNama");
        if (!moveNama.empty()) {
            int moveId = 1, movePower = 40, movePP = 25;
            parseIntSafe(getParam(body, "moveId"), moveId);
            parseIntSafe(getParam(body, "movePower"), movePower);
            parseIntSafe(getParam(body, "movePP"), movePP);
            string moveTipe = getParam(body, "moveTipe");
            if (moveTipe.empty()) moveTipe = tipe;
            if (moveId < 1) moveId = 1;
            if (movePower < 0) movePower = 0;
            if (movePP < 1) movePP = 1;
            insertMove(newNode, {moveId, moveNama, moveTipe, movePower, movePP});
        }

        if (g_party.jumlah >= MAX_PARTY) {
            if (toBox == "1") {
                insertLastPCBox(g_box, newNode);
                return serializeFullState("Party penuh (6/6)! " + nama + " dikirim ke PC Box.", true, false);
            }
            dealokasiPokemon(newNode);
            return serializeFullState("Party sudah penuh (6/6)! Kirim ke PC Box?", false, true);
        }

        if (pos == "first") {
            insertFirst(g_party, newNode);
            return serializeFullState(nama + " berhasil ditambahkan ke Slot 1!", true);
        } else {
            insertLast(g_party, newNode);
            return serializeFullState(nama + " berhasil ditambahkan ke Slot " + to_string(g_party.jumlah) + "!", true);
        }
    }

    if (method == "POST" && path == "/api/party/delete") {
        int slot = 0;
        if (!parseIntSafe(getParam(body, "slot"), slot)) {
            return serializeFullState("Slot tidak valid.", false);
        }
        NodePokemon* target = getNodeBySlot(g_party, slot);
        if (target == NULL) {
            return serializeFullState("Pokemon pada slot tersebut tidak ditemukan.", false);
        }
        string nama = target->info.namaPokemon;
        NodePokemon* removed = NULL;
        if (detachFromParty(g_party, target, removed) && removed != NULL) {
            dealokasiPokemon(removed);
            return serializeFullState(nama + " berhasil di-release dari Party!", true);
        }
        return serializeFullState("Gagal menghapus Pokemon dari Party.", false);
    }

    if (method == "POST" && path == "/api/party/swap") {
        int slot1 = 0, slot2 = 0;
        if (!parseIntSafe(getParam(body, "slot1"), slot1) ||
            !parseIntSafe(getParam(body, "slot2"), slot2)) {
            return serializeFullState("Slot pertukaran tidak valid.", false);
        }
        NodePokemon* nodeA = getNodeBySlot(g_party, slot1);
        NodePokemon* nodeB = getNodeBySlot(g_party, slot2);
        if (nodeA == NULL || nodeB == NULL || nodeA == nodeB) {
            return serializeFullState("Pilih dua slot berbeda yang valid.", false);
        }
        string namaA = nodeA->info.namaPokemon;
        string namaB = nodeB->info.namaPokemon;
        if (swapNodes(g_party, nodeA, nodeB)) {
            return serializeFullState("Posisi " + namaA + " dan " + namaB + " berhasil ditukar!", true);
        }
        return serializeFullState("Gagal menukar posisi Pokemon.", false);
    }

    if (method == "POST" && path == "/api/party/sort") {
        if (g_party.jumlah < 2) {
            return serializeFullState("Minimal 2 Pokemon untuk mengurutkan Party.", false);
        }
        string order = getParam(body, "order");
        bool descending = (order != "asc");

        bool swapped;
        do {
            swapped = false;
            NodePokemon* curr = g_party.head;
            while (curr != NULL && curr->next != NULL) {
                NodePokemon* nextNode = curr->next;
                bool perluTukar = descending
                    ? (curr->info.level < nextNode->info.level)
                    : (curr->info.level > nextNode->info.level);
                if (perluTukar) {
                    swapNodes(g_party, curr, nextNode);
                    swapped = true;
                } else {
                    curr = curr->next;
                }
            }
        } while (swapped);

        return serializeFullState(
            string("Party diurutkan berdasarkan Level (") + (descending ? "Tertinggi -> Terendah" : "Terendah -> Tertinggi") + ")!",
            true);
    }

    if (method == "POST" && path == "/api/moves/add") {
        int slot = 0, idMove = 0, power = 0, pp = 0;
        string namaMove = getParam(body, "namaMove");
        string tipeMove = getParam(body, "tipeMove");
        if (!parseIntSafe(getParam(body, "slot"), slot)) {
            return serializeFullState("Slot Pokemon tidak valid.", false);
        }
        NodePokemon* target = getNodeBySlot(g_party, slot);
        if (target == NULL) {
            return serializeFullState("Pokemon tidak ditemukan.", false);
        }
        if (target->jmlMove >= MAX_MOVES) {
            return serializeFullState(target->info.namaPokemon + " sudah memiliki maksimal 4 moves!", false);
        }
        if (!parseIntSafe(getParam(body, "idMove"), idMove) || idMove < 1 || idMove > 9999 ||
            namaMove.empty() || tipeMove.empty() ||
            !parseIntSafe(getParam(body, "power"), power) || power < 0 || power > 300 ||
            !parseIntSafe(getParam(body, "pp"), pp) || pp < 1 || pp > 40) {
            return serializeFullState("Data Move tidak valid (ID 1-9999, Power 0-300, PP 1-40).", false);
        }
        if (insertMove(target, {idMove, namaMove, tipeMove, power, pp})) {
            return serializeFullState("Move " + namaMove + " dipelajari oleh " + target->info.namaPokemon + "!", true);
        }
        return serializeFullState("Gagal menambahkan move (ID atau Nama Move sudah ada).", false);
    }

    if (method == "POST" && path == "/api/moves/delete") {
        int slot = 0, idMove = 0;
        if (!parseIntSafe(getParam(body, "slot"), slot) ||
            !parseIntSafe(getParam(body, "idMove"), idMove)) {
            return serializeFullState("Parameter hapus move tidak valid.", false);
        }
        NodePokemon* target = getNodeBySlot(g_party, slot);
        if (target == NULL) {
            return serializeFullState("Pokemon tidak ditemukan.", false);
        }
        if (deleteMove(target, idMove)) {
            return serializeFullState("Move berhasil dilupakan oleh " + target->info.namaPokemon + ".", true);
        }
        return serializeFullState("Move tidak ditemukan.", false);
    }

    if (method == "POST" && path == "/api/pcbox/withdraw") {
        int index = 0;
        if (!parseIntSafe(getParam(body, "index"), index)) {
            return serializeFullState("Nomor PC Box tidak valid.", false);
        }
        if (g_party.jumlah >= MAX_PARTY) {
            return serializeFullState("Party penuh (6/6)! Kirim atau hapus Pokemon dari Party dulu.", false);
        }
        NodePokemon* diambil = detachFromPCBox(g_box, index);
        if (diambil == NULL) {
            return serializeFullState("Pokemon tidak ditemukan di PC Box.", false);
        }
        insertLast(g_party, diambil);
        return serializeFullState(diambil->info.namaPokemon + " dipindahkan dari PC Box ke Party!", true);
    }

    if (method == "POST" && path == "/api/pcbox/deposit") {
        int slot = 0;
        if (!parseIntSafe(getParam(body, "slot"), slot)) {
            return serializeFullState("Slot Party tidak valid.", false);
        }
        NodePokemon* target = getNodeBySlot(g_party, slot);
        NodePokemon* detached = NULL;
        if (detachFromParty(g_party, target, detached) && detached != NULL) {
            insertLastPCBox(g_box, detached);
            return serializeFullState(detached->info.namaPokemon + " dikirim ke PC Box!", true);
        }
        return serializeFullState("Gagal memindahkan Pokemon ke PC Box.", false);
    }

    return serializeFullState("Endpoint tidak ditemukan.", false);
}

void handleClient(SOCKET client) {
    string raw;
    char buf[4096];
    int n = recv(client, buf, sizeof(buf), 0);
    if (n <= 0) {
        closesocket(client);
        return;
    }
    raw.append(buf, n);

    size_t hdrEnd = raw.find("\r\n\r\n");
    while (hdrEnd == string::npos && raw.size() < 65536) {
        n = recv(client, buf, sizeof(buf), 0);
        if (n <= 0) break;
        raw.append(buf, n);
        hdrEnd = raw.find("\r\n\r\n");
    }
    if (hdrEnd == string::npos) {
        closesocket(client);
        return;
    }

    string headers = raw.substr(0, hdrEnd);
    string body = raw.substr(hdrEnd + 4);

    // Baca Content-Length jika POST
    int contentLength = 0;
    string lowerHdr = toLowerStr(headers);
    size_t clPos = lowerHdr.find("content-length:");
    if (clPos != string::npos) {
        size_t lineEnd = lowerHdr.find("\r\n", clPos);
        string clVal = lowerHdr.substr(clPos + 15, (lineEnd == string::npos ? lowerHdr.length() : lineEnd) - (clPos + 15));
        size_t firstDigit = clVal.find_first_of("0123456789");
        if (firstDigit != string::npos) {
            parseIntSafe(clVal.substr(firstDigit, clVal.find_last_of("0123456789") - firstDigit + 1), contentLength);
        }
    }
    while (static_cast<int>(body.size()) < contentLength) {
        n = recv(client, buf, sizeof(buf), 0);
        if (n <= 0) break;
        body.append(buf, n);
    }
    if (contentLength > 0 && static_cast<int>(body.size()) > contentLength) {
        body = body.substr(0, contentLength);
    }

    // Parse request line
    size_t firstLineEnd = headers.find("\r\n");
    string reqLine = (firstLineEnd == string::npos) ? headers : headers.substr(0, firstLineEnd);
    istringstream rls(reqLine);
    string method, path;
    rls >> method >> path;

    if (path.find("/api/") == 0) {
        string json = handleApiRequest(method, path, body);
        sendHttpResponse(client, 200, "OK", "application/json; charset=utf-8", json);
        closesocket(client);
        return;
    }

    // Strip query string untuk file statis
    size_t qPos = path.find('?');
    if (qPos != string::npos) path = path.substr(0, qPos);
    if (path == "/") path = "/index.html";

    // Cegah path traversal
    if (path.find("..") != string::npos) {
        sendHttpResponse(client, 403, "Forbidden", "text/plain", "Forbidden");
        closesocket(client);
        return;
    }

    string filePath = g_baseDir + "\\gui";
    for (size_t i = 0; i < path.length(); i++) {
        filePath += (path[i] == '/') ? '\\' : path[i];
    }

    ifstream ifs(filePath.c_str(), ios::binary);
    if (!ifs.is_open()) {
        sendHttpResponse(client, 404, "Not Found", "text/plain", "File not found: " + path);
        closesocket(client);
        return;
    }

    ostringstream fileBuf;
    fileBuf << ifs.rdbuf();
    sendHttpResponse(client, 200, "OK", getMimeType(filePath), fileBuf.str());
    closesocket(client);
}

void openGuiWindow(int port) {
    string url = "http://127.0.0.1:" + to_string(port);
    // Coba buka sebagai jendela aplikasi standalone via Microsoft Edge (--app)
    const char* edgePaths[2] = {
        "C:\\Program Files (x86)\\Microsoft\\Edge\\Application\\msedge.exe",
        "C:\\Program Files\\Microsoft\\Edge\\Application\\msedge.exe"
    };
    for (int i = 0; i < 2; i++) {
        DWORD attrs = GetFileAttributesA(edgePaths[i]);
        if (attrs != INVALID_FILE_ATTRIBUTES) {
            string args = "--app=" + url + " --window-size=1280,760";
            HINSTANCE res = ShellExecuteA(NULL, "open", edgePaths[i], args.c_str(), NULL, SW_SHOWNORMAL);
            if (reinterpret_cast<INT_PTR>(res) > 32) {
                return;
            }
        }
    }
    // Fallback ke browser default
    ShellExecuteA(NULL, "open", url.c_str(), NULL, NULL, SW_SHOWNORMAL);
}

int main(int argc, char* argv[]) {
    bool autoOpen = true;
    for (int i = 1; i < argc; i++) {
        if (string(argv[i]) == "--no-open") {
            autoOpen = false;
        }
    }

    g_baseDir = getExeDirectory();
    initParty(g_party);
    initPCBox(g_box);
    initDummyData();

    WSADATA wsaData;
    if (WSAStartup(MAKEWORD(2, 2), &wsaData) != 0) {
        cout << "[!] Gagal inisialisasi Winsock.\n";
        return 1;
    }

    SOCKET serverSock = socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);
    if (serverSock == INVALID_SOCKET) {
        WSACleanup();
        return 1;
    }

    int opt = 1;
    setsockopt(serverSock, SOL_SOCKET, SO_REUSEADDR, reinterpret_cast<const char*>(&opt), sizeof(opt));

    int port = 8765;
    bool bound = false;
    for (int p = 8765; p <= 8775; p++) {
        sockaddr_in addr;
        addr.sin_family = AF_INET;
        addr.sin_addr.s_addr = inet_addr("127.0.0.1");
        addr.sin_port = htons(static_cast<u_short>(p));
        if (bind(serverSock, reinterpret_cast<sockaddr*>(&addr), sizeof(addr)) == 0) {
            port = p;
            bound = true;
            break;
        }
    }

    if (!bound || listen(serverSock, 16) == SOCKET_ERROR) {
        cout << "[!] Gagal membuka server lokal.\n";
        closesocket(serverSock);
        WSACleanup();
        return 1;
    }

    cout << "=========================================================\n";
    cout << "  POKEMON PARTY MANAGEMENT - GUI LOBBY SERVER\n";
    cout << "=========================================================\n";
    cout << "  Backend C++: DLL (Party) + MLL (Moves) + SLL (PC Box)\n";
    cout << "  URL GUI    : http://127.0.0.1:" << port << "\n";
    cout << "  Jangan tutup jendela ini selama GUI masih digunakan.\n";
    cout << "=========================================================\n";

    if (autoOpen) {
        openGuiWindow(port);
    }

    while (true) {
        SOCKET client = accept(serverSock, NULL, NULL);
        if (client == INVALID_SOCKET) break;
        handleClient(client);
    }

    closesocket(serverSock);
    WSACleanup();
    cleanupParty(g_party);
    cleanupPCBox(g_box);
    return 0;
}
