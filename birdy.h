#ifndef BIRDY_ADT_H
#define BIRDY_ADT_H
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
    Hat* headHat;
    Hat* tailHat;
    Hat* currentHat;
    int nextHatId;

    MilestoneParent* headMilestone;
    int nextSesiId;
    int bestScore;
};


void initHatList(GameData& data);
Hat* createHatNode(int id, const string& nama);
void insertLastHat(GameData& data, const string& nama);
void tampilkanSemuaHat(const GameData& data);
Hat* cariHatById(const GameData& data, int idCari);
void geserHat(GameData& data, int arah);
void equipHatById(GameData& data, int idPilih);
bool hapusHatById(GameData& data, int idHapus);
void bersihkanHatList(GameData& data);

MilestoneParent* createMilestoneParent(const string& nama, int minSkor);
void initScoreMLL(GameData& data);
MilestoneParent* tentukanMilestone(MilestoneParent* head, int skor);
void insertRecordToMilestone(MilestoneParent* target, int idSesi, int skorAkhir, const string& namaHat);
void catatHasilSesi(GameData& data, int skorAkhir);
void tampilkanRiwayatMLL(MilestoneParent* head);
void bersihkanRecords(ScoreRecord* head);
void bersihkanMLL(MilestoneParent* head);

#endif