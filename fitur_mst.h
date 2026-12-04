#ifndef FITUR_MST_H
#define FITUR_MST_H

#include <iostream>
#include <vector>
#include <queue>
#include "data_master.h"

using namespace std;

// FITUR 7: Perencanaan Jalur Distribusi Utama (Minimum Spanning Tree - Prim)
void hitungMST(const vector<vector<Edge>>& graf) {
    int n = graf.size();
    const int INF = 1e9;

    vector<int> key(n, INF);
    vector<int> parent(n, -1);
    vector<bool> inMST(n, false);

    // Min-heap: {bobot_jarak, titik}
    priority_queue<pair<int, int>, vector<pair<int, int>>, greater<pair<int, int>>> pq;

    key[0] = 0;
    pq.push({0, 0});

    while (!pq.empty()) {
        int u = pq.top().second;
        pq.pop();

        if (inMST[u]) continue;
        inMST[u] = true;

        for (const auto& edge : graf[u]) {
            int v = edge.tujuan;
            int w = edge.jarak;

            if (!inMST[v] && w < key[v]) {
                key[v] = w;
                parent[v] = u;
                pq.push({key[v], v});
            }
        }
    }

    int totalJarak = 0;
    cout << "\n=== PERENCANAAN JALUR DISTRIBUSI UTAMA (MST - PRIM) ===\n";
    cout << "Jalur koneksi minimum yang menghubungkan seluruh cabang (0 - 9):\n";

    for (int i = 1; i < n; i++) {
        cout << "- Cabang " << parent[i] << " <---> Cabang " << i
             << " | Jarak: " << key[i] << " km\n";
        totalJarak += key[i];
    }

    cout << "--------------------------------------------------------\n";
    cout << "Total Jarak Minimum      : " << totalJarak << " km\n";
    cout << "Estimasi Biaya Operasional: Rp " << totalJarak * 4000 << "\n";
}

#endif