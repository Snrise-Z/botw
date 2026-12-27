#include "Game/Actor/AI/aiGanonBeastWeakPointXLinkHandle.h"

#include <xlink2/xlink2Util.h>

namespace uking {

GanonBeastWeakPointXLinkHandle::~GanonBeastWeakPointXLinkHandle() {
    killAndFadeHandles(mEntries);
}

// NON_MATCHING: Clang advances by the entry stride instead of multiplying an index and
// hoists the log strings and addresses of the XLink offset bounds out of the loop.
void GanonBeastWeakPointXLinkHandle::killAndFadeHandles(Entries& entries) {
    for (auto& entry : entries) {
        if (entry.weak_point_idx < 0)
            continue;
        entry.weak_point_idx = -1;

        auto& elink = entry.effect.mELink;
        auto* visual = elink.getEvent();
        if (visual && visual->getCreateId() == u32(elink.getCreateId())) {
            auto* user = visual->getUserInstance();
            user->checkAndErrorCallInCalc(
                "HandleELink::kill(%s)",
                xlink2::solveOffset<char>(visual->getAssetCallTable()->keyNamePos));
            user->printLogFadeOrKill(
                elink.getEvent(), "HandleELink::kill(%s)",
                xlink2::solveOffset<char>(elink.getEvent()->getAssetCallTable()->keyNamePos));
            elink.getEvent()->kill();
        }

        auto& slink = entry.effect.mSLink;
        auto* sound = slink.getEvent();
        if (sound && sound->getCreateId() == u32(slink.getCreateId())) {
            auto* user = sound->getUserInstance();
            user->checkAndErrorCallInCalc(
                "HandleSLink::fade(%s)",
                xlink2::solveOffset<char>(sound->getAssetCallTable()->keyNamePos));
            user->printLogFadeOrKill(
                slink.getEvent(), "HandleSLink::fade(%s)",
                xlink2::solveOffset<char>(slink.getEvent()->getAssetCallTable()->keyNamePos));
            slink.getEvent()->fade(-1);
        }
    }
}

}  // namespace uking
