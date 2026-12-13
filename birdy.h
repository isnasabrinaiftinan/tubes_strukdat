#ifndef BIRDY_H
#define BIRDY_H
#include <string>

using namespace std;

struct Hat {
    int idHat;
    string namaHat;
    Hat* prev;
    Hat* next;
};

struct ScoreRecord {
    int idSesi;
    int skorAkhir;
    string namaHat;
    ScoreRecord* nextChild;
};

struct MilestoneParent {
    string namaMilestone;
    int minSkor;
    MilestoneParent* nextParent;
    ScoreRecord* firstChild;
};

struct GameData {
    Hat* firstHat;
    Hat* lastHat;
    Hat* currentHat;
    int nextHatId;

    MilestoneParent* headMilestone;
    int nextSesiId;
    int bestScore;
};

void createHatList(GameData& data);
Hat* createHatNode(int id, string nama);
void insertLastHat(GameData& data, string nama);
void tampilkanSemuaHat(GameData& data);
Hat* cariHatById(GameData& data, int idCari);
void geserHat(GameData& data, int arah);
bool hapusHatById(GameData& data, int idHapus);
void bersihkanHatList(GameData& data);

MilestoneParent* createMilestoneParent(string nama, int minSkor);
void createScoreList(GameData& data);
MilestoneParent* tentukanMilestone(MilestoneParent* head, int skor);
void insertRecordToMilestone(MilestoneParent* target, int idSesi, int skorAkhir, string namaHat);
void catatHasilSesi(GameData& data, int skorAkhir);
void tampilkanRiwayatMLL(MilestoneParent* head);
void bersihkanRecords(ScoreRecord* head);
void bersihkanMLL(MilestoneParent* head);

#endif