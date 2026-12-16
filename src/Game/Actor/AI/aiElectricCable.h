#pragma once

#include <math/seadVector.h>
#include "KingSystem/ActorSystem/actAiAi.h"
#include "KingSystem/Utils/Types.h"

namespace aal {
class ShapeSegment;
}

namespace ksys::chm {
class Object;
}

namespace ksys::map {
class Rail;
}

namespace uking::ai {

/// The AI of the electric cable dungeon object: it keeps the two cable bodies at the ends of the
/// rail and registers the energized segment with the dungeon map.
class ElectricCable : public ksys::act::ai::Ai {
    SEAD_RTTI_OVERRIDE(ElectricCable, ksys::act::ai::Ai)
public:
    explicit ElectricCable(const InitArg& arg);
    ~ElectricCable() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;

private:
    // map_unit_param at offset 0x38
    const bool* mIsDisplayOnUI_m;   // 0x38
    ksys::chm::Object* mChemical0;  // 0x40
    ksys::chm::Object* mChemical1;  // 0x48
    ksys::map::Rail* mRail;         // 0x50
    /// The end of the cable that the "ElectricCable_0" body is attached to.
    sead::Vector3f mStartPos;  // 0x58
    /// The end of the cable that the "ElectricCable_1" body is attached to.
    sead::Vector3f mEndPos;     // 0x64
    aal::ShapeSegment* mShape;  // 0x70
    /// Reset on enter; no decompiled function reads it yet.
    bool mIsEnergized;  // 0x78
};
KSYS_CHECK_SIZE_NX150(ElectricCable, 0x80);

}  // namespace uking::ai
