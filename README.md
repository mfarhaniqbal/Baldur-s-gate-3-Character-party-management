# Baldur's Gate 3 – Party Management Simulator

Aplikasi console berbasis C++ yang mengadaptasi tiga mekanik dari *Baldur's Gate 3*: pengelolaan Active Party, Camp Roster, dan Illithid Powers. Proyek ini dibuat sebagai tugas besar mata kuliah Struktur Data untuk menerapkan struktur data linier dan nonlinier dalam sebuah simulasi sederhana.

> **Catatan ruang lingkup:** aplikasi ini bukan replika penuh Baldur's Gate 3. Beberapa aturan disederhanakan agar fokus tetap pada pengelolaan data dan penerapan struktur data.

## Tujuan

Proyek ini memperlihatkan bagaimana beberapa struktur data dapat digunakan bersama untuk mengelola karakter dan kemampuan mereka. Data karakter disimpan pada satu registry, sementara daftar party, daftar camp, dan hubungan antar-kemampuan dikelola oleh struktur data masing-masing.

## Fitur

### 1. Character Registry
- Menyediakan tujuh karakter sejak program dimulai: Tav, Astarion, Shadowheart, Gale, Laezel, Wyll, dan Karlach.
- Menampilkan seluruh karakter.
- Mencari karakter berdasarkan ID atau nama.
- Data karakter diinisialisasi langsung di dalam program; pengguna tidak perlu memasukkan karakter satu per satu.

### 2. Active Party Management
- Menampilkan anggota party dan urutannya.
- Menelusuri anggota dari depan maupun belakang.
- Mencari anggota berdasarkan ID.
- Mengundang companion dari Camp Roster.
- Memindahkan companion ke Camp Roster.
- Mengubah urutan anggota party.
- Memvalidasi struktur Active Party dan integrasinya dengan Camp Roster.

Aturan simulasi: Active Party memiliki kapasitas maksimal empat karakter termasuk Tav. Tav wajib berada di posisi pertama dan tidak dapat dipindahkan ke camp.

### 3. Camp Roster Management
- Menampilkan companion yang sedang berada di camp.
- Mencari companion berdasarkan ID atau nama.
- Mengundang companion ke Active Party.
- Memvalidasi Singly Linked List dan integrasi dengan Active Party.

Companion yang tidak sedang berada di Active Party ditempatkan di Camp Roster. Perpindahan dilakukan melalui fitur transfer agar satu karakter tidak tercatat pada kedua daftar sekaligus.

### 4. Illithid Power Management
- Menampilkan daftar Illithid Powers yang tersedia dalam simulasi.
- Mencari power berdasarkan ID atau nama.
- Menampilkan prerequisite setiap power.
- Menelusuri Directed Graph menggunakan DFS.
- Menampilkan power yang telah dibuka oleh karakter.
- Menampilkan power yang dapat dibuka.
- Membuka power dengan menggunakan Tadpole.
- Menampilkan dan memvalidasi persediaan Tadpole.

Status unlock dicatat secara terpisah untuk setiap karakter. Tadpole merupakan resource bersama. Dalam simulasi ini, semua companion dianggap bersedia menggunakan Illithid Powers; tidak ada pemeriksaan approval atau dialog.

## Struktur Data

| Struktur data | Digunakan untuk | Peran |
|---|---|---|
| Array | Character Registry | Menyimpan data induk tujuh karakter yang telah ditentukan sejak awal. |
| Doubly Linked List | Active Party | Mengelola anggota party dan urutannya dengan pointer `prev` dan `next`. |
| Singly Linked List | Camp Roster | Mengelola companion di camp dengan pointer `next`. |
| Directed Graph (Adjacency List) | Illithid Power Management | Menyimpan vertex power dan edge yang menunjukkan hubungan prerequisite. |

Node pada Active Party dan Camp Roster menyimpan pointer menuju data karakter di Character Registry. Dengan cara ini, data karakter tidak perlu disalin ketika companion berpindah antara party dan camp.

Directed Graph menggunakan pengelompokan prerequisite untuk mendukung aturan AND/OR. Edge yang berada dalam kelompok yang sama merupakan pilihan alternatif (OR), sedangkan seluruh kelompok yang ada harus dipenuhi (AND). Graph simulasi dibatasi agar tidak membentuk siklus.

## Data Awal Simulasi

### Karakter

| ID | Karakter | Class | Lokasi awal |
|---:|---|---|---|
| 1 | Tav | Custom | Active Party |
| 2 | Astarion | Rogue | Camp Roster |
| 3 | Shadowheart | Cleric | Active Party |
| 4 | Gale | Wizard | Active Party |
| 5 | Laezel | Fighter | Active Party |
| 6 | Wyll | Warlock | Camp Roster |
| 7 | Karlach | Barbarian | Camp Roster |

Level karakter pada data awal diset ke 1 sebagai nilai awal simulasi.

### Illithid Powers

Simulasi menyediakan 12 power berikut. Nama power diambil dari Baldur's Gate 3, sedangkan pemilihan tier, kategori, dan hubungan prerequisite merupakan penyederhanaan untuk kebutuhan proyek.

| ID | Power | Prerequisite dalam simulasi |
|---:|---|---|
| 1 | Psionic Overload | Tidak ada |
| 2 | Favourable Beginnings | Tidak ada |
| 3 | Force Tunnel | Tidak ada |
| 4 | Concentrated Blast | Tidak ada |
| 5 | Transfuse Health | Tidak ada |
| 6 | Ability Drain | Psionic Overload |
| 7 | Luck of the Far Realms | Favourable Beginnings |
| 8 | Repulsor | Force Tunnel |
| 9 | Psionic Backlash | Concentrated Blast |
| 10 | Shield of Thralls | Transfuse Health |
| 11 | Illithid Expertise | Luck of the Far Realms |
| 12 | Fracture Psyche | Ability Drain **atau** Illithid Expertise |

Persediaan awal simulasi adalah lima Tadpole. Setiap power yang berhasil dibuka menggunakan satu Tadpole. Nilai ini merupakan aturan simulasi, bukan klaim mengenai jumlah resource pada permainan asli.

## Teknologi

- Bahasa: C++
- Standar: C++17
- Compiler: `g++` atau compiler C++17 lain
- Library tambahan: tidak diperlukan

Struktur data utama diimplementasikan menggunakan pointer dan alokasi memori dinamis. Container STL seperti `std::list` tidak digunakan untuk menggantikan implementasi Linked List maupun Graph.

## Struktur Direktori

```text
bg3-party-management/
├── include/
│   ├── Character.h
│   ├── CharacterRegistry.h
│   ├── ActiveParty.h
│   ├── CampRoster.h
│   ├── TransferIntegration.h
│   ├── IllithidPower.h
│   └── IllithidPowerManagement.h
├── src/
│   ├── main.cpp
│   ├── CharacterRegistry.cpp
│   ├── ActiveParty.cpp
│   ├── CampRoster.cpp
│   ├── TransferIntegration.cpp
│   ├── IllithidPower.cpp
│   └── IllithidPowerManagement.cpp
└── README.md
```

## Cara Menjalankan

Pastikan compiler C++ yang mendukung C++17 sudah tersedia. Dari direktori utama proyek, jalankan perintah berikut.

### Linux

```bash
g++ -std=c++17 -Wall -Wextra -pedantic \
-Iinclude \
src/main.cpp \
src/CharacterRegistry.cpp \
src/ActiveParty.cpp \
src/CampRoster.cpp \
src/TransferIntegration.cpp \
src/IllithidPower.cpp \
src/IllithidPowerManagement.cpp \
-o bg3_simulator
```

Jalankan aplikasi:

```bash
./bg3_simulator
```

### Windows

Perintah kompilasi dapat dijalankan melalui MinGW-w64 dengan perintah yang sama, lalu file hasil kompilasi dapat dijalankan menggunakan:

```powershell
.\bg3_simulator.exe
```

## Alur Penggunaan

1. Jalankan aplikasi. Character Registry, Active Party, Camp Roster, Illithid Power Graph, dan Tadpole Inventory akan diinisialisasi.
2. Pilih modul dari Main Menu.
3. Gunakan Active Party Management atau Camp Roster Management untuk melihat dan memindahkan companion.
4. Buka Illithid Power Management, pilih karakter berdasarkan ID, lalu lihat power yang tersedia atau status power yang sudah dibuka.
5. Sebelum membuka power, program memeriksa prerequisite dan jumlah Tadpole yang tersedia.
6. Pilih Exit Application untuk mengakhiri program. Node dan edge yang dialokasikan secara dinamis dibebaskan saat program ditutup.

## Pengujian

Pengujian yang disarankan meliputi:

- Pencarian karakter menggunakan ID dan nama.
- Penambahan, penghapusan, pencarian, dan traversal pada Linked List.
- Penelusuran Active Party dari depan dan belakang.
- Transfer companion dalam kedua arah serta pemeriksaan agar tidak ada karakter yang hilang atau terdaftar ganda.
- Pencarian vertex, penelusuran DFS, pemeriksaan prerequisite AND/OR, dan deteksi siklus pada Graph.
- Pembukaan power untuk karakter yang berbeda, pengurangan Tadpole, percobaan membuka power yang sudah dimiliki, serta kondisi resource habis.

Jalankan seluruh skenario tersebut setelah kompilasi. Status fitur dan hasil pengujian pada README ini perlu diperbarui mengikuti hasil implementasi aktual.

## Batasan

- Data hanya disimpan selama aplikasi berjalan; belum menggunakan database atau penyimpanan permanen.
- Karakter telah ditentukan di dalam kode dan tidak dapat direkrut melalui quest atau dialog.
- Sistem combat, efek kemampuan dalam pertarungan, quest, dialog, dan perkembangan cerita tidak disimulasikan.
- Semua companion dianggap menyetujui penggunaan Illithid Powers.
- Persediaan Tadpole awal ditetapkan lima dan belum mencakup mekanik memperoleh Tadpole tambahan.
- Hanya 12 Illithid Powers yang digunakan sebagai contoh dependency dalam simulasi.

## Pengembangan

Pengembangan dilakukan per modul dan perubahan dicatat melalui commit Git agar proses pengerjaan dapat ditelusuri. Modul yang menjadi cakupan proyek adalah Character Registry, Active Party Management, Camp Roster Management, Transfer Integration, Illithid Power Graph, serta Unlock dan Tadpole Management.

Fitur dan hasil pengujian yang belum dikonfirmasi sebaiknya ditandai kembali sebelum repository dijadikan versi final.

## Identitas Pengembang

Lengkapi bagian ini sebelum repository dikumpulkan.

| Keterangan | Identitas |
|---|---|
| Nama | `[Nama mahasiswa]` |
| NIM | `[NIM]` |
| Program/Kelas | `[Program studi atau kelas]` |
| Mata Kuliah | Struktur Data |
| Semester | Ganjil 2026/2027 |

Untuk pengerjaan kelompok, tambahkan identitas seluruh anggota (maksimal tiga orang) pada tabel di atas.

## Repository

URL GitHub: `[Masukkan URL repository GitHub]`

## Referensi

1. Larian Studios. *Baldur's Gate 3*. Informasi dan pembaruan resmi permainan. https://baldursgate3.game/
2. Larian Studios. *Community Update #22: Wield the Power of a Mind Flayer* (31 Juli 2023).
3. Larian Studios. *Patch 5 Now Live* (30 November 2023).
4. Larian Studios. *Patch 6 Now Live* (16 Februari 2024).
5. *Instruksi Tugas Besar Struktur Data, Semester Ganjil 2026/2027*.

Referensi detail mengenai prerequisite Illithid Powers sebaiknya ditambahkan dengan halaman sumber yang benar-benar digunakan saat finalisasi laporan.
