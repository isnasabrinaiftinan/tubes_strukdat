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
         if (pilihan == 1) {
            tampilkanSemuaHat(game);
        } else if (pilihan == 2) {
            string namaBaru;
            cout << "Masukkan nama hat (pakai underscore): ";
            cin >> namaBaru;
            insertLastHat(game, namaBaru);
            cout << "Hat berhasil ditambahkan.\n";
        } else if (pilihan == 3) {
            int arah;
            cout << "Ketik -1 untuk kiri, 1 untuk kanan: ";
            cin >> arah;
            geserHat(game, arah);
        } else if (pilihan == 4) {
            int id;
            cout << "Masukkan ID hat yang ingin dihapus: ";
            cin >> id;
            if (hapusHatById(game, id)) {
                cout << "Hat berhasil dihapus.\n";
            } else {
                cout << "Hat tidak ditemukan.\n";
            }
        } else if (pilihan == 5) {
            int skor;
            cout << "Masukkan skor akhir sesi: ";
            cin >> skor;
            catatHasilSesi(game, skor);
            cout << "Skor sesi berhasil dicatat!\n";
        } else if (pilihan == 6) {
            tampilkanRiwayatMLL(game.headMilestone);
        } else if (pilihan == 0) {
            cout << "Membersihkan memori dan keluar...\n";
        } else {
            cout << "Pilihan tidak valid.\n";
        }
    }

    bersihkanHatList(game);
    bersihkanMLL(game.headMilestone);

    return 0;
}