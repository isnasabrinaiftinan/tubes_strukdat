#include <iostream>
#include "birdy.h"

using namespace std;

int main() {
    GameData game;

    createHatList(game);
    createScoreList(game);

    insertLastHat(game, "Topi_Jerami");
    insertLastHat(game, "Baret_Merah");
    insertLastHat(game, "Mahkota_Kecil");

    int pilihan = -1;
    while (pilihan != 0) {
        cout << "\n==============================\n";
        cout << "     BIRDY MENU SEDERHANA     \n";
        cout << "==============================\n";
        cout << "Best Score saat ini: " << game.bestScore << "\n";

         if (game.currentHat != nullptr) {
            cout << "Hat terpasang: " << game.currentHat->namaHat << "\n";
        }
        cout << "1. Lihat semua hat\n";
        cout << "2. Tambah hat baru\n";
        cout << "3. Geser hat (kiri / kanan)\n";
        cout << "4. Hapus hat berdasarkan ID\n";
        cout << "5. Catat skor sesi permainan\n";
        cout << "6. Lihat riwayat skor\n";
        cout << "0. Keluar\n";
        cout << "Pilih menu: ";
        cin >> pilihan;