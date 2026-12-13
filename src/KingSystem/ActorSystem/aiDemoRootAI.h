#pragma once

#include "KingSystem/ActorSystem/actAiAi.h"

namespace ksys::act::ai {

class DemoRootAI : public Ai {
    SEAD_RTTI_OVERRIDE(DemoRootAI, Ai)
public:
    explicit DemoRootAI(const InitArg& arg);
    ~DemoRootAI() override;

    bool init_(sead::Heap* heap) override;
    void enter_(InlineParamPack* params) override;
    void calc_() override;
    void leave_() override;
    bool handleMessage_(const Message& message) override;
    bool handleAck_(const MessageAck& message) override;
    bool initChildren(const AIDefSet& set, sead::Heap* heap) override;
    void loadParams_() override;
    void getCurrentName(sead::BufferedSafeString* name, ActionBase* last) const override;

    /// Returns the raw flags seen in the previous frame.
    u16 getPrevFlags() const { return mPrevFlags.getDirect(); }

private:
    enum class Flag : u16 {
        BasicSigOn = 0x1,
        BasicSigOff = 0x2,
        VisibleOff = 0x4,
        Idling = 0x8,
    };

    /// Applies pending demo state changes. Not decompiled yet.
    void updateDemo();

    // 0x38
    sead::Buffer<ActionBase*> mChildren;
    // 0x48
    sead::TypedBitFlag<Flag> mFlags;
    // 0x4a
    sead::TypedBitFlag<Flag> mPrevFlags;
};
KSYS_CHECK_SIZE_NX150(DemoRootAI, 0x50);

}  // namespace ksys::act::ai
