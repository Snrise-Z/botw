#pragma once

#include "KingSystem/ActorSystem/actAiAction.h"
#include "KingSystem/Physics/System/physContactPointInfo.h"

namespace uking::action {

class EventDisableContactIdle : public ksys::act::ai::Action {
    SEAD_RTTI_OVERRIDE(EventDisableContactIdle, ksys::act::ai::Action)
public:
    explicit EventDisableContactIdle(const InitArg& arg);
    ~EventDisableContactIdle() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;

    /// Registered as a contact point callback; requests that contacts with the layers selected by
    /// mContactLayerMask are disabled.
    class ContactCallback : public ksys::phys::ContactPointInfo::ContactCallback {
    public:
        bool invoke(ksys::phys::ContactPointInfo::ShouldDisableContact* should_disable,
                    const ksys::phys::ContactPointInfo::Event& event) override;

        /// The contact layers whose contacts should be disabled.
        sead::BitFlag32 mContactLayerMask{0xfffff8bf};  // 0x08
    };
    KSYS_CHECK_SIZE_NX150(ContactCallback, 0x10);

    // dynamic_param at offset 0x20
    int* mContactType_d{};  // 0x20

    /// The contact point info installed while the actor is idle.
    ksys::phys::ContactPointInfo* mContactPointInfo{};  // 0x28
    /// The contact point info that was installed before, to be restored on leave.
    ksys::phys::ContactPointInfo* mPrevContactPointInfo{};  // 0x30

    ContactCallback mCallback;  // 0x38
};
KSYS_CHECK_SIZE_NX150(EventDisableContactIdle, 0x48);

}  // namespace uking::action
