#ifndef FITUR_GRAF_H
#define FITUR_GRAF_H

#include <iostream>
#include <vector>
#include <queue>
#include <string>
#include <limits>
#include "data_master.h"

using namespace std;

const int TARIF_PER_KM = 4000; // Tarif: Rp 4.000/km

// Tetangga titik u, diurutkan dari nomor terkecil (insertion sort)
inline vector<int> tetanggaTerurut(const vector<vector<Edge>>& graf, int u) {
    vector<int> hasil;
    for (const Edge& e : graf[u]) hasil.push_back(e.tujuan);

    for (int i = 1; i < (int)hasil.size(); i++) {
        int kunci = hasil[i];
        int j = i - 1;
        while (j >= 0 && hasil[j] > kunci) {
            hasil[j + 1] = hasil[j];
            j--;
        }
        hasil[j + 1] = kunci;
    }
    return hasil;
}

// Cetak urutan kunjungan: 0 -> 1 -> 2 ...
inline void cetakUrutan(const vector<int>& urutan) {
    for (int i = 0; i < (int)urutan.size(); i++) {
        if (i > 0) cout << " -> ";
        cout << urutan[i];
    }
    cout << "\n";
}

// Format Rupiah: 28000 -> "Rp 28.000"
inline string formatRupiahGraf(long long nilai) {
    string angka = to_string(nilai), hasil;
    int hitung = 0;
    for (int i = (int)angka.size() - 1; i >= 0; i--) {
        if (hitung > 0 && hitung % 3 == 0) hasil = "." + hasil;
        hasil = angka[i] + hasil;
        hitung++;
    }
    return "Rp " + hasil;
}

// FITUR 5: Simulasi Penelusuran Jaringan Cabang (Traversal Graf - BFS)
inline vector<int> bfs(const vector<vector<Edge>>& graf, int start) {
    int n = graf.size();
    vector<bool> dikunjungi(n, false);
    vector<int> urutan;
    queue<int> antrian;

    dikunjungi[start] = true;
    antrian.push(start);

    while (!antrian.empty()) {
        int u = antrian.front();
        antrian.pop();
        urutan.push_back(u);

        for (int v : tetanggaTerurut(graf, u)) {
            if (!dikunjungi[v]) {
                dikunjungi[v] = true; // Tandai saat masuk antrian
                antrian.push(v);
            }
        }
    }
    return urutan;
}

// FITUR 5: Simulasi Penelusuran Jaringan Cabang (Traversal Graf - DFS Rekursif)
inline void dfsRekursif(const vector<vector<Edge>>& graf, int u,
                        vector<bool>& dikunjungi, vector<int>& urutan) {
    dikunjungi[u] = true;
    urutan.push_back(u);

    for (int v : tetanggaTerurut(graf, u)) {
        if (!dikunjungi[v]) {
            dfsRekursif(graf, v, dikunjungi, urutan); // Masuk lebih dalam
        }
    }
}

inline vector<int> dfs(const vector<vector<Edge>>& graf, int start) {
    vector<bool> dikunjungi(graf.size(), false);
    vector<int> urutan;
    dfsRekursif(graf, start, dikunjungi, urutan);
    return urutan;
}

// FITUR 5: Menu Penelusuran Jaringan Cabang (BFS & DFS dari Titik 0)
inline void fiturPenelusuranJaringan() {
    vector<vector<Edge>> graf = buatGraf();

    cout << "\n=== SIMULASI PENELUSURAN JARINGAN CABANG ===\n";
    cout << "Titik awal: Gudang Pusat (Titik 0)\n\n";

    cout << "BFS (jangkauan terdekat) : ";
    cetakUrutan(bfs(graf, 0));

    cout << "DFS (jalur mendalam)     : ";
    cetakUrutan(dfs(graf, 0));
}

// FITUR 6: Hitung Rute Terpendek & Ongkos Kirim (Shortest Path - Dijkstra)
inline void dijkstra(const vector<vector<Edge>>& graf, int src,
                     vector<int>& jarak, vector<int>& parent) {
    int n = graf.size();
    const int INF = numeric_limits<int>::max();

    jarak.assign(n, INF);
    parent.assign(n, -1);
    vector<bool> sudahFinal(n, false);

    jarak[src] = 0;

    for (int langkah = 0; langkah < n; langkah++) {
        // Pilih titik belum final dengan jarak terkecil
        int u = -1;
        for (int i = 0; i < n; i++) {
            if (!sudahFinal[i] && jarak[i] != INF && (u == -1 || jarak[i] < jarak[u])) {
                u = i;
            }
        }
        if (u == -1) break; // Sisa titik tidak terjangkau
        sudahFinal[u] = true;

        // Relaksasi tetangga
        for (const Edge& e : graf[u]) {
            int v = e.tujuan;
            if (!sudahFinal[v] && jarak[u] + e.jarak < jarak[v]) {
                jarak[v] = jarak[u] + e.jarak;
                parent[v] = u;
            }
        }
    }
}

// Cetak jalur dengan menelusuri parent[] mundur
inline void cetakRute(const vector<int>& parent, int dest) {
    vector<int> jalur;
    for (int t = dest; t != -1; t = parent[t]) jalur.push_back(t);

    // Jalur masih terbalik, cetak dari belakang
    for (int i = (int)jalur.size() - 1; i >= 0; i--) {
        cout << jalur[i];
        if (i > 0) cout << " -> ";
    }
    cout << "\n";
}

// Input kota tujuan (validasi: angka 0-9)
inline bool bacaTujuan(int jumlahTitik, int& tujuan) {
    cout << "Masukkan kota tujuan (0-" << jumlahTitik - 1 << "): ";
    int masukan;
    bool ok = (bool)(cin >> masukan);
    cin.clear();
    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    if (!ok) {
        cout << "[!] Input harus berupa angka.\n";
        return false;
    }
    if (masukan < 0 || masukan >= jumlahTitik) {
        cout << "[!] Kota tujuan harus di antara 0 dan " << jumlahTitik - 1 << ".\n";
        return false;
    }
    tujuan = masukan;
    return true;
}

// FITUR 6: Menu Rute Terpendek & Ongkos Kirim (dari Titik 0)
inline void fiturOngkosKirim() {
    vector<vector<Edge>> graf = buatGraf();
    int n = graf.size();

    cout << "\n=== HITUNG RUTE TERPENDEK & ONGKOS KIRIM ===\n";
    cout << "Asal: Gudang Pusat (Titik 0) | Tarif: "
         << formatRupiahGraf(TARIF_PER_KM) << "/km\n";

    int tujuan;
    if (!bacaTujuan(n, tujuan)) return;

    if (tujuan == 0) {
        cout << "Tujuan adalah Gudang Pusat sendiri. Jarak 0 km, ongkos Rp 0.\n";
        return;
    }

    vector<int> jarak, parent;
    dijkstra(graf, 0, jarak, parent);

    if (parent[tujuan] == -1) {
        cout << "[!] Kota " << tujuan << " tidak terjangkau dari Gudang Pusat.\n";
        return;
    }

    long long ongkos = (long long)jarak[tujuan] * TARIF_PER_KM;

    cout << "\nRute terpendek : ";
    cetakRute(parent, tujuan);
    cout << "Total jarak    : " << jarak[tujuan] << " km\n";
    cout << "Total ongkos   : " << jarak[tujuan] << " km x "
         << formatRupiahGraf(TARIF_PER_KM) << " = " << formatRupiahGraf(ongkos) << "\n";
}

#endif
