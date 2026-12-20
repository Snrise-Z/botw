#pragma once

#include "Game/Actor/AI/aiMessageReceiverLifted.h"
#include "KingSystem/ActorSystem/actAiAi.h"

namespace uking::ai {

class Lifted : public ksys::act::ai::Ai {
public:
    static const sead::RuntimeTypeInfo::Interface* getRuntimeTypeInfoStatic() {
        static const sead::RuntimeTypeInfo::Derive<ksys::act::ai::Ai> typeInfo;
        return &typeInfo;
    }

    // Expanded from SEAD_RTTI_OVERRIDE with always_inline: the original inlines this helper into
    // both Lifted's and its derived classes' RTTI helpers, which also keeps the RTTI helpers of
    // derived classes such as StalHeadLifted matching.
    __attribute__((always_inline)) static bool
    checkDerivedRuntimeTypeInfoStatic(const sead::RuntimeTypeInfo::Interface* typeInfo) {
        const sead::RuntimeTypeInfo::Interface* clsTypeInfo = Lifted::getRuntimeTypeInfoStatic();
        if (typeInfo == clsTypeInfo)
            return true;

        return ksys::act::ai::Ai::checkDerivedRuntimeTypeInfoStatic(typeInfo);
    }

    SEAD_RTTI_CHECKDERIVEDRUNTIMETYPEINFO_OVERRIDE(Lifted)

    const sead::RuntimeTypeInfo::Interface* getRuntimeTypeInfo() const override {
        return getRuntimeTypeInfoStatic();
    }

public:
    explicit Lifted(const InitArg& arg);
    ~Lifted() override;

    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void calc_() override;
    void leave_() override;
    bool handleMessage_(ksys::Message const& message) override;
    void loadParams_() override;

protected:
    /// Tells the "投擲" (thrown) child to throw this actor along @a direction.
    /// @param is_shoot_by_player whether the actor was thrown by the player.
    void changeToHurlChild(const sead::Vector3f& direction, bool is_shoot_by_player);

    // static_param at offset 0x38
    const bool* mIsGetItem_s{};
    /// Cleared when the AI is entered. No code in the binary reads this field, so the value it is
    /// meant to hold is unknown; it is only kept to preserve the class layout.
    /* 0x40 */ u32 _40{};
    /// Set while the actor waits to be carried: the "待機" child is running and the actor has a
    /// connected calc parent, but its carried state still says it is not carried yet. Cleared
    /// when the AI is entered. No code in the binary reads this field.
    /* 0x44 */ bool mIsWaitingToBeCarried{};
    /// Receives the "lifted" message sent by the actor that picked this actor up.
    /* 0x48 */ MessageReceiverLifted mReceiver;
    /// Only zero-initialised by the constructor; no code in the binary reads or writes it, so the
    /// value it is meant to hold is unknown; it is only kept to preserve the class layout.
    /* 0x90 */ u32 _90{};
};
KSYS_CHECK_SIZE_NX150(Lifted, 0x98);

}  // namespace uking::ai
