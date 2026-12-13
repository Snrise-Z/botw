#include "KingSystem/World/worldElementUpdraft.h"

#include <xlink2/xlink2AssetExecutorSLink.h>
#include <xlink2/xlink2Event.h>
#include <xlink2/xlink2EventSLink.h>
#include <xlink2/xlink2UserInstance.h>
#include <xlink2/xlink2Util.h>

#include "aal/Handle.h"
#include "aal/Shape.h"
#include "aal/SoundSource.h"
#include "aal/SpatialCalculator.h"

namespace ksys::world {

ElementUpdraft::~ElementUpdraft() {
    _68 = false;
    _69 = false;

    {
        auto* event = mELink.getEvent();
        if (event != nullptr && event->getCreateId() == u32(mELink.getCreateId())) {
            auto* user = event->getUserInstance();
            user->checkAndErrorCallInCalc(
                "HandleELink::fade(%s)",
                xlink2::solveOffset<char>(event->getAssetCallTable()->keyNamePos));
            user->printLogFadeOrKill(
                mELink.getEvent(), "HandleELink::fade(%s)",
                xlink2::solveOffset<char>(mELink.getEvent()->getAssetCallTable()->keyNamePos));
            mELink.getEvent()->fade(-1);
            mELink.reset();
        }
    }

    {
        auto* event = static_cast<xlink2::EventSLink*>(mSLink.getEvent());
        if (event != nullptr && event->getCreateId() == u32(mSLink.getCreateId())) {
            auto* executor = event->getAliveAssetExecutor();
            if (executor != nullptr) {
                // xlink2::Handle shares aal::Handle's layout; the game's HandleSLink derives from
                // aal::Handle, but the trimmed xlink2 header models it as xlink2::Handle.
                auto* handle = executor->getHandle();
                auto* sound_source = reinterpret_cast<aal::Handle*>(handle)->getSoundSource();
                if (sound_source != nullptr) {
                    auto* calculator = sound_source->getSpatialCalculator();
                    if (calculator != nullptr)
                        calculator->detachShape(true);
                }
            }
        }
    }

    {
        auto* event = mSLink.getEvent();
        if (event != nullptr && event->getCreateId() == u32(mSLink.getCreateId())) {
            auto* user = event->getUserInstance();
            user->checkAndErrorCallInCalc(
                "HandleSLink::fade(%s)",
                xlink2::solveOffset<char>(event->getAssetCallTable()->keyNamePos));
            user->printLogFadeOrKill(
                mSLink.getEvent(), "HandleSLink::fade(%s)",
                xlink2::solveOffset<char>(mSLink.getEvent()->getAssetCallTable()->keyNamePos));
            mSLink.getEvent()->fade(-1);
        }
    }

    if (mShape != nullptr) {
        mShape->destroy();
        mShape = nullptr;
    }
}

}  // namespace ksys::world
