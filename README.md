# Game Tebak Angka — Kelompok 8

Repositori ini berisi proyek Tugas Besar mata kuliah **Algoritma & Pemrograman** berupa permainan **Game Tebak Angka** berbasis antarmuka grafis (**GUI**) yang dikembangkan menggunakan bahasa pemrograman **C** dengan pustaka **SDL2** dan **SDL2_ttf**.

---

## Anggota Kelompok 8

* **Muhammad Fadly Ar Rahman** — `109022600013`
* **Faozuna Lutfan Prayogi** — `109022600066`
* **Rizky Seto Prayogo** — `109022600046`
* **Kelly Oktasilia Putri** — `109022630004`

## Fitur Utama

* **Antarmuka Grafis Interaktif (SDL2)**: Navigasi berbasis *state machine* (*Menu Utama*, *Input Nama*, *Pilih Level*, *Bermain*, *Selesai*, *Leaderboard*, dan *Cari Data Pemain*).
* **Tiga Tingkat Kesulitan & Sistem Skor**:
  * **Mudah**: Rentang angka `1 - 50` (Pengali skor: `10`)
  * **Sedang**: Rentang angka `1 - 100` (Pengali skor: `20`)
  * **Sulit**: Rentang angka `1 - 500` (Pengali skor: `50`)
  * Pemain memiliki maksimal **10 kali percobaan** per ronde. Skor akhir dihitung dari sisa kesempatan dikalikan dengan pengali level.
* **Penyimpanan & Pengurutan Leaderboard (`leaderboard.txt`)**: Data permainan disimpan secara otomatis ke dalam file eksternal dengan format `Nama|Skor|Percobaan`, lalu diurutkan (*Bubble Sort*) berdasarkan skor tertinggi dan jumlah percobaan paling sedikit.
* **Pencarian Data Pemain**: Fitur pencarian nama pemain secara *real-time* dan *case-insensitive* dari riwayat skor.
* **Kontrol Layar**: Mendukung ukuran jendela dinamis (*resizable*) serta mode layar penuh (*fullscreen*) menggunakan tombol **`F11`**.

---

## Struktur File Proyek

* `tebak_angka.c` — Kode sumber utama aplikasi game.
* `leaderboard.txt` — File penyimpanan data skor pemain (terbuat otomatis saat pemain memenangkan permainan).
* `font.ttf` *(opsional)* — File font cadangan apabila font sistem Windows tidak ditemukan.

---

## Prasyarat & Cara Instalasi dari Awal (Windows)

Untuk menjalankan kode sumber ini di sistem operasi Windows, diperlukan compiler **GCC** serta pustaka **SDL2** dan **SDL2_ttf**. Cara paling praktis dan rapi adalah menggunakan **MSYS2**:

### 1. Unduh dan Instal MSYS2
1. Buka browser dan unduh installer resmi **MSYS2** melalui situs:
   `https://www.msys2.org/`
2. Jalankan file installer (misalnya `msys2-x86_64-xxxxxxxx.exe`).
3. Ikuti proses instalasi dengan lokasi bawaan di `C:\msys64` hingga selesai.

### 2. Instal Compiler GCC, SDL2, dan SDL2_ttf
1. Buka aplikasi **MSYS2 UCRT64** melalui menu Start Windows.
2. Perbarui database paket dengan menjalankan perintah berikut:
   ```bash
   pacman -Syu
   ```
   *(Ketik `Y` lalu tekan `Enter` jika diminta konfirmasi. Apabila terminal tertutup otomatis setelah pembaruan inti, buka kembali **MSYS2 UCRT64** dan jalankan `pacman -Su`).*
3. Instal paket compiler dan pustaka SDL2 yang dibutuhkan:
   ```bash
   pacman -S --needed mingw-w64-ucrt-x86_64-gcc mingw-w64-ucrt-x86_64-SDL2 mingw-w64-ucrt-x86_64-SDL2_ttf
   ```
   *(Ketik `Y` lalu tekan `Enter` untuk melanjutkan instalasi).*

---

## Cara Compile dan Menjalankan Program

1. **Unduh / Clone Repositori**
   Simpan file `tebak_angka.c` ke dalam sebuah folder di komputer Anda, misalnya di `C:\tugas_besar\tebak_angka`.

2. **Buka Terminal MSYS2 UCRT64**
   Arahkan direktori terminal ke folder tempat file `tebak_angka.c` disimpan (dalam MSYS2, drive `C:\` ditulis sebagai `/c/`):
   ```bash
   cd /c/tugas_besar/tebak_angka
   ```

3. **Compile Kode Sumber**
   Jalankan perintah kompilasi berikut untuk menghasilkan file executable (`tebak_angka.exe`):
   ```bash
   gcc tebak_angka.c -o tebak_angka.exe -lmingw32 -lSDL2main -lSDL2 -lSDL2_ttf
   ```

4. **Jalankan Game**
   Setelah proses kompilasi selesai tanpa error, jalankan aplikasi dengan perintah:
   ```bash
   ./tebak_angka.exe
   ```

---

## Catatan Tambahan

* **Kendala Font**: Program secara otomatis mencari font sistem Windows (`arialbd.ttf`, `arial.ttf`, atau `segoeui.ttf`). Jika muncul pesan `Font tidak ketemu!`, salin salah satu file font `.ttf` dari `C:\Windows\Fonts` ke folder proyek yang sama dengan `tebak_angka.exe`, lalu ubah namanya menjadi `font.ttf`.
* **Menjalankan Langsung dari File Explorer (Opsional)**: Agar file `tebak_angka.exe` dapat dibuka langsung dengan klik dua kali tanpa melalui terminal MSYS2, tambahkan `C:\msys64\ucrt64\bin` ke dalam **System/User Environment Variables (Path)** di Windows.
