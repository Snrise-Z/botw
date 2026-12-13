#pragma once

#include <prim/seadSafeString.h>
#include "KingSystem/ActorSystem/actAiBehavior.h"
#include "KingSystem/Physics/System/physContactPointInfo.h"
#include "KingSystem/Physics/physDefines.h"

namespace uking::behavior {

/// Disables contact with a configurable physics layer while the behavior is active.
class DisableContactLayer : public ksys::act::ai::Behavior {
    SEAD_RTTI_OVERRIDE(DisableContactLayer, ksys::act::ai::Behavior)
public:
    explicit DisableContactLayer(const InitArg& arg);
    ~DisableContactLayer() override;

    bool init_(sead::Heap* heap) override;
    void enter() override;
    void calc() override;
    void leave() override;
    void loadParams() override;

private:
    /// Registered as a contact point callback so contacts with the disabled layer are ignored.
    class ContactCallback : public ksys::phys::ContactPointInfo::ContactCallback {
    public:
        bool invoke(ksys::phys::ContactPointInfo::ShouldDisableContact* should_disable,
                    const ksys::phys::ContactPointInfo::Event& event) override;

        /* 0x08 */ ksys::phys::ContactLayer mLayer;
    };
    KSYS_CHECK_SIZE_NX150(ContactCallback, 0x10);

    /* 0x28 */ const bool* mIgnoreContactPoint{};
    /* 0x30 */ sead::SafeString mLayerName;
    /* 0x40 */ ContactCallback mContactCallback;
    /* 0x50 */ ksys::phys::ContactLayer mContactLayer;
};
KSYS_CHECK_SIZE_NX150(DisableContactLayer, 0x58);

}  // namespace uking::behavior
