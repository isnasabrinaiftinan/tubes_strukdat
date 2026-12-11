#include <iostream>
#include "birdy.h"
using namespace std;

void initHatList(GameData& data) {
    data.headHat = nullptr;
    data.tailHat = nullptr;
    data.currentHat = nullptr;
    data.nextHatId = 1;
}

Hat* createHatNode(int id, const string& nama) {
    Hat* baru = new Hat;
    baru->idHat = id;
    baru->namaHat = nama;
    baru->prev = nullptr;
    baru->next = nullptr;
    return baru;
}

void insertLastHat(GameData& data, const string& nama) {
    Hat* baru = createHatNode(data.nextHatId++, nama);
    if (data.headHat == nullptr) {
        data.headHat = baru;
        data.tailHat = baru;
        data.currentHat = baru;
    } else {
        data.tailHat->next = baru;
        baru->prev = data.tailHat;
        data.tailHat = baru;
    }
}

void tampilkanSemuaHat(const GameData& data) {
    cout << "\n--- KOLEKSI HAT ---\n";
    if (data.headHat == nullptr) {
        cout << "Belum ada hat.\n";
        return;
    }
    Hat* curr = data.headHat;
    while (curr != nullptr) {
        cout << "[" << curr->idHat << "] " << curr->namaHat;
        if (curr == data.currentHat) {
            cout << " (Terpasang)";
        }
        cout << "\n";
        curr = curr->next;
    }
}