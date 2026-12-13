#include "Game/Actor/AI/aiReferenceNPCViewWithDynAS.h"

#include <math/seadMathCalcCommon.h>

#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"
#include "KingSystem/ActorSystem/actActorUtil.h"
#include "KingSystem/ActorSystem/actAiInlineParam.h"
#include "KingSystem/Map/mapObject.h"
#include "KingSystem/Map/mapObjectLink.h"
#include "KingSystem/Physics/CharacterController/physCharacterController.h"
#include "KingSystem/Utils/MathUtil.h"

namespace uking::ai {

ReferenceNPCViewWithDynAS::ReferenceNPCViewWithDynAS(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

ReferenceNPCViewWithDynAS::~ReferenceNPCViewWithDynAS() = default;

bool ReferenceNPCViewWithDynAS::init_(sead::Heap* heap) {
    return ksys::act::ai::Ai::init_(heap);
}

// NON_MATCHING: pure codegen difference. The compiler assigns the NPC position, the key string and
// the parameter pack locals to different stack slots than the original and addresses some of them
// relative to the frame pointer; the code and behaviour are identical.
void ReferenceNPCViewWithDynAS::enter_(ksys::act::ai::InlineParamPack* params) {
    sead::Vector3f npc_pos;
    if (!getLinkedNpcPos(&npc_pos)) {
        ksys::act::ai::InlineParamPack pack;
        {
            sead::SafeString key("DynASKey");
            pack.addPointer(const_cast<char*>(mDynASKey_d.cstr()), key,
                            ksys::AIDefParamType::String, -1);
        }
        changeChild("待機", &pack);
        return;
    }

    if (isPosInViewAngle(npc_pos)) {
        ksys::act::ai::InlineParamPack pack;
        {
            sead::SafeString key("DynASKey");
            pack.addPointer(const_cast<char*>(mDynASKey_d.cstr()), key,
                            ksys::AIDefParamType::String, -1);
        }
        changeChild("待機", &pack);
        return;
    }

    changeToSpin(npc_pos);
}

// NON_MATCHING: pure codegen difference. The compiler places the block that stores the found NPC's
// position after the function epilogue instead of before the shared destructor block; the code and
// behaviour are identical.
bool ReferenceNPCViewWithDynAS::getLinkedNpcPos(sead::Vector3f* pos) {
    if (mLinkedNpc.hasProcInCalcState()) {
        ksys::act::ActorLinkConstDataAccess accessor;
        ksys::act::acquireActor(&mLinkedNpc, &accessor);
        accessor.getActorMtx().getTranslation(*pos);
        return true;
    }

    auto* map_object = mActor->getMapObject();
    if (!map_object)
        return false;

    auto* link_data = map_object->getLinkData();
    ksys::act::ActorLinkConstDataAccess accessor;
    if (!link_data)
        return false;

    // Copy the buffer so its pointer and size stay stable even if the loop body
    // ends up modifying the link data.
    const auto objects = link_data->mObjects;
    if (objects.size() < 1)
        return false;

    bool found = false;
    for (s32 i = 0; i < objects.size(); ++i) {
        auto* object = objects(i);
        if (!object)
            continue;

        object->getActorWithAccessor(accessor);
        if (ksys::act::isNPCProfile(accessor)) {
            accessor.linkAcquire(&mLinkedNpc);
            accessor.getActorMtx().getTranslation(*pos);
            found = true;
            break;
        }
    }

    return found;
}

// NON_MATCHING: pure codegen difference. The compiler keeps the forward direction across the
// character controller lookup in floating-point registers rather than general-purpose ones and
// pairs some of the vector stores; the computed values are identical.
bool ReferenceNPCViewWithDynAS::isPosInViewAngle(const sead::Vector3f& pos) {
    sead::Vector3f front_dir(mActor->getMtx()(0, 2), 0.0f, mActor->getMtx()(2, 2));
    front_dir.normalize();

    sead::Vector3f up_dir;
    if (auto* cc = mActor->getCharacterController()) {
        up_dir = -cc->mGravity;
        if (up_dir.normalize() < sead::Mathf::epsilon())
            up_dir = sead::Vector3f::ey;
    } else {
        up_dir = sead::Vector3f::ey;
    }

    sead::Vector3f dir = pos - mActor->getMtx().getTranslation();
    ksys::util::projectOnPlane(&dir, dir, up_dir);
    dir.y = 0.0f;
    dir.normalize();

    return front_dir.dot(dir) >= sead::Mathf::cos(*mTurnStartAngle_s);
}

void ReferenceNPCViewWithDynAS::changeToSpin(const sead::Vector3f& pos) {
    ksys::act::ai::InlineParamPack pack;
    // The key only has to live for the duration of the call that consumes it.
    {
        sead::SafeString key("DynASKey");
        pack.addPointer(const_cast<char*>(mDynASKey_d.cstr()), key, ksys::AIDefParamType::String,
                        -1);
    }
    pack.addVec3(pos, "TargetPos", -1);
    changeChild("回転", &pack);
}

// NON_MATCHING: pure codegen difference. The compiler assigns the NPC position, the key string and
// the parameter pack locals to different stack slots than the original and addresses some of them
// relative to the frame pointer; the code and behaviour are identical.
void ReferenceNPCViewWithDynAS::calc_() {
    auto* child = getCurrentChild();
    if (isCurrentChild("回転")) {
        sead::Vector3f npc_pos;
        if (getLinkedNpcPos(&npc_pos)) {
            getCurrentChild()->getDynamicParamImpl<sead::Vector3f>(
                &npc_pos, "TargetPos",
                &ksys::act::ai::ParamPack::setAITreeVariable<sead::Vector3f,
                                                             ksys::AIDefParamType::Vec3>);
        }

        if (child->isFinished() || child->isFailed()) {
            ksys::act::ai::InlineParamPack pack;
            {
                sead::SafeString key("DynASKey");
                pack.addPointer(const_cast<char*>(mDynASKey_d.cstr()), key,
                                ksys::AIDefParamType::String, -1);
            }
            changeChild("待機", &pack);
            return;
        }
    }

    if (*mCheckOnce_s && child->isChangeable() && isCurrentChild("待機")) {
        sead::Vector3f npc_pos;
        if (getLinkedNpcPos(&npc_pos) && !isPosInViewAngle(npc_pos))
            changeToSpin(npc_pos);
    }
}

void ReferenceNPCViewWithDynAS::leave_() {
    ksys::act::ai::Ai::leave_();
}

// NON_MATCHING: pure codegen difference. The compiler uses a different register assignment and
// hoists the address of one parameter member into a register before the first lookup; the code and
// behaviour are identical.
void ReferenceNPCViewWithDynAS::loadParams_() {
    getDynamicParam(&mDynASKey_d, "DynASKey");
    getStaticParam(&mTurnStartAngle_s, "TurnStartAngle");
    getStaticParam(&mCheckOnce_s, "CheckOnce");
    getDynamicParam(&mDynASKey_d, "DynASKey");
}

bool ReferenceNPCViewWithDynAS::isFailed() const {
    return getCurrentChild()->isFailed();
}

bool ReferenceNPCViewWithDynAS::isFinished() const {
    if (isCurrentChild("待機"))
        return getCurrentChild()->isFinished();
    return false;
}

}  // namespace uking::ai
