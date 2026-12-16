#include "Game/Actor/Action/actionForkASTrgWeaponDrop.h"
#include <prim/seadFormatPrint.h>
#include <prim/seadSafeString.h>
#include "Game/Actor/AI/aiUtil.h"

namespace uking::action {

ForkASTrgWeaponDrop::ForkASTrgWeaponDrop(const InitArg& arg) : ksys::act::ai::Action(arg) {}

ForkASTrgWeaponDrop::~ForkASTrgWeaponDrop() = default;

bool ForkASTrgWeaponDrop::init_(sead::Heap* heap) {
    return ksys::act::ai::Action::init_(heap);
}

void ForkASTrgWeaponDrop::enter_(ksys::act::ai::InlineParamPack* params) {
    mFlags.set(Flag::Changeable);
}

void ForkASTrgWeaponDrop::leave_() {
    ksys::act::ai::Action::leave_();
}

// NON_MATCHING: the inline print formatter of this build reserves a 0x40-byte format-mark buffer
// while the original reserves 0x20 bytes (the formatter never writes more than 0x20 bytes into
// it), so the stack frame is 0x20 bytes larger; the flush call also re-materialises the address of
// the formatter instead of reusing the pointer returned by the format-string operator. The
// parameter names that are built and the parameters that are read are identical.
void ForkASTrgWeaponDrop::loadParams_() {
    sead::FixedSafeString<32> name;
    for (u32 i = 0; i < 4; ++i) {
        {
            sead::StringCutOffPrintFormatter formatter(&name);
            formatter << "WeaponIdx%d", i + 1;
            formatter.flush();
        }
        getStaticParam(&mWeaponIdx_s[i], name);
    }
    getStaticParam(&mIsKeepRemind_s, "IsKeepRemind");
}

void ForkASTrgWeaponDrop::calc_() {
    if (uking::ai::checkASTriggerEvent(mActor, 70, nullptr, 0, 0))
        dropWeaponsBySlot();
}

}  // namespace uking::action
