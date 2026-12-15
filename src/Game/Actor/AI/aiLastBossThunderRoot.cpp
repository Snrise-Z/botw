#include "Game/Actor/AI/aiLastBossThunderRoot.h"

#include <math/seadMatrix.h>
#include <prim/seadRuntimeTypeInfo.h>

#include "KingSystem/ActorSystem/actActor.h"

namespace uking::ai {

LastBossThunderRoot::LastBossThunderRoot(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

LastBossThunderRoot::~LastBossThunderRoot() = default;

bool LastBossThunderRoot::init_(sead::Heap* heap) {
    return ksys::act::ai::Ai::init_(heap);
}

void LastBossThunderRoot::enter_(ksys::act::ai::InlineParamPack* params) {
    changeChild("予兆");
    mIsModelBound = false;
}

void LastBossThunderRoot::leave_() {
    ksys::act::ai::Ai::leave_();
}

void LastBossThunderRoot::calc_() {
    if (mIsModelBound) {
        if (!mProcLink.hasProc()) {
            changeChild("削除");
            return;
        }
    } else {
        auto* parent = mActor->getConnectedCalcParent();
        if (sead::IsDerivedFrom<ksys::act::BaseProc>(parent)) {
            if (!mProcLink.hasProc())
                mProcLink.acquire(parent, false);
        }

        if (mProcLink.hasProc()) {
            mModelBindInfo.getLink() = mProcLink;
            ksys::act::ActorBind& bind = mModelBindInfo;
            bind.resetKey(&bind.getLink());
            mModelBindInfo.mMtx = sead::Matrix34f(sead::Matrix33f::ident, sead::Vector3f::zero);
            mModelBindInfo.mBindType = 3;
            mActor->setModelBindInfo(&mModelBindInfo);
            mIsModelBound = true;
        }
    }

    auto* child = getCurrentChild();
    if (child->isFinished() || child->isFailed()) {
        if (isCurrentChild("予兆")) {
            mActor->resetConnectedCalcParent(false);
            changeChild("攻撃発生");
        } else if (isCurrentChild("攻撃発生")) {
            changeChild("削除");
        }
    }
}

void LastBossThunderRoot::loadParams_() {}

}  // namespace uking::ai
