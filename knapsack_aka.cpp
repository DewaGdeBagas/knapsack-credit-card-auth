/*
 * ============================================================================
 * TUGAS BESAR ANALISIS KOMPLEKSITAS ALGORITMA (AKA)
 * Semester Ganjil 2026/2027 - S1 Teknik Informatika, Telkom University
 * ============================================================================
 * Kelas        : IF-49-09 (Kode Dosen: YRM)
 * Topik No. 48 : 0/1 Knapsack (Perbankan & Transaksi)
 * Studi Kasus  : Seleksi Persetujuan Transaksi Kartu Kredit Nasabah
 *                (Credit Card Fraud Detection Dataset - Kaggle)
 * Anggota      : 1. Zhafran Atthaurrahman
 *                2. I Dewa Gde Bagas Danendra
 * ============================================================================
 * Cara Menjalankan di Code::Blocks:
 * 1. Buka file ini di Code::Blocks (File -> Open -> pilih knapsack_aka.cpp).
 * 2. Pastikan standar compiler minimal C++11/C++14/C++17 aktif
 *    (Settings -> Compiler -> centang -std=c++17 atau -std=c++11).
 * 3. Tekan F9 (Build and Run) untuk menjalankan aplikasi.
 * ============================================================================
 */

#include <iostream>
#include <vector>
#include <algorithm>
#include <chrono>
#include <iomanip>
#include <fstream>
#include <sstream>
#include <cmath>
#include <random>
#include <string>

using namespace std;

struct Transaksi {
    int id;
    int weight;      // Nominal transaksi (Amount)
    int value;       // Skor utilitas / kelayakan transaksi
    int isFraud;     // Class: 0 = Sah, 1 = Fraud
};

struct HasilBenchmark {
    int n;
    int capacity;
    int maxUtilityIter;
    int maxUtilityRek;
    double waktuIterMs;
    double waktuRekMs;
    bool rekursifDijalankan;
};

// Fungsi aktivasi sigmoid untuk pemodelan utilitas dari fitur PCA V1
double sigmoid(double x) {
    return 1.0 / (1.0 + exp(-x));
}

// ============================================================================
// 1. ALGORITMA ITERATIF: Dynamic Programming Bottom-Up -> O(n * W)
// ============================================================================
int knapsackIteratif(const vector<int>& weights, const vector<int>& values, int capacity) {
    int n = static_cast<int>(weights.size());
    vector<vector<int>> dp(n + 1, vector<int>(capacity + 1, 0));

    for (int i = 1; i <= n; ++i) {
        int currentWeight = weights[i - 1];
        int currentValue = values[i - 1];
        for (int w = 0; w <= capacity; ++w) {
            if (currentWeight <= w) {
                int includeVal = currentValue + dp[i - 1][w - currentWeight];
                int excludeVal = dp[i - 1][w];
                dp[i][w] = max(includeVal, excludeVal);
            } else {
                dp[i][w] = dp[i - 1][w];
            }
        }
    }

    return dp[n][capacity];
}

// ============================================================================
// 2. ALGORITMA REKURSIF: Brute-Force Top-Down -> O(2^n)
// ============================================================================
int knapsackRekursif(const vector<int>& weights, const vector<int>& values, int n, int capacity) {
    if (n == 0 || capacity <= 0) {
        return 0;
    }

    int currentWeight = weights[n - 1];
    int currentValue = values[n - 1];

    if (currentWeight > capacity) {
        return knapsackRekursif(weights, values, n - 1, capacity);
    }

    int excludeChoice = knapsackRekursif(weights, values, n - 1, capacity);
    int includeChoice = currentValue + knapsackRekursif(weights, values, n - 1, capacity - currentWeight);

    return max(excludeChoice, includeChoice);
}

// ============================================================================
// PEMUATAN DATASET (CSV Kaggle jika ada, atau Generator Data Transaksi Realistis)
// ============================================================================
vector<Transaksi> muatDatasetTransaksi(int jumlahDibutuhkan, bool& dariCSV) {
    vector<Transaksi> dataset;
    ifstream file("creditcard.csv");

    if (file.is_open()) {
        string line;
        getline(file, line); // Lewati header CSV
        int idx = 1;
        while (getline(file, line) && static_cast<int>(dataset.size()) < jumlahDibutuhkan) {
            stringstream ss(line);
            string cell;
            vector<string> row;
            while (getline(ss, cell, ',')) {
                row.push_back(cell);
            }
            // Struktur Kaggle: col 0 = Time, col 1 = V1, ..., col 29 = Amount, col 30 = Class
            if (row.size() >= 31) {
                try {
                    double v1 = stod(row[1]);
                    double amount = stod(row[29]);
                    string classStr = row[30];
                    // Bersihkan tanda kutip jika ada ("0" atau "1")
                    classStr.erase(remove(classStr.begin(), classStr.end(), '"'), classStr.end());
                    int cls = stoi(classStr);

                    int w = max(1, static_cast<int>(round(amount)));
                    int val = (cls == 0) ? (static_cast<int>(floor(amount * (1.0 + sigmoid(v1)))) + 1) : 0;

                    dataset.push_back({idx++, w, val, cls});
                } catch (...) {
                    continue;
                }
            }
        }
        file.close();
        if (static_cast<int>(dataset.size()) >= jumlahDibutuhkan) {
            dariCSV = true;
            return dataset;
        }
    }

    // Fallback: Generator data transaksi kartu kredit sesuai distribusi dataset Kaggle
    dariCSV = false;
    dataset.clear();
    mt19937 rng(48); // Seed deterministik untuk konsistensi pengujian
    uniform_int_distribution<int> distAmount(10, 120);
    uniform_real_distribution<double> distV1(-2.5, 2.5);
    uniform_int_distribution<int> distFraud(1, 100);

    for (int i = 1; i <= jumlahDibutuhkan; ++i) {
        int amount = distAmount(rng);
        double v1 = distV1(rng);
        int isFraud = (distFraud(rng) <= 3) ? 1 : 0; // ~3% simulasi fraud
        int val = (isFraud == 0) ? (static_cast<int>(floor(amount * (1.0 + sigmoid(v1)))) + 1) : 0;
        dataset.push_back({i, amount, val, isFraud});
    }
    return dataset;
}

int hitungKapasitasLimit(const vector<int>& weights) {
    long long totalWeight = 0;
    for (int w : weights) {
        totalWeight += w;
    }
    int cap = static_cast<int>(floor(0.4 * totalWeight));
    return max(10, cap);
}

// ============================================================================
// FITUR 4: TABEL PERBANDINGAN RUNNING TIME
// ============================================================================
void tampilkanTabelHasil(const vector<HasilBenchmark>& daftarHasil) {
    cout << "\n==============================================================================================\n";
    cout << "                    TABEL PERBANDINGAN RUNNING TIME (0/1 KNAPSACK)                            \n";
    cout << "==============================================================================================\n";
    cout << left
         << setw(8)  << "n"
         << setw(12) << "Limit (W)"
         << setw(16) << "Utilitas Max"
         << setw(18) << "Iteratif (ms)"
         << setw(18) << "Rekursif (ms)"
         << setw(20) << "Status / Rasio" << "\n";
    cout << "----------------------------------------------------------------------------------------------\n";

    for (const auto& h : daftarHasil) {
        cout << left
             << setw(8)  << h.n
             << setw(12) << h.capacity
             << setw(16) << h.maxUtilityIter
             << setw(18) << fixed << setprecision(4) << h.waktuIterMs;

        if (h.rekursifDijalankan) {
            double rasio = (h.waktuIterMs > 0.0) ? (h.waktuRekMs / h.waktuIterMs) : 0.0;
            ostringstream rasioStr;
            rasioStr << fixed << setprecision(2) << rasio << "x lebih lambat";
            cout << setw(18) << fixed << setprecision(4) << h.waktuRekMs
                 << setw(20) << rasioStr.str() << "\n";
        } else {
            cout << setw(18) << "TLE (Dilewati)"
                 << setw(20) << "O(2^n) Terlalu Besar" << "\n";
        }
    }
    cout << "==============================================================================================\n";
}

// ============================================================================
// FITUR 5: VISUALISASI GRAFIK RUNNING TIME (ASCII CHART DI CONSOLE)
// ============================================================================
void tampilkanGrafikRunningTime(const vector<HasilBenchmark>& daftarHasil) {
    if (daftarHasil.empty()) {
        cout << "\n[!] Belum ada data pengujian untuk divisualisasikan.\n";
        return;
    }

    double maxWaktu = 0.0;
    for (const auto& h : daftarHasil) {
        maxWaktu = max(maxWaktu, h.waktuIterMs);
        if (h.rekursifDijalankan) {
            maxWaktu = max(maxWaktu, h.waktuRekMs);
        }
    }
    if (maxWaktu <= 0.0) maxWaktu = 1.0;

    const int maxBarWidth = 45;

    cout << "\n==============================================================================================\n";
    cout << "                 VISUALISASI GRAFIK PERBANDINGAN RUNNING TIME (ms)                            \n";
    cout << "  Keterangan: [#] Iteratif O(n*W)   |   [*] Rekursif O(2^n)                                   \n";
    cout << "==============================================================================================\n";

    for (const auto& h : daftarHasil) {
        int lenIter = static_cast<int>(round((h.waktuIterMs / maxWaktu) * maxBarWidth));
        if (h.waktuIterMs > 0 && lenIter == 0) lenIter = 1;

        cout << "n = " << setw(5) << left << h.n << " | Iter : "
             << string(lenIter, '#') << " (" << fixed << setprecision(4) << h.waktuIterMs << " ms)\n";

        if (h.rekursifDijalankan) {
            int lenRek = static_cast<int>(round((h.waktuRekMs / maxWaktu) * maxBarWidth));
            if (h.waktuRekMs > 0 && lenRek == 0) lenRek = 1;
            cout << "          | Rekr : "
                 << string(lenRek, '*') << " (" << fixed << setprecision(4) << h.waktuRekMs << " ms)\n";
        } else {
            cout << "          | Rekr : [>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>] TLE (> batas aman)\n";
        }
        cout << "----------+-----------------------------------------------------------------------------------\n";
    }
}

// ============================================================================
// FUNGSI BANTU EKSEKUSI SATU UKURAN INPUT N
// ============================================================================
HasilBenchmark jalankanSkenario(int n, int modePilihan, bool izinkanRekursifBesar) {
    bool dariCSV = false;
    vector<Transaksi> data = muatDatasetTransaksi(n, dariCSV);

    vector<int> weights, values;
    for (int i = 0; i < n; ++i) {
        weights.push_back(data[i].weight);
        values.push_back(data[i].value);
    }

    int capacity = hitungKapasitasLimit(weights);

    HasilBenchmark hasil;
    hasil.n = n;
    hasil.capacity = capacity;
    hasil.maxUtilityIter = 0;
    hasil.maxUtilityRek = 0;
    hasil.waktuIterMs = 0.0;
    hasil.waktuRekMs = 0.0;
    hasil.rekursifDijalankan = false;

    // Eksekusi Iteratif (Mode 1 atau Mode 3)
    if (modePilihan == 1 || modePilihan == 3) {
        auto startIter = chrono::high_resolution_clock::now();
        hasil.maxUtilityIter = knapsackIteratif(weights, values, capacity);
        auto endIter = chrono::high_resolution_clock::now();
        chrono::duration<double, milli> durasiIter = endIter - startIter;
        hasil.waktuIterMs = durasiIter.count();
    }

    // Eksekusi Rekursif (Mode 2 atau Mode 3)
    if (modePilihan == 2 || modePilihan == 3) {
        if (n <= 30 || izinkanRekursifBesar) {
            auto startRek = chrono::high_resolution_clock::now();
            hasil.maxUtilityRek = knapsackRekursif(weights, values, n, capacity);
            auto endRek = chrono::high_resolution_clock::now();
            chrono::duration<double, milli> durasiRek = endRek - startRek;
            hasil.waktuRekMs = durasiRek.count();
            hasil.rekursifDijalankan = true;
            if (modePilihan == 2) {
                hasil.maxUtilityIter = hasil.maxUtilityRek;
            }
        }
    }

    return hasil;
}

// ============================================================================
// FITUR 1: ANTARMUKA UTAMA (MAIN MENU)
// ============================================================================
int main() {
    vector<HasilBenchmark> riwayatPengujian;
    int pilihanMenu = 0;

    // Cek ketersediaan file CSV di awal
    bool cekCSV = false;
    muatDatasetTransaksi(5, cekCSV);

    do {
        cout << "\n====================================================================\n";
        cout << "   APLIKASI ANALISIS KOMPLEKSITAS ALGORITMA - 0/1 KNAPSACK          \n";
        cout << "   Studi Kasus: Seleksi Persetujuan Transaksi Kartu Kredit          \n";
        cout << "   Sumber Data: " << (cekCSV ? "creditcard.csv (Kaggle Terdeteksi)" : "Simulasi Distribusi Dataset Kaggle") << "\n";
        cout << "====================================================================\n";
        cout << "  1. Uji Algoritma Iteratif (Dynamic Programming) - Input Manual    \n";
        cout << "  2. Uji Algoritma Rekursif (Brute-Force)         - Input Manual    \n";
        cout << "  3. Bandingkan Iteratif vs Rekursif              - Input Manual    \n";
        cout << "  4. Jalankan Benchmark Otomatis (Variasi Ukuran n: 5 s.d. 1000)    \n";
        cout << "  5. Tampilkan Tabel Perbandingan Running Time                      \n";
        cout << "  6. Tampilkan Visualisasi Grafik Running Time                      \n";
        cout << "  7. Reset Riwayat Pengujian                                        \n";
        cout << "  0. Keluar                                                         \n";
        cout << "====================================================================\n";
        cout << "Pilih menu [0-7]: ";

        if (!(cin >> pilihanMenu)) {
            cin.clear();
            cin.ignore(10000, '\n');
            cout << "[!] Input tidak valid. Masukkan angka 0-7.\n";
            continue;
        }

        if (pilihanMenu >= 1 && pilihanMenu <= 3) {
            int n;
            cout << "Masukkan ukuran input jumlah transaksi (n): ";
            cin >> n;

            if (n <= 0) {
                cout << "[!] Ukuran n harus lebih besar dari 0.\n";
                continue;
            }

            bool paksaRekursif = false;
            if ((pilihanMenu == 2 || pilihanMenu == 3) && n > 30) {
                char konfirm;
                cout << "[PERINGATAN] n = " << n << " pada algoritma rekursif O(2^n) akan memakan waktu sangat lama!\n";
                cout << "Tetap jalankan rekursif? (y/n): ";
                cin >> konfirm;
                paksaRekursif = (konfirm == 'y' || konfirm == 'Y');
            }

            cout << "\nMemproses n = " << n << "...\n";
            HasilBenchmark h = jalankanSkenario(n, pilihanMenu, paksaRekursif);
            riwayatPengujian.push_back(h);

            cout << "Selesai! Kapasitas Limit W = " << h.capacity
                 << " | Nilai Utilitas Maksimal = " << h.maxUtilityIter << "\n";
            if (pilihanMenu == 1 || pilihanMenu == 3) {
                cout << "-> Waktu Iteratif : " << fixed << setprecision(4) << h.waktuIterMs << " ms\n";
            }
            if (h.rekursifDijalankan) {
                cout << "-> Waktu Rekursif : " << fixed << setprecision(4) << h.waktuRekMs << " ms\n";
            }

        } else if (pilihanMenu == 4) {
            vector<int> daftarN = {5, 10, 15, 20, 25, 30, 100, 500, 1000};
            cout << "\nMenjalankan benchmark otomatis untuk n = {5, 10, 15, 20, 25, 30, 100, 500, 1000}...\n";
            cout << "(Catatan: Rekursif otomatis dilewati pada n > 30 untuk mencegah Time Limit Exceeded)\n";

            riwayatPengujian.clear();
            for (int n : daftarN) {
                HasilBenchmark h = jalankanSkenario(n, 3, false);
                riwayatPengujian.push_back(h);
            }

            tampilkanTabelHasil(riwayatPengujian);
            tampilkanGrafikRunningTime(riwayatPengujian);

        } else if (pilihanMenu == 5) {
            if (riwayatPengujian.empty()) {
                cout << "\n[!] Riwayat pengujian masih kosong. Jalankan menu 1-4 terlebih dahulu.\n";
            } else {
                tampilkanTabelHasil(riwayatPengujian);
            }

        } else if (pilihanMenu == 6) {
            tampilkanGrafikRunningTime(riwayatPengujian);

        } else if (pilihanMenu == 7) {
            riwayatPengujian.clear();
            cout << "\n[v] Riwayat pengujian berhasil dikosongkan.\n";

        } else if (pilihanMenu == 0) {
            cout << "\nTerima kasih! Program selesai.\n";
        } else {
            cout << "\n[!] Pilihan menu tidak tersedia.\n";
        }

    } while (pilihanMenu != 0);

    return 0;
}
