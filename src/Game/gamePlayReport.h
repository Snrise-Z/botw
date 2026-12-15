#pragma once

#include <math/seadVectorFwd.h>
#include "KingSystem/System/PlayReportMgr.h"

namespace ksys::qst {
struct Quest;
}

namespace uking {

// Converts a position to the packed representation used by the position track report.
int convertPositionToInt(const sead::Vector2i& pos);

void reportKorok(const sead::Vector3f& position);
void reportDungeon(const sead::SafeString& name, const sead::SafeString& event);
void reportQuestStep(const ksys::qst::Quest* quest, int step_index);
void reportGetItem(const sead::Vector3f& pos, const sead::SafeString& item_name);
/// Reports that the Ganon quest has been finished. Still undecompiled.
void reportGanonQuestFinished();

// TODO: More functions

class PlayReport : public ksys::PlayReport {
public:
    PlayReport(const sead::FixedSafeString<32>& event_id, s32 num_entries, sead::Heap* heap);

    void addMapType();
};

}  // namespace uking
