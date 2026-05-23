#include <iostream>
#include <string>

using namespace std;

// ==========================================
// SECTION 1: DEKLARASI REPRESTASI ADT
// ==========================================

// 1. Linked List untuk Histori Resi Paket
struct LogNode {
    string catatan;
    LogNode* next;
};

// 2. Objek Paket Utama
struct Paket {
    string noResi;
    string kotaAsal;
    string kotaTujuan;
    LogNode* headHistori; // Pointer awal histori paket
    LogNode* tailHistori; // Pointer akhir histori paket
};

// 3. Queue FIFO untuk Antrean Gudang/Hub
struct QueueNode {
    Paket* dataPaket;
    QueueNode* next;
};

struct HubQueue {
    QueueNode* head;
    QueueNode* tail;
};

// 4. Graph Adjacency List untuk Rute Logistik
struct Edge {
    string kotaTujuan;
    int jarak;
    Edge* next;
};

struct Vertex {
    string namaKota;
    HubQueue gudang;      // Tiap kota punya antrean gudang sendiri
    Edge* edgeHead;       // Jalur keluar dari kota ini
    Vertex* nextVertex;   // List kota lain di dalam graf
};

// Global Pointer untuk menampung awal dari Graf Peta kita
Vertex* startGraph = nullptr; 

// ==========================================
// SECTION 2: FUNGSI HELPER LINKED LIST HISTORI
// ==========================================

// Fungsi untuk mencatat histori baru ke dalam paket (Insert Last Linked List)
void tambahHistori(Paket* p, string catatanPerjalanan) {
    LogNode* nodeBaru = new LogNode();
    nodeBaru->catatan = catatanPerjalanan;
    nodeBaru->next = nullptr;

    if (p->headHistori == nullptr) {
        p->headHistori = nodeBaru;
        p->tailHistori = nodeBaru;
    } else {
        p->tailHistori->next = nodeBaru;
        p->tailHistori = nodeBaru;
    }
}

// ==========================================
// SECTION 3: FUNGSI QUEUE GUDANG (FIFO)
// ==========================================

void enqueuePaket(HubQueue& q, Paket* p) {
    QueueNode* nodeBaru = new QueueNode();
    nodeBaru->dataPaket = p;
    nodeBaru->next = nullptr;

    if (q.head == nullptr) {
        q.head = nodeBaru;
        q.tail = nodeBaru;
    } else {
        q.tail->next = nodeBaru;
        q.tail = nodeBaru;
    }
}

Paket* dequeuePaket(HubQueue& q) {
    if (q.head == nullptr) {
        return nullptr;
    }

    QueueNode* temp = q.head;
    Paket* p = temp->dataPaket;

    q.head = q.head->next;

    if (q.head == nullptr) {
        q.tail = nullptr;
    }

    delete temp; 
    return p;
}

// ==========================================
// SECTION 4: FUNGSI GRAPH PETA (ADJACENCY LIST)
// ==========================================

void tambahKota(string nama) {
    Vertex* kotaBaru = new Vertex();
    kotaBaru->namaKota = nama;
    kotaBaru->gudang.head = nullptr;
    kotaBaru->gudang.tail = nullptr;
    kotaBaru->edgeHead = nullptr;
    kotaBaru->nextVertex = nullptr;

    if (startGraph == nullptr) {
        startGraph = kotaBaru;
    } else {
        Vertex* temp = startGraph;
        while (temp->nextVertex != nullptr) {
            temp = temp->nextVertex;
        }
        temp->nextVertex = kotaBaru;
    }
}

Vertex* cariKota(string nama) {
    Vertex* temp = startGraph;
    while (temp != nullptr) {
        if (temp->namaKota == nama) {
            return temp;
        }
        temp = temp->nextVertex;
    }
    return nullptr;
}

void tambahJalur(string asal, string tujuan, int jarak) {
    Vertex* kotaAsal = cariKota(asal);
    if (kotaAsal == nullptr) return;

    Edge* jalurBaru = new Edge();
    jalurBaru->kotaTujuan = tujuan;
    jalurBaru->jarak = jarak;
    jalurBaru->next = nullptr;

    if (kotaAsal->edgeHead == nullptr) {
        kotaAsal->edgeHead = jalurBaru;
    } else {
        Edge* temp = kotaAsal->edgeHead;
        while (temp->next != nullptr) {
            temp = temp->next;
        }
        temp->next = jalurBaru;
    }
}

// Mengisi Peta Sesuai Instruksi Tugas
void inisialisasiPeta() {
    tambahKota("Jakarta");
    tambahKota("Bandung");
    tambahKota("Sumedang");

    tambahJalur("Jakarta", "Bandung", 150);
    tambahJalur("Bandung", "Sumedang", 45);
    tambahJalur("Jakarta", "Sumedang", 180);
}

// Tampilkan peta rute yang tersedia (Graph Traversal)
void cetakPeta() {
    cout << "\n=== PETA RUTE DISTRIBUSI LOGISTIK ===" << endl;
    Vertex* currKota = startGraph;
    while (currKota != nullptr) {
        cout << "Hub " << currKota->namaKota << " -> Jalur Keluar: ";
        Edge* currEdge = currKota->edgeHead;
        if (currEdge == nullptr) cout << "(Tidak ada rute keluar)";
        while (currEdge != nullptr) {
            cout << "[" << currEdge->kotaTujuan << " (" << currEdge->jarak << " km)] ";
            currEdge = currEdge->next;
        }
        cout << endl;
        currKota = currKota->nextVertex;
    }
    cout << "=====================================\n" << endl;
}

// ==========================================
// SECTION 5: LOGIKA INTI REGISTRASI & DISPATCH
// ==========================================

void registrasiPaket(string resi, string asal, string tujuan) {
    Vertex* kotaAsal = cariKota(asal);
    if (kotaAsal == nullptr) {
        cout << "[Gagal] Kota asal '" << asal << "' tidak ditemukan!" << endl;
        return;
    }

    Paket* paketBaru = new Paket();
    paketBaru->noResi = resi;
    paketBaru->kotaAsal = asal;
    paketBaru->kotaTujuan = tujuan;
    paketBaru->headHistori = nullptr;
    paketBaru->tailHistori = nullptr;

    tambahHistori(paketBaru, "Paket diregistrasi di Hub " + asal + ". Target akhir: " + tujuan);
    enqueuePaket(kotaAsal->gudang, paketBaru);

    cout << "[Sukses] Paket " << resi << " dimasukkan ke Gudang Sortir " << asal << "." << endl;
}

void dispatchPaket(string kotaSekarang, string kotaTujuanBerikutnya) {
    Vertex* asal = cariKota(kotaSekarang);
    Vertex* tujuan = cariKota(kotaTujuanBerikutnya);

    if (asal == nullptr || tujuan == nullptr) {
        cout << "[Gagal] Kota asal atau tujuan transit tidak valid!" << endl;
        return;
    }

    bool jalurTersedia = false;
    Edge* currEdge = asal->edgeHead;
    int jarakRute = 0;

    while (currEdge != nullptr) {
        if (currEdge->kotaTujuan == kotaTujuanBerikutnya) {
            jalurTersedia = true;
            jarakRute = currEdge->jarak;
            break;
        }
        currEdge = currEdge->next;
    }

    if (!jalurTersedia) {
        cout << "[Gagal] Tidak ada rute langsung dari " << kotaSekarang << " ke " << kotaTujuanBerikutnya << "!" << endl;
        return;
    }

    if (asal->gudang.head == nullptr) {
        cout << "[Informasi] Gudang " << kotaSekarang << " kosong. Tidak ada paket untuk dikirim." << endl;
        return;
    }

    Paket* p = dequeuePaket(asal->gudang);

    tambahHistori(p, "Paket keluar dari Hub " + kotaSekarang + " menuju Hub " + kotaTujuanBerikutnya + " (Jarak: " + to_string(jarakRute) + " km)");
    
    if (kotaTujuanBerikutnya == p->kotaTujuan) {
        tambahHistori(p, "Paket Tiba di Tujuan Akhir: Hub " + kotaTujuanBerikutnya + ". (Selesai)");
    } else {
        tambahHistori(p, "Paket tiba di Hub Transit: " + kotaTujuanBerikutnya + " dan mengantre di gudang sortir.");
    }

    enqueuePaket(tujuan->gudang, p);
    cout << "[Sukses] Paket " << p->noResi << " berhasil dipindahkan ke " << kotaTujuanBerikutnya << "." << endl;
}

// ==========================================
// SECTION 6: FITUR LACAK RESI (TRACEBACK)
// ==========================================

// Fungsi untuk mencari paket di seluruh gudang kota & mencetak histori (Linked List Traversal)
void lacakResi(string resi) {
    Vertex* currKota = startGraph;
    Paket* paketDitemukan = nullptr;

    // Menelusuri seluruh Vertex Graph dan isi Queue-nya untuk mencari nomor resi
    while (currKota != nullptr) {
        QueueNode* currAntrean = currKota->gudang.head;
        while (currAntrean != nullptr) {
            if (currAntrean->dataPaket->noResi == resi) {
                paketDitemukan = currAntrean->dataPaket;
                break;
            }
            currAntrean = currAntrean->next;
        }
        if (paketDitemukan != nullptr) break;
        currKota = currKota->nextVertex;
    }

    if (paketDitemukan == nullptr) {
        cout << "[Gagal] Paket dengan resi '" << resi << "' tidak ditemukan di gudang manapun!" << endl;
        return;
    }

    // Traversal Linked List Histori Paket
    cout << "\n=============================================" << endl;
    cout << "        HASIL TRACEBACK RESI: " << paketDitemukan->noResi << endl;
    cout << "=============================================" << endl;
    cout << "Kota Asal      : " << paketDitemukan->kotaAsal << endl;
    cout << "Tujuan Akhir   : " << paketDitemukan->kotaTujuan << endl;
    cout << "Log Perjalanan : " << endl;
    
    LogNode* currLog = paketDitemukan->headHistori;
    int nomor = 1;
    while (currLog != nullptr) {
        cout << "  " << nomor << ". " << currLog->catatan << endl;
        nomor++;
        currLog = currLog->next;
    }
    cout << "=============================================\n" << endl;
}

// ==========================================
// SECTION 7: MENU UTAMA UTAMA (CLI INTERACTIVE)
// ==========================================

int main() {
    inisialisasiPeta(); 
    int pilihan;
    string resi, asal, tujuan;

    do {
        cout << "=== MENU SIMULASI LOGISTIK IN-MEMORY ===" << endl;
        cout << "1. Lihat Peta Rute Distribusi (Graph)" << endl;
        cout << "2. Registrasi Paket Baru (Enqueue Asal)" << endl;
        cout << "3. Jalankan Pengiriman (Dispatch Paket)" << endl;
        cout << "4. Lacak Histori Resi (Traceback Linked List)" << endl;
        cout << "5. Keluar Program" << endl;
        cout << "Pilih menu (1-5): ";
        cin >> pilihan;

        switch (pilihan) {
            case 1:
                cetakPeta();
                break;
            case 2:
                cout << "Masukkan Nomor Resi : "; cin >> resi;
                cout << "Masukkan Kota Asal  : "; cin >> asal;
                cout << "Masukkan Kota Tujuan: "; cin >> tujuan;
                registrasiPaket(resi, asal, tujuan);
                break;
            case 3:
                cout << "Masukkan Kota Sekarang        : "; cin >> asal;
                cout << "Masukkan Kota Transit Berikut : "; cin >> tujuan;
                dispatchPaket(asal, tujuan);
                break;
            case 4:
                cout << "Masukkan Nomor Resi yang dicari: "; cin >> resi;
                lacakResi(resi);
                break;
            case 5:
                cout << "Terima kasih! Program selesai." << endl;
                break;
            default:
                cout << "Pilihan salah! Silakan coba lagi.\n" << endl;
        }
    } while (pilihan != 5);

    return 0;
}