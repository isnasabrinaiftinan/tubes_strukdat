#include <iostream>
#include "birdy.h"

using namespace std;

MilestoneParent* createMilestoneParent( string nama, int minSkor) {
    MilestoneParent* baru = new MilestoneParent;
    baru->namaMilestone = nama;
    baru->minSkor = minSkor;
    baru->nextParent = nullptr;
    baru->firstChild = nullptr;
    return baru;
}

void createScoreList(GameData &data) {
    MilestoneParent* tierBronze = createMilestoneParent("Bronze (Skor 0 - 9)", 0);
    MilestoneParent* tierSilver = createMilestoneParent("Silver (Skor 10 - 24)", 10);
    MilestoneParent* tierGold = createMilestoneParent("Gold (Skor 25+)", 25);

    data.headMilestone = tierBronze;
    tierBronze->nextParent = tierSilver;
    tierSilver->nextParent = tierGold;

    data.nextSesiId = 1;
    data.bestScore = 0;
}

MilestoneParent* tentukanMilestone(MilestoneParent* head, int skor) {
    MilestoneParent* curr = head;
    MilestoneParent* terpilih = head;

    while (curr != nullptr) {
        if (skor >= curr->minSkor) {
            terpilih = curr;
        }
        curr = curr->nextParent;
    }
    return terpilih;
}

void insertRecordToMilestone(MilestoneParent* target, int idSesi, int skorAkhir, string namaHat) {
    if (target == nullptr) {
        return;
    }

    ScoreRecord* baru = new ScoreRecord;
    baru->idSesi = idSesi;
    baru->skorAkhir = skorAkhir;
    baru->namaHat = namaHat;
    baru->nextChild = nullptr;

    if (target->firstChild == nullptr) {
        target->firstChild = baru;
    } else {
        ScoreRecord* curr = target->firstChild;
        while (curr->nextChild != nullptr) {
            curr = curr->nextChild;
        }
        curr->nextChild = baru;
    }
}

void catatHasilSesi(GameData& data, int skorAkhir) {
    string hatAktif = "Tanpa Hat";
    if (data.currentHat != nullptr) {
        hatAktif = data.currentHat->namaHat;
    }

    MilestoneParent* target = tentukanMilestone(data.headMilestone, skorAkhir);
    insertRecordToMilestone(target, data.nextSesiId++, skorAkhir, hatAktif);

    if (skorAkhir > data.bestScore) {
        data.bestScore = skorAkhir;
    }
}

void tampilkanRiwayatMLL(MilestoneParent* head) {
    cout << "\n=== RIWAYAT SKOR BERDASARKAN MILESTONE ===\n";
    MilestoneParent* parentCurr = head;
    while (parentCurr != nullptr) {
        cout << "\n[" << parentCurr->namaMilestone << "]\n";
        ScoreRecord* childCurr = parentCurr->firstChild;
        if (childCurr == nullptr) {
            cout << "  (Belum ada sesi)\n";
        } else {
            while (childCurr != nullptr) {
                cout << "  - Sesi #" << childCurr->idSesi
                     << " | Skor: " << childCurr->skorAkhir
                     << " | Hat: " << childCurr->namaHat << "\n";
                childCurr = childCurr->nextChild;
            }
        }
        parentCurr = parentCurr->nextParent;
    }
}

void bersihkanRecords(ScoreRecord* head) {
    ScoreRecord* curr = head;
    while (curr != nullptr) {
        ScoreRecord* temp = curr->nextChild;
        delete curr;
        curr = temp;
    }
}

void bersihkanMLL(MilestoneParent* head) {
    MilestoneParent* curr = head;
    while (curr != nullptr) {
        MilestoneParent* temp = curr->nextParent;
        bersihkanRecords(curr->firstChild);
        delete curr;
        curr = temp;
    }
}