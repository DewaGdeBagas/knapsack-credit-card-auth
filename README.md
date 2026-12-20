# Seleksi Persetujuan Transaksi Kartu Kredit — 0/1 Knapsack (C++17)

Aplikasi benchmark berbasis C++17 untuk membandingkan efisiensi algoritma **iteratif** (*Dynamic Programming*) dan **rekursif** (*Brute-Force*) dalam menyelesaikan persoalan **0/1 Knapsack** pada studi kasus seleksi persetujuan transaksi kartu kredit dalam batas limit nasabah.

Repository ini dibuat untuk memenuhi Tugas Besar mata kuliah **Analisis Kompleksitas Algoritma (AKA)** Semester Ganjil 2026/2027, Program Studi S1 Teknik Informatika, Telkom University.

## Identitas Kelompok

| Keterangan | Detail |
| :--- | :--- |
| **Mata Kuliah** | Analisis Kompleksitas Algoritma (Semester Ganjil 2026/2027) |
| **Kelas / Kode Dosen** | IF-49-09 / YRM |
| **Topik Masalah** | No. 48 — 0/1 Knapsack (Perbankan & Transaksi) |
| **Anggota 1** | Zhafran Atthaurrahman |
| **Anggota 2** | I Dewa Gde Bagas Danendra (103012500351) |

## Deskripsi Studi Kasus & Pemodelan

Permasalahan dimodelkan sebagai **0/1 Knapsack** dengan aturan keputusan biner (setiap transaksi disetujui penuh atau ditolak, tidak dapat dipecah sebagian):

- **Bobot (`weight`)**: nominal transaksi (`Amount`), dibulatkan minimal `1` (`max(1, round(amount))`).
- **Nilai / Utilitas (`value`)**:
  - Jika transaksi sah (`Class = 0`): `floor(amount × (1 + sigmoid(V1))) + 1`, dengan `sigmoid(x) = 1 / (1 + e⁻ˣ)`.
  - Jika transaksi terindikasi *fraud* (`Class = 1`): `0`.
- **Kapasitas (`capacity` / `W`)**: batas limit kredit yang dihitung secara proporsional terhadap total bobot subset yang diuji (`max(10, floor(0.4 × Σ weight))`).

## Perbandingan Algoritma & Kompleksitas

| Pendekatan | Fungsi di Kode | Kompleksitas Waktu | Kompleksitas Ruang | Keterangan |
| :--- | :--- | :--- | :--- | :--- |
| **Iteratif** (*Dynamic Programming* bottom-up) | `knapsackIteratif` | `O(n · W)` | `O(n · W)` | Menggunakan tabel 2D `dp[n+1][capacity+1]` (*pseudo-polynomial*) |
| **Rekursif** (*Brute-Force* top-down) | `knapsackRekursif` | `O(2ⁿ)` | `O(n)` | Tanpa *memoization*; ruang berasal dari kedalaman *call stack* |

## Fitur Aplikasi

Program menyediakan antarmuka menu interaktif berbasis *console* yang mencakup 5 kebutuhan aplikasi utama tugas besar:

1. **Uji Algoritma Iteratif (Dynamic Programming)** — input ukuran `n` manual.
2. **Uji Algoritma Rekursif (Brute-Force)** — input ukuran `n` manual (dengan peringatan konfirmasi jika `n > 30`).
3. **Bandingkan Iteratif vs Rekursif** — input ukuran `n` manual.
4. **Jalankan Benchmark Otomatis** — menguji variasi `n = {5, 10, 15, 20, 25, 30, 100, 500, 1000}` (mode rekursif otomatis dilewati untuk `n > 30` guna mencegah *Time Limit Exceeded*).
5. **Tampilkan Tabel Perbandingan Running Time** — menampilkan `n`, limit `W`, utilitas maksimal, waktu eksekusi iteratif & rekursif (ms), serta rasio perbandingan.
6. **Tampilkan Visualisasi Grafik Running Time** — grafik batang berbasis karakter (`#` untuk Iteratif, `*` untuk Rekursif).
7. **Reset Riwayat Pengujian**.
0. **Keluar**.

## Dataset

Program mengacu pada **[Credit Card Fraud Detection Dataset (Kaggle)](https://www.kaggle.com/datasets/mlg-ulb/creditcardfraud)** yang memiliki 284.807 transaksi dan 31 kolom (`Time`, `V1`–`V28`, `Amount`, `Class`).

- **Mode CSV otomatis**: letakkan file `creditcard.csv` di folder yang sama dengan `knapsack_aka.cpp`. Program otomatis melewati baris header dan membaca kolom `V1` (indeks 1), `Amount` (indeks 29), serta `Class` (indeks 30, otomatis membersihkan tanda kutip).
- **Mode simulasi (*fallback*)**: jika `creditcard.csv` tidak ditemukan, program tetap berjalan menggunakan generator data deterministik (`mt19937` dengan seed `48`, rentang `Amount` 10–120, `V1` -2.5 s.d. 2.5, dan simulasi *fraud* ~3%).

> Catatan: File `creditcard.csv` tidak disertakan di repository dan sebaiknya diabaikan melalui `.gitignore` karena ukuran filenya besar.

## Cara Menjalankan

### Prasyarat
- Compiler C++ yang mendukung minimal **C++11** (disarankan **C++17**), misalnya GCC / MinGW-w64 (`g++`).

### 1. Clone Repository

```bash
git clone [https://github.com/DewaGdeBagas/knapsack-credit-card-auth.git](https://github.com/DewaGdeBagas/knapsack-credit-card-auth.git)
cd knapsack-credit-card-auth
```

### 2. Compile & Jalankan via Terminal

```bash
g++ -std=c++17 -O2 knapsack_aka.cpp -o knapsack_aka
```

- **Windows (PowerShell / CMD):**
  ```powershell
  .\knapsack_aka.exe
  ```
- **Linux / macOS / Git Bash:**
  ```bash
  ./knapsack_aka
  ```

### 3. Menjalankan via Code::Blocks

1. Buka Code::Blocks, pilih **File → Open...**, lalu pilih `knapsack_aka.cpp`.
2. Pastikan standar C++ aktif di **Settings → Compiler...** (centang `-std=c++17` atau `-std=c++11`).
3. Tekan **F9** (*Build and Run*).

## Contoh Hasil Benchmark (Menu 4)

Contoh keluaran program saat dikompilasi dengan `g++ -std=c++17 -O2` menggunakan mode generator data deterministik bawaan (hasil aktual dapat berbeda tergantung spesifikasi perangkat dan penggunaan `creditcard.csv`):

| `n` | Limit (`W`) | Utilitas Max | Iteratif (ms) | Rekursif (ms) | Rasio (`Rekursif / Iteratif`) / Status |
| ---: | ---: | ---: | ---: | ---: | :--- |
| 5 | 129 | 172 | 0.0119 | 0.0004 | 0.03x |
| 10 | 217 | 334 | 0.0188 | 0.0049 | 0.26x |
| 15 | 311 | 504 | 0.0439 | 0.1005 | 2.29x |
| 20 | 374 | 645 | 0.0330 | 2.7715 | 83.90x |
| 25 | 490 | 888 | 0.1117 | 71.9966 | 644.35x |
| 30 | 638 | 1126 | 0.0761 | 1560.0065 | 20504.01x |
| 100 | 2564 | 4603 | 1.5443 | TLE (Dilewati) | `O(2ⁿ)` Terlalu Besar |
| 500 | 12981 | 23284 | 38.0549 | TLE (Dilewati) | `O(2ⁿ)` Terlalu Besar |
| 1000 | 26098 | 47319 | 206.0644 | TLE (Dilewati) | `O(2ⁿ)` Terlalu Besar |

Terlihat bahwa pada `n` sangat kecil (`n ≤ 10`), rekursif sedikit lebih cepat karena tanpa *overhead* alokasi tabel DP 2D. Mulai `n = 15` ke atas, pertumbuhan eksponensial `O(2ⁿ)` membuat waktu eksekusi rekursif melonjak drastis hingga melebihi 1,5 detik pada `n = 30`, sedangkan algoritma iteratif tetap stabil dan menyelesaikan `n = 1000` dalam ~206 ms.

## Struktur Repository

```text
knapsack-credit-card-auth/
├── knapsack_aka.cpp   # Source code utama aplikasi benchmark & visualisasi
├── .gitignore         # Mengabaikan file hasil compile (*.exe) dan creditcard.csv
└── README.md          # Dokumentasi proyek
```

## Referensi

- Cormen, T. H., Leiserson, C. E., Rivest, R. L., & Stein, C. (2022). *Introduction to Algorithms* (4th ed.). The MIT Press.
- Dal Pozzolo, A., Caelen, O., Johnson, R. A., & Bontempi, G. (2015). Calibrating Probability with Undersampling for Unbalanced Classification. *IEEE Symposium Series on Computational Intelligence (SSCI)*, pp. 159–166. Dataset: [Kaggle — Credit Card Fraud Detection](https://www.kaggle.com/datasets/mlg-ulb/creditcardfraud).
- Levitin, A. (2012). *Introduction to the Design and Analysis of Algorithms* (3rd ed.). Pearson Education.