#include "Game/Actor/AI/aiEnemyChemicalSelect.h"

#include "Game/Actor/actActorUtil.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actAiInlineParam.h"
#include "KingSystem/ActorSystem/actChemical.h"

namespace uking::ai {

EnemyChemicalSelect::EnemyChemicalSelect(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

// The original destructor is non-trivial because sead::SafeString's destructor is virtual there.
// Destroying the member explicitly keeps this destructor non-trivial, so the vtable pointer is
// stored just like in the original.
EnemyChemicalSelect::~EnemyChemicalSelect() {
    using sead::SafeString;
    mChmObjName_s.~SafeString();
}

bool EnemyChemicalSelect::init_(sead::Heap* heap) {
    if (mChmObjName_s.isEmpty())
        mChemical = mActor->getChemicalStuff();
    else
        mChemical =
            reinterpret_cast<ksys::act::Chemical*>(mActor->getChemicalObject(mChmObjName_s));
    return true;
}

// NON_MATCHING: the chemical type is zero-extended before it is passed to
// isChemicalStateActiveForType; this build passes the 32-bit value directly. Codegen only.
void EnemyChemicalSelect::enter_(ksys::act::ai::InlineParamPack* params) {
    const s32 type = uking::act::getGParamChemicalType(mActor);
    if (*mIsCheckActive_s == 0 || uking::act::isChemicalStateActiveForType(type, mChemical)) {
        switch (type) {
        case 1:
            changeChild("ファイア", params);
            return;
        case 2:
            changeChild("アイス", params);
            return;
        case 3:
            changeChild("エレキ", params);
            return;
        }
    }

    changeChild("ノーマル", params);
}

void EnemyChemicalSelect::calc_() {}

void EnemyChemicalSelect::leave_() {
    ksys::act::ai::Ai::leave_();
}

bool EnemyChemicalSelect::isFailed() const {
    if (mFlags.isOn(Flag::Failed))
        return true;
    return getCurrentChild()->isFailed();
}

bool EnemyChemicalSelect::isFinished() const {
    return getCurrentChild()->isFinished();
}

void EnemyChemicalSelect::loadParams_() {
    getStaticParam(&mIsCheckActive_s, "IsCheckActive");
    getStaticParam(&mChmObjName_s, "ChmObjName");
}

}  // namespace uking::ai
