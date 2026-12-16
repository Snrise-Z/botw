#include "Game/Actor/AI/aiPrevSomeASSelect.h"

#include <prim/seadFormatPrint.h>

#include "KingSystem/ActorSystem/AS/ASList.h"
#include "KingSystem/ActorSystem/actActor.h"

namespace uking::ai {

PrevSomeASSelect::PrevSomeASSelect(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

PrevSomeASSelect::~PrevSomeASSelect() {
    // Explicitly destroy the string members; the compiler otherwise elides the vtable pointer
    // update that the original destructor performs.
    for (auto& name : mASName)
        name.sead::SafeStringBase<char>::~SafeStringBase();
}

bool PrevSomeASSelect::isFailed() const {
    return getCurrentChild()->isFailed();
}

bool PrevSomeASSelect::isFinished() const {
    return getCurrentChild()->isFinished();
}

bool PrevSomeASSelect::init_(sead::Heap* heap) {
    return ksys::act::ai::Ai::init_(heap);
}

void PrevSomeASSelect::enter_(ksys::act::ai::InlineParamPack* params) {
    const sead::SafeString& name =
        getActor()->getASList()->getCurrentASName(*mTargetBone_s, *mSeqBank_s);

    for (s32 i = 0; i < 6; ++i) {
        if (mASName[i] == name) {
            changeChild("該当", params);
            return;
        }
    }

    changeChild("非該当", params);
}

void PrevSomeASSelect::calc_() {}

void PrevSomeASSelect::leave_() {
    ksys::act::ai::Ai::leave_();
}

// NON_MATCHING: the inlined formatting buffer changes the stack layout and register allocation;
// the call into PrintFormatter::out itself matches the original. The logic is identical.
void PrevSomeASSelect::loadParams_() {
    getStaticParam(&mSeqBank_s, "SeqBank");
    getStaticParam(&mTargetBone_s, "TargetBone");

    for (u32 i = 0; i < 6; ++i) {
        sead::FixedSafeString<64> name;
        sead::StringCutOffPrintFormatter formatter(&name);
        formatter << "ASName%d", i;
        formatter.flush();
        getStaticParam(&mASName[i], name);
    }
}

}  // namespace uking::ai
