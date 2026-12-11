#include <SDL2/SDL.h>
#include <SDL2/SDL_ttf.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <ctype.h>

#define MAX_PEMAIN 100
#define FILE_LEADERBOARD "leaderboard.txt"
#define SCREEN_WIDTH 800
#define SCREEN_HEIGHT 600
#define MAX_PERCOBAAN 10

typedef enum {
    STATE_MENU,
    STATE_INPUT_NAMA,
    STATE_PILIH_LEVEL,
    STATE_PLAYING,
    STATE_SELESAI,
    STATE_LEADERBOARD,
    STATE_CARI
} GameState;

typedef struct {
    char nama[50];
    int skor;
    int percobaan;
} Pemain;

typedef struct {
    SDL_Rect rect;
    const char *label;
    SDL_Color warna;
} Tombol;

// ==========================================
// 1. MODUL FONT & RENDERING UI
// ==========================================

TTF_Font* muatFontSistem(int ukuran) {
    const char *jalurFont[] = {
        "font.ttf",
        "/usr/share/fonts/truetype/dejavu/DejaVuSans-Bold.ttf",
        "/usr/share/fonts/truetype/dejavu/DejaVuSans.ttf",
        "C:\\Windows\\Fonts\\arialbd.ttf",
        "C:\\Windows\\Fonts\\arial.ttf",
        "C:\\Windows\\Fonts\\segoeui.ttf"
    };
    int jumlah = sizeof(jalurFont) / sizeof(jalurFont[0]);
    for (int i = 0; i < jumlah; i++) {
        TTF_Font *f = TTF_OpenFont(jalurFont[i], ukuran);
        if (f) return f;
    }
    return NULL;
}

void gambarTeks(SDL_Renderer *renderer, TTF_Font *font, const char *teks, int x, int y, SDL_Color warna, bool centerX) {
    if (!teks || strlen(teks) == 0) return;
    SDL_Surface *surface = TTF_RenderUTF8_Blended(font, teks, warna);
    if (!surface) return;

    SDL_Texture *texture = SDL_CreateTextureFromSurface(renderer, surface);
    SDL_Rect dst = { centerX ? (x - surface->w / 2) : x, y, surface->w, surface->h };

    SDL_RenderCopy(renderer, texture, NULL, &dst);
    SDL_DestroyTexture(texture);
    SDL_FreeSurface(surface);
}

void gambarTombol(SDL_Renderer *renderer, TTF_Font *font, Tombol btn) {
    SDL_SetRenderDrawColor(renderer, btn.warna.r, btn.warna.g, btn.warna.b, 255);
    SDL_RenderFillRect(renderer, &btn.rect);

    SDL_SetRenderDrawColor(renderer, 255, 255, 255, 255);
    SDL_RenderDrawRect(renderer, &btn.rect);

    SDL_Color putih = {255, 255, 255, 255};
    int centerX = btn.rect.x + btn.rect.w / 2;
    int centerY = btn.rect.y + (btn.rect.h / 2) - 12;
    gambarTeks(renderer, font, btn.label, centerX, centerY, putih, true);
}

bool cekKlik(Tombol btn, int mx, int my) {
    return (mx >= btn.rect.x && mx <= btn.rect.x + btn.rect.w &&
            my >= btn.rect.y && my <= btn.rect.y + btn.rect.h);
}

// ==========================================
// 2. MODUL FILE HANDLING, SORTING & SEARCHING
// ==========================================

int muatLeaderboard(Pemain daftar[]) {
    FILE *file = fopen(FILE_LEADERBOARD, "r");
    if (!file) return 0;

    int jumlah = 0;
    while (jumlah < MAX_PEMAIN &&
           fscanf(file, " %49[^|]|%d|%d\n",
                  daftar[jumlah].nama,
                  &daftar[jumlah].skor,
                  &daftar[jumlah].percobaan) == 3) {
        jumlah++;
    }
    fclose(file);
    return jumlah;
}

void simpanSkor(const char *nama, int skor, int percobaan) {
    FILE *file = fopen(FILE_LEADERBOARD, "a");
    if (!file) {
        printf("Gagal membuka %s untuk menulis!\n", FILE_LEADERBOARD);
        return;
    }
    fprintf(file, "%s|%d|%d\n", nama, skor, percobaan);
    fclose(file);
}

void urutkanLeaderboard(Pemain daftar[], int jumlah) {
    for (int i = 0; i < jumlah - 1; i++) {
        for (int j = 0; j < jumlah - i - 1; j++) {
            bool perluTukar = false;
            if (daftar[j].skor < daftar[j + 1].skor) {
                perluTukar = true;
            } else if (daftar[j].skor == daftar[j + 1].skor &&
                       daftar[j].percobaan > daftar[j + 1].percobaan) {
                perluTukar = true;
            }

            if (perluTukar) {
                Pemain temp = daftar[j];
                daftar[j] = daftar[j + 1];
                daftar[j + 1] = temp;
            }
        }
    }
}

void keHurufKecil(const char *sumber, char *tujuan) {
    int i = 0;
    while (sumber[i]) {
        tujuan[i] = (char)tolower((unsigned char)sumber[i]);
        i++;
    }
    tujuan[i] = '\0';
}

int cariPemain(Pemain daftar[], int jumlah, const char *kataKunci, Pemain hasil[]) {
    if (strlen(kataKunci) == 0) return 0;

    char kunciKecil[50];
    keHurufKecil(kataKunci, kunciKecil);

    int ketemu = 0;
    for (int i = 0; i < jumlah; i++) {
        char namaKecil[50];
        keHurufKecil(daftar[i].nama, namaKecil);

        if (strstr(namaKecil, kunciKecil) != NULL) {
            hasil[ketemu++] = daftar[i];
        }
    }
    return ketemu;
}

// ==========================================
// 3. FUNGSI UTAMA (GAME LOOP & STATE MACHINE)
// ==========================================

int main(int argc, char *argv[]) {
    (void)argc;
    (void)argv;

    srand((unsigned int)time(NULL));

    if (SDL_Init(SDL_INIT_VIDEO) != 0) {
        printf("Gagal munculin SDL: %s\n", SDL_GetError());
        return 1;
    }
    if (TTF_Init() != 0) {
        printf("Gagal munculin TTF: %s\n", TTF_GetError());
        SDL_Quit();
        return 1;
    }

    SDL_Window *window = SDL_CreateWindow(
        "Game Tebak Angka - Kelompok 8",
        SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED,
        SCREEN_WIDTH, SCREEN_HEIGHT,
        SDL_WINDOW_SHOWN | SDL_WINDOW_RESIZABLE
    );
    SDL_Renderer *renderer = SDL_CreateRenderer(window, -1, SDL_RENDERER_ACCELERATED);
    SDL_SetHint(SDL_HINT_RENDER_SCALE_QUALITY, "1");

    TTF_Font *fontJudul  = muatFontSistem(32);
    TTF_Font *fontNormal = muatFontSistem(20);
    TTF_Font *fontKecil  = muatFontSistem(16);
    if (!fontJudul || !fontNormal || !fontKecil) {
        printf("Font tidak ketemu! Pastikan font.ttf ada di folder proyek.\n");
        return 1;
    }

    Tombol btnMulai       = {{0, 0, 250, 50}, "1. Mulai", {46, 125, 50, 255}};
    Tombol btnLeaderboard = {{0, 0, 250, 50}, "2. Leaderboard", {21, 101, 192, 255}};
    Tombol btnCari        = {{0, 0, 250, 50}, "3. Cari Data Pemain", {239, 108, 0, 255}};
    Tombol btnKeluar      = {{0, 0, 250, 50}, "4. Keluar", {198, 40, 40, 255}};

    Tombol btnMudah       = {{0, 0, 300, 50}, "Mudah (1 - 50)", {46, 125, 50, 255}};
    Tombol btnSedang      = {{0, 0, 300, 50}, "Sedang (1 - 100)", {239, 108, 0, 255}};
    Tombol btnSulit       = {{0, 0, 300, 50}, "Sulit (1 - 500)", {198, 40, 40, 255}};
    Tombol btnMainLagi    = {{0, 0, 250, 45}, "Main Lagi", {46, 125, 50, 255}};
    Tombol btnKembali     = {{0, 0, 250, 45}, "Kembali ke Menu", {90, 100, 120, 255}};

    SDL_Color kuning = {255, 215, 0, 255};
    SDL_Color cyan   = {100, 220, 255, 255};
    SDL_Color putih  = {255, 255, 255, 255};
    SDL_Color abu    = {180, 190, 210, 255};
    SDL_Color hijau  = {102, 255, 153, 255};
    SDL_Color merah  = {255, 107, 107, 255};

    GameState state = STATE_MENU;
    char inputBuffer[50] = "";
    char namaPemain[50]  = "";
    int batasAtas = 100;
    int pengaliSkor = 10;
    int angkaRahasia = 0;
    int jumlahPercobaan = 0;
    int skorAkhir = 0;
    bool statusMenang = false;
    char pesanPetunjuk[100] = "Masukkan angka tebakanmu lalu tekan ENTER!";
    SDL_Color warnaPetunjuk = cyan;

    Pemain daftarLeaderboard[MAX_PEMAIN];
    int totalLeaderboard = 0;
    Pemain hasilCari[MAX_PEMAIN];
    int totalCari = 0;

    SDL_StartTextInput();

    bool running = true;
    SDL_Event event;

    while (running) {
        int winW, winH;
        SDL_GetRendererOutputSize(renderer, &winW, &winH);
        int cx = winW / 2;
        int cy = winH / 2;

        btnMulai.rect       = (SDL_Rect){cx - 125, cy - 110, 250, 50};
        btnLeaderboard.rect = (SDL_Rect){cx - 125, cy - 40,  250, 50};
        btnCari.rect        = (SDL_Rect){cx - 125, cy + 30,  250, 50};
        btnKeluar.rect      = (SDL_Rect){cx - 125, cy + 100, 250, 50};

        btnMudah.rect       = (SDL_Rect){cx - 150, cy - 100, 300, 50};
        btnSedang.rect      = (SDL_Rect){cx - 150, cy - 25,  300, 50};
        btnSulit.rect       = (SDL_Rect){cx - 150, cy + 50,  300, 50};
        btnMainLagi.rect    = (SDL_Rect){cx - 125, cy + 145, 250, 45};
        btnKembali.rect     = (SDL_Rect){cx - 125, cy + 210, 250, 45};

        while (SDL_PollEvent(&event)) {
            if (event.type == SDL_QUIT) {
                running = false;
            }
            else if (event.type == SDL_MOUSEBUTTONDOWN && event.button.button == SDL_BUTTON_LEFT) {
                int mx = event.button.x;
                int my = event.button.y;

                if (state == STATE_MENU) {
                    if (cekKlik(btnMulai, mx, my)) {
                        strcpy(inputBuffer, "");
                        state = STATE_INPUT_NAMA;
                    } else if (cekKlik(btnLeaderboard, mx, my)) {
                        totalLeaderboard = muatLeaderboard(daftarLeaderboard);
                        urutkanLeaderboard(daftarLeaderboard, totalLeaderboard);
                        state = STATE_LEADERBOARD;
                    } else if (cekKlik(btnCari, mx, my)) {
                        strcpy(inputBuffer, "");
                        totalLeaderboard = muatLeaderboard(daftarLeaderboard);
                        urutkanLeaderboard(daftarLeaderboard, totalLeaderboard);
                        totalCari = 0;
                        state = STATE_CARI;
                    } else if (cekKlik(btnKeluar, mx, my)) {
                        running = false;
                    }
                }
                else if (state == STATE_PILIH_LEVEL) {
                    bool levelDipilih = false;
                    if (cekKlik(btnMudah, mx, my))       { batasAtas = 50;  pengaliSkor = 10; levelDipilih = true; }
                    else if (cekKlik(btnSedang, mx, my)) { batasAtas = 100; pengaliSkor = 20; levelDipilih = true; }
                    else if (cekKlik(btnSulit, mx, my))  { batasAtas = 500; pengaliSkor = 50; levelDipilih = true; }
                    else if (cekKlik(btnKembali, mx, my)){ state = STATE_MENU; }

                    if (levelDipilih) {
                        angkaRahasia = (rand() % batasAtas) + 1;
                        jumlahPercobaan = 0;
                        strcpy(inputBuffer, "");
                        strcpy(pesanPetunjuk, "Tebak angka lalu tekan ENTER!");
                        warnaPetunjuk = cyan;
                        state = STATE_PLAYING;
                    }
                }
                else if (state == STATE_SELESAI) {
                    if (cekKlik(btnMainLagi, mx, my)) {
                        state = STATE_PILIH_LEVEL;
                    } else if (cekKlik(btnKembali, mx, my)) {
                        state = STATE_MENU;
                    }
                }
                else if (state == STATE_INPUT_NAMA || state == STATE_LEADERBOARD ||
                         state == STATE_CARI || state == STATE_PLAYING) {
                    if (cekKlik(btnKembali, mx, my)) {
                        state = STATE_MENU;
                    }
                }
            }
            else if (event.type == SDL_TEXTINPUT) {
                char c = event.text.text[0];
                if (state == STATE_INPUT_NAMA) {
                    if (strlen(inputBuffer) < 25 && c != '|') {
                        strcat(inputBuffer, event.text.text);
                    }
                }
                else if (state == STATE_PLAYING) {
                    if (strlen(inputBuffer) < 5 && isdigit((unsigned char)c)) {
                        strcat(inputBuffer, event.text.text);
                    }
                }
                else if (state == STATE_CARI) {
                    if (strlen(inputBuffer) < 25 && c != '|') {
                        strcat(inputBuffer, event.text.text);
                        totalCari = cariPemain(daftarLeaderboard, totalLeaderboard, inputBuffer, hasilCari);
                    }
                }
            }
            else if (event.type == SDL_KEYDOWN) {
                SDL_Keycode key = event.key.keysym.sym;

                if (key == SDLK_F11) {
                    Uint32 flags = SDL_GetWindowFlags(window);
                    if (flags & SDL_WINDOW_FULLSCREEN_DESKTOP) {
                        SDL_SetWindowFullscreen(window, 0);
                    } else {
                        SDL_SetWindowFullscreen(window, SDL_WINDOW_FULLSCREEN_DESKTOP);
                    }
                }
                else if (key == SDLK_BACKSPACE && strlen(inputBuffer) > 0) {
                    inputBuffer[strlen(inputBuffer) - 1] = '\0';
                    if (state == STATE_CARI) {
                        totalCari = cariPemain(daftarLeaderboard, totalLeaderboard, inputBuffer, hasilCari);
                    }
                }
                else if (key == SDLK_RETURN || key == SDLK_KP_ENTER) {
                    if (state == STATE_INPUT_NAMA && strlen(inputBuffer) > 0) {
                        strcpy(namaPemain, inputBuffer);
                        state = STATE_PILIH_LEVEL;
                    }
                    else if (state == STATE_PLAYING && strlen(inputBuffer) > 0) {
                        int tebakan = atoi(inputBuffer);
                        strcpy(inputBuffer, "");

                        if (tebakan < 1 || tebakan > batasAtas) {
                            sprintf(pesanPetunjuk, "Angka harus antara 1 sampai %d!", batasAtas);
                            warnaPetunjuk = merah;
                        } else {
                            jumlahPercobaan++;

                            if (tebakan == angkaRahasia) {
                                statusMenang = true;
                                int sisaKesempatan = (MAX_PERCOBAAN - jumlahPercobaan + 1);
                                skorAkhir = sisaKesempatan * pengaliSkor;
                                simpanSkor(namaPemain, skorAkhir, jumlahPercobaan);
                                state = STATE_SELESAI;
                            } else if (jumlahPercobaan >= MAX_PERCOBAAN) {
                                statusMenang = false;
                                skorAkhir = 0;
                                state = STATE_SELESAI;
                            } else if (tebakan < angkaRahasia) {
                                sprintf(pesanPetunjuk, "Tebakan %d TERLALU KECIL! Coba lebih besar.", tebakan);
                                warnaPetunjuk = kuning;
                            } else {
                                sprintf(pesanPetunjuk, "Tebakan %d TERLALU BESAR! Coba lebih kecil.", tebakan);
                                warnaPetunjuk = kuning;
                            }
                        }
                    }
                }
            }
        }

        SDL_SetRenderDrawColor(renderer, 22, 28, 42, 255);
        SDL_RenderClear(renderer);

        if (state == STATE_MENU) {
            gambarTeks(renderer, fontJudul, "GAME TEBAK ANGKA", cx, cy - 230, kuning, true);
            gambarTeks(renderer, fontNormal, "Kelompok 8 - Algoritma & Pemrograman", cx, cy - 180, cyan, true);
            gambarTombol(renderer, fontNormal, btnMulai);
            gambarTombol(renderer, fontNormal, btnLeaderboard);
            gambarTombol(renderer, fontNormal, btnCari);
            gambarTombol(renderer, fontNormal, btnKeluar);
        }
        else if (state == STATE_INPUT_NAMA) {
            gambarTeks(renderer, fontJudul, "MASUKKAN NAMA PEMAIN", cx, cy - 180, kuning, true);

            SDL_Rect kotakInput = {cx - 175, cy - 80, 350, 50};
            SDL_SetRenderDrawColor(renderer, 35, 45, 65, 255);
            SDL_RenderFillRect(renderer, &kotakInput);
            SDL_SetRenderDrawColor(renderer, 100, 220, 255, 255);
            SDL_RenderDrawRect(renderer, &kotakInput);

            char tampilNama[60];
            sprintf(tampilNama, "%s_", inputBuffer);
            gambarTeks(renderer, fontNormal, tampilNama, cx, cy - 67, putih, true);

            gambarTeks(renderer, fontNormal, "Ketik nama lalu tekan ENTER", cx, cy, abu, true);
            gambarTombol(renderer, fontNormal, btnKembali);
        }
        else if (state == STATE_PILIH_LEVEL) {
            char sapaan[80];
            sprintf(sapaan, "Halo, %s! Pilih Tingkat Kesulitan:", namaPemain);
            gambarTeks(renderer, fontJudul, "PILIH LEVEL", cx, cy - 220, kuning, true);
            gambarTeks(renderer, fontNormal, sapaan, cx, cy - 165, cyan, true);

            gambarTombol(renderer, fontNormal, btnMudah);
            gambarTombol(renderer, fontNormal, btnSedang);
            gambarTombol(renderer, fontNormal, btnSulit);
            gambarTombol(renderer, fontNormal, btnKembali);
        }
        else if (state == STATE_PLAYING) {
            char infoHeader[100];
            sprintf(infoHeader, "Pemain: %s  |  Rentang: 1 - %d", namaPemain, batasAtas);
            gambarTeks(renderer, fontJudul, "TEBAK ANGKANYA!", cx, cy - 240, kuning, true);
            gambarTeks(renderer, fontNormal, infoHeader, cx, cy - 185, putih, true);

            char infoSisa[60];
            sprintf(infoSisa, "Percobaan: %d / %d", jumlahPercobaan, MAX_PERCOBAAN);
            gambarTeks(renderer, fontNormal, infoSisa, cx, cy - 145, abu, true);

            SDL_Rect kotakTebak = {cx - 100, cy - 80, 200, 55};
            SDL_SetRenderDrawColor(renderer, 35, 45, 65, 255);
            SDL_RenderFillRect(renderer, &kotakTebak);
            SDL_SetRenderDrawColor(renderer, 255, 215, 0, 255);
            SDL_RenderDrawRect(renderer, &kotakTebak);

            char tampilAngka[20];
            sprintf(tampilAngka, "%s_", inputBuffer);
            gambarTeks(renderer, fontJudul, tampilAngka, cx, cy - 70, putih, true);

            gambarTeks(renderer, fontNormal, pesanPetunjuk, cx, cy + 15, warnaPetunjuk, true);
            gambarTombol(renderer, fontNormal, btnKembali);
        }
        else if (state == STATE_SELESAI) {
            if (statusMenang) {
                gambarTeks(renderer, fontJudul, "SELAMAT! TEBAKAN BENAR!", cx, cy - 200, hijau, true);
                char detail[120];
                sprintf(detail, "Angka rahasianya adalah %d", angkaRahasia);
                gambarTeks(renderer, fontNormal, detail, cx, cy - 130, putih, true);

                char infoSkor[120];
                sprintf(infoSkor, "Skor: %d  |  Total Percobaan: %dx", skorAkhir, jumlahPercobaan);
                gambarTeks(renderer, fontNormal, infoSkor, cx, cy - 80, kuning, true);
                gambarTeks(renderer, fontKecil, "(Skor otomatis tersimpan ke Leaderboard)", cx, cy - 30, abu, true);
            } else {
                gambarTeks(renderer, fontJudul, "KESEMPATAN HABIS!", cx, cy - 200, merah, true);
                char detail[120];
                sprintf(detail, "Angka yang dicari adalah: %d", angkaRahasia);
                gambarTeks(renderer, fontNormal, detail, cx, cy - 120, putih, true);
                gambarTeks(renderer, fontNormal, "Tetap semangat, coba lagi!", cx, cy - 70, abu, true);
            }
            gambarTombol(renderer, fontNormal, btnMainLagi);
            gambarTombol(renderer, fontNormal, btnKembali);
        }
        else if (state == STATE_LEADERBOARD) {
            gambarTeks(renderer, fontJudul, "TOP 10 LEADERBOARD", cx, cy - 255, kuning, true);

            gambarTeks(renderer, fontNormal, "Rank", cx - 280, cy - 190, cyan, false);
            gambarTeks(renderer, fontNormal, "Nama Pemain", cx - 180, cy - 190, cyan, false);
            gambarTeks(renderer, fontNormal, "Skor", cx + 100, cy - 190, cyan, false);
            gambarTeks(renderer, fontNormal, "Percobaan", cx + 210, cy - 190, cyan, false);

            if (totalLeaderboard == 0) {
                gambarTeks(renderer, fontNormal, "Belum ada data permainan.", cx, cy - 50, abu, true);
            } else {
                int batasTampil = totalLeaderboard > 10 ? 10 : totalLeaderboard;
                for (int i = 0; i < batasTampil; i++) {
                    int yBaris = (cy - 150) + (i * 33);
                    char kolomRank[10], kolomSkor[20], kolomCoba[20];
                    sprintf(kolomRank, "#%d", i + 1);
                    sprintf(kolomSkor, "%d", daftarLeaderboard[i].skor);
                    sprintf(kolomCoba, "%dx", daftarLeaderboard[i].percobaan);

                    SDL_Color warnaBaris = (i == 0) ? kuning : putih;
                    gambarTeks(renderer, fontKecil, kolomRank, cx - 275, yBaris, warnaBaris, false);
                    gambarTeks(renderer, fontKecil, daftarLeaderboard[i].nama, cx - 180, yBaris, warnaBaris, false);
                    gambarTeks(renderer, fontKecil, kolomSkor, cx + 105, yBaris, warnaBaris, false);
                    gambarTeks(renderer, fontKecil, kolomCoba, cx + 235, yBaris, warnaBaris, false);
                }
            }
            gambarTombol(renderer, fontNormal, btnKembali);
        }
        else if (state == STATE_CARI) {
            gambarTeks(renderer, fontJudul, "CARI DATA PEMAIN", cx, cy - 255, kuning, true);

            SDL_Rect kotakCari = {cx - 200, cy - 195, 400, 45};
            SDL_SetRenderDrawColor(renderer, 35, 45, 65, 255);
            SDL_RenderFillRect(renderer, &kotakCari);
            SDL_SetRenderDrawColor(renderer, 239, 108, 0, 255);
            SDL_RenderDrawRect(renderer, &kotakCari);

            char tampilCari[60];
            sprintf(tampilCari, "%s_", inputBuffer);
            gambarTeks(renderer, fontNormal, tampilCari, cx, cy - 185, putih, true);

            if (strlen(inputBuffer) == 0) {
                gambarTeks(renderer, fontNormal, "Ketik nama pemain untuk mencari...", cx, cy - 70, abu, true);
            } else if (totalCari == 0) {
                gambarTeks(renderer, fontNormal, "Pemain tidak ditemukan.", cx, cy - 70, merah, true);
            } else {
                gambarTeks(renderer, fontNormal, "Nama Pemain", cx - 220, cy - 120, cyan, false);
                gambarTeks(renderer, fontNormal, "Skor", cx + 70, cy - 120, cyan, false);
                gambarTeks(renderer, fontNormal, "Percobaan", cx + 180, cy - 120, cyan, false);

                int batasTampil = totalCari > 8 ? 8 : totalCari;
                for (int i = 0; i < batasTampil; i++) {
                    int yBaris = (cy - 80) + (i * 33);
                    char kolomSkor[20], kolomCoba[20];
                    sprintf(kolomSkor, "%d", hasilCari[i].skor);
                    sprintf(kolomCoba, "%dx", hasilCari[i].percobaan);

                    gambarTeks(renderer, fontKecil, hasilCari[i].nama, cx - 220, yBaris, putih, false);
                    gambarTeks(renderer, fontKecil, kolomSkor, cx + 75, yBaris, putih, false);
                    gambarTeks(renderer, fontKecil, kolomCoba, cx + 205, yBaris, putih, false);
                }
            }
            gambarTombol(renderer, fontNormal, btnKembali);
        }

        SDL_RenderPresent(renderer);
        SDL_Delay(16);
    }

    SDL_StopTextInput();
    TTF_CloseFont(fontJudul);
    TTF_CloseFont(fontNormal);
    TTF_CloseFont(fontKecil);
    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    TTF_Quit();
    SDL_Quit();
    return 0;
}
