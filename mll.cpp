#include <iostream>
#include "birdy_adt.h"

using namespace std;

MilestoneParent* createMilestoneParent(const string& nama, int minSkor) {
    MilestoneParent* baru = new MilestoneParent;
    baru->namaMilestone = nama;
    baru->minSkor = minSkor;
    baru->nextParent = nullptr;
    baru->firstChild = nullptr;
    return baru;
}

void initScoreMLL(GameData& data) {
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