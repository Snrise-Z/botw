#pragma once

#include <math/seadMatrix.h>
#include <math/seadVector.h>

#include "Game/Actor/AI/aiMessageReceiverPriestBossCloneBulletThrow.h"
#include "Game/Actor/AI/aiPriestBoss.h"
#include "Game/Actor/Action/actionMessageSenderPriestBossCloneCtrl.h"
#include "KingSystem/ActorSystem/actAiAi.h"
#include "KingSystem/ActorSystem/actBaseProcLink.h"
#include "KingSystem/System/Timer.h"
#include "KingSystem/Utils/Types.h"

namespace uking::ai {

class PriestBossCloneBulletRoot : public PriestBoss {
    SEAD_RTTI_OVERRIDE(PriestBossCloneBulletRoot, PriestBoss)
public:
    explicit PriestBossCloneBulletRoot(const InitArg& arg);
    ~PriestBossCloneBulletRoot() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;
    bool handleMessage_(const ksys::Message& message) override;

protected:
    void calc_() override;

private:
    /// Builds @a mtx from the horizontal direction @a dir and the position @a pos. Only the X and
    /// Z components of @a dir are used; if the resulting direction is vertical or zero, the
    /// actor's own rotation is used instead.
    void makeMtxFromHorizontalDirAndPos(sead::Matrix34f& mtx, const sead::Vector3f& dir,
                                        const sead::Vector3f& pos);

    // aitree_variable at offset 0x40
    void* mPriestBossMetaAIUnit_a{};
    // 0x48: counts down until the clone is put to sleep
    ksys::Timer mTimer;
    // 0x58: the bullet whose actor supplies the next move position
    ksys::act::BaseProcLink mBulletLink;
    // 0x68: receives the "clone bullet throw" message (0x080000d4)
    MessageReceiverPriestBossCloneBulletThrow mMessageReceiver;
    // 0xe0: sends the "clone ctrl" message (0x080000d5) back to the meta AI unit
    action::MessageSenderPriestBossCloneCtrl mMessageSender;
    // 0x118
    bool mIsOnGround{};
};
KSYS_CHECK_SIZE_NX150(PriestBossCloneBulletRoot, 0x120);

}  // namespace uking::ai
