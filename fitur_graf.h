#ifndef FITUR_GRAF_H
#define FITUR_GRAF_H

#include <iostream>
#include <vector>
#include <queue>
#include <string>
#include <limits>
#include "data_master.h"

using namespace std;

// =====================================================================
// FITUR 5 & 6: Penelusuran Jaringan Cabang & Rute Terpendek
// Graf diambil dari buatGraf() di data_master.h (tak berarah, berbobot km)
// =====================================================================

const int TARIF_PER_KM = 4000;   // Tarif ongkos kirim: Rp 4.000 per km

// ---------------------------------------------------------------------
// Fungsi bantu
// ---------------------------------------------------------------------

// Mengambil daftar tetangga titik u, diurutkan dari nomor titik terkecil.
// Tujuannya agar urutan BFS/DFS selalu sama dan mudah dicek manual.
// (Pakai insertion sort sederhana; graf asli tidak diubah.)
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

// Mencetak urutan kunjungan, contoh: 0 -> 1 -> 2 -> 3
inline void cetakUrutan(const vector<int>& urutan) {
    for (int i = 0; i < (int)urutan.size(); i++) {
        if (i > 0) cout << " -> ";
        cout << urutan[i];
    }
    cout << "\n";
}

// Format angka menjadi Rupiah dengan titik ribuan, contoh: 28000 -> "Rp 28.000"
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

// ---------------------------------------------------------------------
// FITUR 5a: BFS (Breadth-First Search) — memakai QUEUE
// Mengunjungi titik level demi level (jangkauan terdekat dulu).
// ---------------------------------------------------------------------
inline vector<int> bfs(const vector<vector<Edge>>& graf, int start) {
    int n = graf.size();
    vector<bool> dikunjungi(n, false);
    vector<int> urutan;
    queue<int> antrian;

    dikunjungi[start] = true;
    antrian.push(start);

    while (!antrian.empty()) {
        int u = antrian.front();     // ambil titik paling depan
        antrian.pop();
        urutan.push_back(u);

        // Masukkan semua tetangga yang belum dikunjungi ke antrian
        for (int v : tetanggaTerurut(graf, u)) {
            if (!dikunjungi[v]) {
                dikunjungi[v] = true;   // tandai saat masuk antrian agar tidak dobel
                antrian.push(v);
            }
        }
    }
    return urutan;
}

// ---------------------------------------------------------------------
// FITUR 5b: DFS (Depth-First Search) — memakai REKURSI
// Menelusuri satu jalur sedalam mungkin, lalu mundur (backtrack).
// ---------------------------------------------------------------------
inline void dfsRekursif(const vector<vector<Edge>>& graf, int u,
                        vector<bool>& dikunjungi, vector<int>& urutan) {
    dikunjungi[u] = true;
    urutan.push_back(u);

    for (int v : tetanggaTerurut(graf, u)) {
        if (!dikunjungi[v]) {
            dfsRekursif(graf, v, dikunjungi, urutan);   // masuk lebih dalam
        }
    }
}

inline vector<int> dfs(const vector<vector<Edge>>& graf, int start) {
    vector<bool> dikunjungi(graf.size(), false);
    vector<int> urutan;
    dfsRekursif(graf, start, dikunjungi, urutan);
    return urutan;
}

// Dipanggil dari menu main.cpp untuk Fitur 5
inline void fiturPenelusuranJaringan() {
    vector<vector<Edge>> graf = buatGraf();

    cout << "\n=== SIMULASI PENELUSURAN JARINGAN CABANG ===\n";
    cout << "Titik awal: Gudang Pusat (Titik 0)\n\n";

    cout << "BFS (jangkauan terdekat) : ";
    cetakUrutan(bfs(graf, 0));

    cout << "DFS (jalur mendalam)     : ";
    cetakUrutan(dfs(graf, 0));
}

// ---------------------------------------------------------------------
// FITUR 6: Rute Terpendek — Algoritma DIJKSTRA
// Versi sederhana O(V^2): tiap langkah pilih titik belum final
// dengan jarak terkecil, lalu perbarui (relaksasi) tetangganya.
// jarak[]  = jarak terpendek dari src ke tiap titik
// parent[] = titik sebelumnya pada rute terpendek (untuk rekonstruksi)
// ---------------------------------------------------------------------
inline void dijkstra(const vector<vector<Edge>>& graf, int src,
                     vector<int>& jarak, vector<int>& parent) {
    int n = graf.size();
    const int INF = numeric_limits<int>::max();

    jarak.assign(n, INF);
    parent.assign(n, -1);
    vector<bool> sudahFinal(n, false);   // true = jarak terpendeknya sudah pasti

    jarak[src] = 0;

    for (int langkah = 0; langkah < n; langkah++) {
        // 1. Cari titik belum final dengan jarak terkecil
        int u = -1;
        for (int i = 0; i < n; i++) {
            if (!sudahFinal[i] && jarak[i] != INF && (u == -1 || jarak[i] < jarak[u])) {
                u = i;
            }
        }
        if (u == -1) break;     // sisa titik tidak terjangkau
        sudahFinal[u] = true;

        // 2. Relaksasi: cek apakah lewat u lebih dekat ke tetangga v
        for (const Edge& e : graf[u]) {
            int v = e.tujuan;
            if (!sudahFinal[v] &&jarak[u] + e.jarak < jarak[v]) {
                jarak[v] = jarak[u] + e.jarak;
                parent[v] = u;
            }
        }
    }
}

// Mencetak jalur dari src ke dest dengan menelusuri parent[] mundur
inline void cetakRute(const vector<int>& parent, int dest) {
    vector<int> jalur;
    for (int t = dest; t != -1; t = parent[t]) jalur.push_back(t);

    // jalur masih terbalik (dest ... src), cetak dari belakang
    for (int i = (int)jalur.size() - 1; i >= 0; i--) {
        cout << jalur[i];
        if (i > 0) cout << " -> ";
    }
    cout << "\n";
}

// Membaca nomor kota tujuan dengan validasi (0-9, tidak boleh huruf)
inline bool bacaTujuan(int jumlahTitik, int& tujuan) {
    cout << "Masukkan kota tujuan (0-" << jumlahTitik - 1 << "): ";
    int masukan;
    bool ok = (bool)(cin >> masukan);
    cin.clear();                                            // pulihkan cin jika gagal
    cin.ignore(numeric_limits<streamsize>::max(), '\n');    // buang sisa baris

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

// Dipanggil dari menu main.cpp untuk Fitur 6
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
