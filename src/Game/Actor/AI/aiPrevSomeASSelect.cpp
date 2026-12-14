#include "Game/Actor/AI/aiPrevSomeASSelect.h"

#include <prim/seadFormatPrint.h>

#include "KingSystem/ActorSystem/AS/ASList.h"
#include "KingSystem/ActorSystem/actActor.h"

namespace sead {

// The decompiled sead library only declares PrintFormatter::operator, but the game inlines it.
// Provide the definition so that the original code generation can be reproduced.
inline PrintFormatter &PrintFormatter::operator,(u32 value) {
    char buf[0x40];
    if (proceedToFormatMark_(buf))
        out(value, buf[0] == 0 ? nullptr : buf, mPrintOutput);
    return *this;
}

}  // namespace sead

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
    const sead::SafeString& name = getActor()->getASList()->x_1(*mTargetBone_s, *mSeqBank_s);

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

// NON_MATCHING: sead models PrintFormatter::out as a non-static member function, so the formatted
// value is passed in a different argument register, and the inlined formatting buffer changes the
// stack layout and register allocation. The logic is identical.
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
