#pragma once

#include "Game/Actor/Action/actionAirOctaWoodBridgeUserTag.h"
#include "Game/Actor/Action/actionLinkPool.h"
#include "KingSystem/ActorSystem/actAiAction.h"
#include "KingSystem/ActorSystem/actBaseProcLink.h"
#include "KingSystem/Utils/Types.h"

namespace uking::action {

class AirOctaWoodBridge : public ksys::act::ai::Action {
    SEAD_RTTI_OVERRIDE(AirOctaWoodBridge, ksys::act::ai::Action)
public:
    explicit AirOctaWoodBridge(const InitArg& arg);
    ~AirOctaWoodBridge() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;

private:
    /// Acquires the objects that this actor is linked to through constraint links.
    void collectLinkedObjectProcs();

    // 0x20
    AirOctaWoodBridgeUserTag mUserTag;
    // 0x38: impulse that was applied to the bridge, used to tell when it has to give way.
    f32 mImpulse = 0.0f;
    // 0x40: links to the objects that are linked to the bridge through constraint links.
    LinkPool<ksys::act::BaseProcLink, 2> mLinks;
    // 0x90: time that has to pass before the bridge is allowed to give way.
    f32 mTimer = 3.0f;
    // 0x94: set once the bridge has given way.
    bool mGaveWay = false;
};
KSYS_CHECK_SIZE_NX150(AirOctaWoodBridge, 0x98);

}  // namespace uking::action
