#include <iostream>
#include "birdy.h"

using namespace std;

void createHatList(GameData& data) {
    data.firstHat = nullptr;
    data.lastHat = nullptr;
    data.currentHat = nullptr;
    data.nextHatId = 1;
}

Hat* createHatNode(int id, string nama) {
    Hat* baru = new Hat;
    baru->idHat = id;
    baru->namaHat = nama;
    baru->prev = nullptr;
    baru->next = nullptr;
    return baru;
}

void insertLastHat(GameData& data, string nama) {
    Hat* baru = createHatNode(data.nextHatId++, nama);
    if (data.firstHat == nullptr) {
        data.firstHat = baru;
        data.lastHat = baru;
        data.currentHat = baru;
    } else {
        data.lastHat->next = baru;
        baru->prev = data.lastHat;
        data.lastHat = baru;
    }
}

void tampilkanSemuaHat(GameData& data) {
    cout << "\n--- KOLEKSI HAT ---\n";
    if (data.firstHat == nullptr) {
        cout << "Belum ada hat.\n";
        return;
    }
    Hat* curr = data.firstHat;
    while (curr != nullptr) {
        cout << "[" << curr->idHat << "] " << curr->namaHat;
        if (curr == data.currentHat) {
            cout << " (Terpasang)";
        }
        cout << "\n";
        curr = curr->next;
    }
}

Hat* cariHatById(GameData& data, int idCari) {
    Hat* curr = data.firstHat;
    while (curr != nullptr) {
        if (curr->idHat == idCari) {
            return curr;
        }
        curr = curr->next;
    }
    return nullptr;
}

void geserHat(GameData& data, int arah) {
    if (data.currentHat == nullptr) {
        cout << "Belum ada hat yang bisa digeser.\n";
        return;
    }
    if (arah < 0) {
        if (data.currentHat->prev != nullptr) {
            data.currentHat = data.currentHat->prev;
            cout << "Bergeser ke kiri -> " << data.currentHat->namaHat << "\n";
        } else {
            cout << "Sudah berada di hat paling kiri.\n";
        }
    } else {
        if (data.currentHat->next != nullptr) {
            data.currentHat = data.currentHat->next;
            cout << "Bergeser ke kanan -> " << data.currentHat->namaHat << "\n";
        } else {
            cout << "Sudah berada di hat paling kanan.\n";
        }
    }
}

bool hapusHatById(GameData& data, int idHapus) {
    Hat* target = cariHatById(data, idHapus);
    if (target == nullptr) {
        return false;
    }

    if (target == data.firstHat && target == data.lastHat) {
        data.firstHat = nullptr;
        data.lastHat = nullptr;
        data.currentHat = nullptr;
    }
    else if (target == data.firstHat) {
        data.firstHat = target->next;
        data.firstHat->prev = nullptr;
        if (data.currentHat == target) {
            data.currentHat = data.firstHat;
        }
    }
    else if (target == data.lastHat) {
        data.lastHat = target->prev;
        data.lastHat->next = nullptr;
        if (data.currentHat == target) {
            data.currentHat = data.lastHat;
        }
    }
    else {
        target->prev->next = target->next;
        target->next->prev = target->prev;
        if (data.currentHat == target) {
            data.currentHat = target->next;
        }
    }

    delete target;
    return true;
}

void bersihkanHatList(GameData& data) {
    Hat* curr = data.firstHat;
    while (curr != nullptr) {
        Hat* temp = curr->next;
        delete curr;
        curr = temp;
    }
    data.firstHat = nullptr;
    data.lastHat = nullptr;
    data.currentHat = nullptr;
}