#ifndef FITUR_SORT_SEARCH_H
#define FITUR_SORT_SEARCH_H

#include <iostream>
#include <vector>
#include <string>
#include <algorithm>

using namespace std;

struct Paket {
    int id;
    string nama;
    string kategori;
    int biaya;
};

void tampilkanPaket(vector<Paket> data) {
    if (data.empty()) {
        cout << "Data paket tidak ditemukan.\n";
        return;
    }
    cout << "\nID  | Nama Barang | Kategori | Biaya\n";
    cout << "-----------------------------------------\n";
    for (int i = 0; i < data.size(); i++) {
        cout << data[i].id << " | "
             << data[i].nama << " | "
             << data[i].kategori << " | Rp "
             << data[i].biaya << "\n";
    }
}

void sortPaket(vector<Paket>& data, int mode) {
    int n = data.size();
    for (int i = 0; i < n - 1; i++) {
        for (int j = 0; j < n - i - 1; j++) {
            bool tukar = false;

            if (mode == 1 && data[j].kategori > data[j + 1].kategori) {
                tukar = true;
            } else if (mode == 2 && data[j].biaya > data[j + 1].biaya) {
                tukar = true;
            } else if (mode == 3 && data[j].biaya < data[j + 1].biaya) {
                tukar = true;
            }

            if (tukar) {
                swap(data[j], data[j + 1]);
            }
        }
    }
}

void menuSorting(vector<Paket> data) {
    int pilih;
    cout << "\n--- URUTKAN PAKET ---\n";
    cout << "1. Berdasarkan Kategori (A-Z)\n";
    cout << "2. Berdasarkan Biaya (Termurah -> Termahal)\n";
    cout << "3. Berdasarkan Biaya (Termahal -> Termurah)\n";
    cout << "Pilih: ";
    cin >> pilih;

    if (pilih >= 1 && pilih <= 3) {
        sortPaket(data, pilih);
        tampilkanPaket(data);
    }
}

void cariNama(vector<Paket> data, string keyword) {
    vector<Paket> hasil;
    for (int i = 0; i < data.size(); i++) {
        if (data[i].nama.find(keyword) != string::npos) {
            hasil.push_back(data[i]);
        }
    }
    tampilkanPaket(hasil);
}

void cariKategori(vector<Paket> data, string kategori) {
    vector<Paket> hasil;
    for (int i = 0; i < data.size(); i++) {
        if (data[i].kategori == kategori) {
            hasil.push_back(data[i]);
        }
    }
    tampilkanPaket(hasil);
}

void cariRentangBiaya(vector<Paket> data, int minBiaya, int maxBiaya) {
    sortPaket(data, 2);
    int kiri = 0, kanan = data.size() - 1;
    int awal = data.size();

    while (kiri <= kanan) {
        int tengah = (kiri + kanan) / 2;
        if (data[tengah].biaya >= minBiaya) {
            awal = tengah;
            kanan = tengah - 1;
        } else {
            kiri = tengah + 1;
        }
    }

    vector<Paket> hasil;
    for (int i = awal; i < data.size() && data[i].biaya <= maxBiaya; i++) {
        hasil.push_back(data[i]);
    }
    tampilkanPaket(hasil);
}

void menuSearching(vector<Paket> data) {
    int pilih;
    cout << "\n--- CARI PAKET ---\n";
    cout << "1. Cari Nama Barang (Linear Search)\n";
    cout << "2. Cari Kategori (Linear Search)\n";
    cout << "3. Cari Rentang Biaya (Binary Search)\n";
    cout << "Pilih: ";
    cin >> pilih;
    cin.ignore();

    if (pilih == 1) {
        string nama;
        cout << "Masukkan kata kunci nama: ";
        getline(cin, nama);
        cariNama(data, nama);
    } else if (pilih == 2) {
        string kat;
        cout << "Masukkan kategori: ";
        getline(cin, kat);
        cariKategori(data, kat);
    } else if (pilih == 3) {
        int minB, maxB;
        cout << "Biaya minimum : ";
        cin >> minB;
        cout << "Biaya maksimum: ";
        cin >> maxB;
        cariRentangBiaya(data, minB, maxB);
    }
}

#endif