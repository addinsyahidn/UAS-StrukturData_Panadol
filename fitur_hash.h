#ifndef FITUR_HASH_H
#define FITUR_HASH_H

#include <iostream>
#include <iomanip>
#include <string>
#include <vector>
#include <list>
#include <cctype>
#include <cstdlib>
#include <limits>
#include "data_master.h"
using namespace std;

inline string rupiah(long long n) {
    string s = to_string(n), hasil;
    for (int i = s.size() - 1, c = 0; i >= 0; i--, c++) {
        if (c > 0 && c % 3 == 0) hasil = "." + hasil;
        hasil = s[i] + hasil;
    }
    return "Rp " + hasil;
}

inline bool bacaInt(const string& prompt, int& n) {
    int temp;
    cout << prompt;
    bool ok = (bool)(cin >> temp);
    if (ok) n = temp;
    cin.clear();
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    return ok;
}

inline string garis() { return string(62, '-') + "\n"; }

inline void cetakHeader() {
    cout << left << setw(6) << "ID" << setw(28) << "Nama Barang"
         << setw(14) << "Kategori" << "Biaya Dasar\n" << garis();
}

inline void cetakPaket(const Paket& p) {
    cout << left << setw(6) << p.id << setw(28) << p.nama
         << setw(14) << p.kategori << rupiah(p.biaya) << "\n";
}

// FITUR 2: Hash Table Paket (separate chaining)
class HashPaket {
    static const int M = 13;
    list<Paket> tabel[M];

    int idx(int id) const { return abs(id) % M; }

public:
    void insert(const Paket& p) {
        for (Paket& x : tabel[idx(p.id)])
            if (x.id == p.id) { x = p; return; }
        tabel[idx(p.id)].push_front(p);
    }

    bool search(int id, Paket& hasil) const {
        for (const Paket& x : tabel[idx(id)])
            if (x.id == id) { hasil = x; return true; }
        return false;
    }

    void tampilkanBucket() const {
        cout << "\n  ISI HASH TABLE PAKET (M = " << M << ")  \n";
        for (int i = 0; i < M; i++) {
            cout << "Bucket [" << setw(2) << i << "] : ";
            if (tabel[i].empty()) cout << "NULL";
            for (auto it = tabel[i].begin(); it != tabel[i].end(); ++it)
                cout << (it == tabel[i].begin() ? "" : " -> ")
                     << "[" << it->id << ": " << it->nama << "]";
            cout << "\n";
        }
    }
};

inline HashPaket& getHashPaket() {
    static HashPaket ht;
    static bool dimuat = false;
    if (!dimuat) {
        for (const Paket& p : daftarPaket) ht.insert(p);
        dimuat = true;
    }
    return ht;
}

inline void fiturCariPaketHash() {
    HashPaket& ht = getHashPaket();
    int pilih = -1, id;
    Paket p;

    do {
        cout << "\n CARI PAKET (HASH TABLE) \n1. Cari paket berdasarkan ID\n"
             << "2. Lihat isi bucket\n0. Kembali\n";
        if (!bacaInt("Pilih (0-2): ", pilih)) { cout << "[!] Input harus angka.\n"; continue; }

        if (pilih == 1) {
            if (!bacaInt("Masukkan ID paket (101-120): ", id)) cout << "[!] ID harus angka.\n";
            else if (ht.search(id, p)) {
                cout << "\n--- Detail Paket ---\n";
                cetakHeader();
                cetakPaket(p);
            } else cout << "[!] Paket ID " << id << " tidak ditemukan.\n";
        } else if (pilih == 2) ht.tampilkanBucket();
        else if (pilih != 0) cout << "[!] Pilihan tidak valid.\n";
    } while (pilih != 0);
}

// FITUR 4: Manifest (array) dan Riwayat Transaksi (hash table) 
struct Transaksi {
    string id, kurir, tujuan, status;
    vector<Paket> barang;
    long long total = 0;
};

class HashTransaksi {
    static const int M = 19;
    list<Transaksi> tabel[M];
    vector<string> urutan;  

    static string upper(string s) {
        for (char& c : s) c = toupper((unsigned char)c);
        return s;
    }
    int hash(const string& k) const {
        unsigned long h = 0;
        for (char c : k) h = (h * 31 + c) % M;
        return h;
    }

public:
    void insert(const Transaksi& t) {
        tabel[hash(upper(t.id))].push_front(t);
        urutan.push_back(t.id);
    }

    bool search(const string& id, Transaksi& hasil) const {
        string k = upper(id);
        for (const Transaksi& t : tabel[hash(k)])
            if (upper(t.id) == k) { hasil = t; return true; }
        return false;
    }

    bool kosong() const { return urutan.empty(); }

    void tampilkanSemua() const {
        cout << "\n RIWAYAT TRANSAKSI \n" << left << setw(12) << "ID" << setw(18) << "Kurir"
             << setw(18) << "Tujuan" << setw(8) << "Item" << setw(15) << "Total" << "Status\n";
        Transaksi t;
        for (const string& id : urutan) {
            search(id, t);
            cout << setw(12) << t.id << setw(18) << t.kurir.substr(0, 16)
                 << setw(18) << t.tujuan.substr(0, 16) << setw(8) << t.barang.size()
                 << setw(15) << rupiah(t.total) << t.status << "\n";
        }
    }
};

inline void tampilkanTransaksi(const Transaksi& t) {
    cout << "\n DETAIL TRANSAKSI " << t.id << " \nKurir  : " << t.kurir
         << "\nTujuan : " << t.tujuan << "\nStatus : " << t.status
         << "\nJumlah : " << t.barang.size() << " paket\n";
    cetakHeader();
    for (const Paket& p : t.barang) cetakPaket(p);
    cout << garis() << "TOTAL BIAYA : " << rupiah(t.total) << "\n";
}

class ManajemenPengiriman {
    static const int MAX = 50;
    Paket manifest[MAX];
    int jumlah = 0, nomorTrx = 1001;
    HashTransaksi riwayat;

    int cariIndex(int id) const {
        for (int i = 0; i < jumlah; i++)
            if (manifest[i].id == id) return i;
        return -1;
    }

public:
    int getJumlah() const { return jumlah; }
    bool riwayatKosong() const { return riwayat.kosong(); }

    void tampilkanGudang() const {
        cout << "\n DAFTAR PAKET DI GUDANG \n";
        cetakHeader();
        for (const Paket& p : daftarPaket) cetakPaket(p);
    }

    void tampilkanManifest() const {
        cout << "\n DAFTAR PAKET DI MANIFEST \n";
        if (jumlah == 0) { cout << "[i] Manifest masih kosong.\n"; return; }
        long long total = 0;
        cetakHeader();
        for (int i = 0; i < jumlah; i++) {
            cetakPaket(manifest[i]);
            total += manifest[i].biaya;
        }
        cout << garis() << "Muatan: " << jumlah << "/" << MAX << " paket | Total: " << rupiah(total) << "\n";
    }

    void tambah(int id, const HashPaket& ht) {
        Paket p;
        if (jumlah >= MAX) cout << "[!] Manifest penuh.\n";
        else if (cariIndex(id) != -1) cout << "[!] Paket ID " << id << " sudah ada di manifest.\n";
        else if (!ht.search(id, p)) cout << "[!] Paket ID " << id << " tidak ditemukan.\n";
        else {
            manifest[jumlah++] = p;
            cout << "[OK] " << p.nama << " masuk ke manifest.\n";
        }
    }

    void hapus(int id) {
        int idx = cariIndex(id);
        if (idx == -1) { cout << "[!] Paket ID " << id << " tidak ada di manifest.\n"; return; }
        cout << "[OK] " << manifest[idx].nama << " dihapus dari manifest.\n";
        for (int i = idx; i < jumlah - 1; i++) manifest[i] = manifest[i + 1];
        jumlah--;
    }

    void proses(const string& kurir, const string& tujuan) {
        Transaksi t;
        t.id = "TRX-" + to_string(nomorTrx++);
        t.kurir = kurir.empty() ? "Kurir FastTrack" : kurir;
        t.tujuan = tujuan.empty() ? "Cabang Tujuan" : tujuan;
        t.status = "Dikirim";
        for (int i = 0; i < jumlah; i++) {
            t.barang.push_back(manifest[i]);
            t.total += manifest[i].biaya;
        }
        riwayat.insert(t);
        jumlah = 0;
        cout << "\n[OK] Pengiriman diproses dan disimpan ke riwayat.\n";
        tampilkanTransaksi(t);
    }

    void cari(const string& id) const {
        Transaksi t;
        if (riwayat.search(id, t)) tampilkanTransaksi(t);
        else cout << "[!] Transaksi '" << id << "' tidak ditemukan.\n";
    }

    void tampilkanRiwayat() const { riwayat.tampilkanSemua(); }
};

// satu objek dipakai bersama supaya data tidak hilang saat keluar menu
inline ManajemenPengiriman& getManajemen() {
    static ManajemenPengiriman mp;
    return mp;
}

inline void fiturManajemenPengiriman() {
    HashPaket& ht = getHashPaket();
    ManajemenPengiriman& mp = getManajemen();
    int pilih = -1, id;
    string kurir, tujuan, idTrx;

    do {
        cout << "\n  MANAJEMEN PENGIRIMAN & RIWAYAT  \nMuatan saat ini: " << mp.getJumlah()
             << " paket\n1. Lihat daftar paket gudang\n2. Tambah paket ke manifest\n"
             << "3. Hapus paket dari manifest\n4. Lihat manifest\n5. Proses pengiriman\n"
             << "6. Cari riwayat transaksi (ID)\n7. Lihat semua riwayat\n0. Kembali\n";
        if (!bacaInt("Pilih (0-7): ", pilih)) { cout << "[!] Input harus angka.\n"; continue; }

        switch (pilih) {
            case 1: mp.tampilkanGudang(); break;
            case 2:
                if (bacaInt("ID paket yang dimuat (101-120): ", id)) mp.tambah(id, ht);
                else cout << "[!] ID harus angka.\n";
                break;
            case 3:
                mp.tampilkanManifest();
                if (mp.getJumlah() > 0) {
                    if (bacaInt("ID paket yang dihapus: ", id)) mp.hapus(id);
                    else cout << "[!] ID harus angka.\n";
                }
                break;
            case 4: mp.tampilkanManifest(); break;
            case 5:
                if (mp.getJumlah() == 0) { cout << "[!] Manifest masih kosong. Tambahkan paket dulu.\n"; break; }
                mp.tampilkanManifest();
                cout << "Nama kurir  : ";
                getline(cin, kurir);
                cout << "Kota tujuan : ";
                getline(cin, tujuan);
                mp.proses(kurir, tujuan);
                break;
            case 6:
                if (mp.riwayatKosong()) { cout << "[i] Belum ada transaksi.\n"; break; }
                cout << "ID transaksi (contoh: TRX-1001): ";
                getline(cin, idTrx);
                mp.cari(idTrx);
                break;
            case 7:
                if (mp.riwayatKosong()) cout << "[i] Belum ada riwayat transaksi.\n";
                else mp.tampilkanRiwayat();
                break;
            case 0: break;
            default: cout << "[!] Pilihan tidak valid.\n";
        }
    } while (pilih != 0);
}

#endif