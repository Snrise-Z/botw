#include "Game/Actor/Action/actionAirOctaMgr.h"

#include "Game/Actor/System/actObjBoardWoodTriangleUserTag.h"
#include "Game/Actor/actActorUtil.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"
#include "KingSystem/ActorSystem/actLodState.h"
#include "KingSystem/Map/mapObject.h"
#include "KingSystem/Map/mapObjectLink.h"
#include "KingSystem/Physics/RigidBody/physRigidBody.h"

namespace uking::action {

// NON_MATCHING: the member initialisation is scheduled in a different order and the compiler
// uses a different mix of stores to zero the message ring elements; codegen only.
AirOctaMgr::AirOctaMgr(const InitArg& arg)
    : ksys::act::ai::Action(arg), mSetParentActor(*getActor()) {}

// NON_MATCHING: the inlined MessageReceiverEnemyNotice destructor recomputes the address of the
// sender link instead of keeping it in a register (pure register allocation difference).
AirOctaMgr::~AirOctaMgr() {
    delete[] mOctaActorLinks;
    mOctaActorLinks = nullptr;
    mOctaActorCount = 0;
}

bool AirOctaMgr::init_(sead::Heap* heap) {
    mActor->getDrawDistanceFlags().setBit(1);

    if (mActor) {
        if (auto* obj = mActor->getMapObject()) {
            if (auto* link_data = obj->getLinkData()) {
                if (const s32 count = link_data->mObjects.size(); count > 0) {
                    auto* links = new (heap, 8, std::nothrow) OctaActorLink[count];
                    if (links) {
                        mOctaActorCount = count;
                        mOctaActorLinks = links;
                    }
                }
            }
        }
    }

    return true;
}

// NON_MATCHING: the loop over the map objects and the surrounding calls differ only in register
// allocation and instruction scheduling; the logic is identical.
void AirOctaMgr::enter_(ksys::act::ai::InlineParamPack* params) {
    mStartPosition = mActor->getMtx().getTranslation();

    mActor->setFlag(ksys::act::Actor::ActorFlag::IsStandable, true);

    if (auto* lod = mActor->getLodState())
        lod->getFlags26().set(0x4);

    if (auto* obj = mActor->getMapObject()) {
        if (auto* link_data = obj->getLinkData()) {
            auto* board_obj = ksys::act::findLinkReferenceObj(mActor, "", "Board", nullptr);

            if (board_obj) {
                ksys::act::ActorLinkConstDataAccess accessor;
                board_obj->getActorWithAccessor(accessor);
                accessor.setThisActorAsParent(mActor, false);
                accessor.linkAcquire(&mBoardLink);

                mSetParentActor.mPayload.mLock.lock();
                mSetParentActor.mPayload.mProcLink = mBoardLink;
                mSetParentActor.mPayload.mLock.unlock();

                mSetParentActor.sendMessage(*mActor->getMesTransceiverId(), false);
            }

            const s32 num_objects = link_data->mObjects.size();
            for (s32 i = 0; i < num_objects && i < mOctaActorCount; ++i) {
                auto* linked_obj = link_data->mObjects[i];
                if (!linked_obj || linked_obj == board_obj)
                    continue;

                ksys::act::ActorLinkConstDataAccess accessor;
                linked_obj->getActorWithAccessor(accessor);
                if (accessor.linkAcquire(&mOctaActorLinks[i].mProcLink)) {
                    if (linked_obj->getFlags0().isOn(ksys::map::Object::Flag0::RevivalLink))
                        mOctaActorLinks[i].mIsRevivalLink = true;
                    else
                        ++mData.mOctaCount;
                    ++mData.mTotalOctaCount;
                }
            }
        }
    }

    if (auto* awareness = mActor->getAwareness()) {
        awareness->enable();
        awareness->mSightFilterMask = 1;
        awareness->mSensorFilterMask |= 0x400;
    }

    if (!*mReactHorn_m)
        mFlags |= 1;

    updateBoardState();

    if (mData.mTotalOctaCount >= 3 && mData.mOctaCount <= 2) {
        auto* msg = mMessages.getNext();
        msg->mData = &mData;
        msg->mMessageKind = 0xc;
        msg->mParam = 3;
        msg->mValue = 10.0f;

        for (s32 i = 0; i < mOctaActorCount; ++i) {
            ksys::act::ActorLinkConstDataAccess accessor;
            if (ksys::act::acquireActor(&mOctaActorLinks[i].mProcLink, &accessor))
                mActor->sendMessageMaybe(*accessor.getMessageTransceiverId(),
                                         ksys::MessageType(0x080000c8), msg, false);
        }
    }
}

void AirOctaMgr::leave_() {
    ksys::act::ai::Action::leave_();
}

void AirOctaMgr::loadParams_() {
    getStaticParam(&mLeaveDistance_s, "LeaveDistance");
    getStaticParam(&mLeaveDownY_s, "LeaveDownY");
    getStaticParam(&monGraundEscapeDist_s, "onGraundEscapeDist");
    getStaticParam(&mPlayerLostTime_s, "PlayerLostTime");
    getMapUnitParam(&mMoveDis_m, "MoveDis");
    getMapUnitParam(&mReactHorn_m, "ReactHorn");
}

// NON_MATCHING: register allocation differs and the compiler places the reciprocal of the octa
// count at a different point in the water flow calculation; the logic is identical.
bool AirOctaMgr::updateBoardState() {
    if (mFlags & 4) {
        if (mData.mOctaCount <= 0)
            mActor->deleteLater(ksys::act::BaseProc::DeleteReason::Normal);
        return false;
    }

    auto* board = sead::DynamicCast<ksys::act::Actor>(mBoardLink.getProc(nullptr, mActor));
    if (!board) {
        mFlags |= 4;

        auto* msg = mMessages.getNext();
        msg->mData = &mData;
        msg->mMessageKind = 5;

        for (s32 i = 0; i < mOctaActorCount; ++i) {
            ksys::act::ActorLinkConstDataAccess accessor;
            if (ksys::act::acquireActor(&mOctaActorLinks[i].mProcLink, &accessor))
                mActor->sendMessageMaybe(*accessor.getMessageTransceiverId(),
                                         ksys::MessageType(0x080000c8), msg, false);
        }
        return false;
    }

    if (auto* lod = board->getLodState()) {
        if (lod->getFlags8().isOn(0x40))
            return false;
    }

    f32 max_y = -10000.0f;
    if (mData.mOctaCount != 0) {
        for (s32 i = 0; i < mOctaActorCount; ++i) {
            if (mOctaActorLinks[i].mIsRevivalLink)
                continue;

            ksys::act::ActorLinkConstDataAccess accessor;
            if (ksys::act::acquireActor(&mOctaActorLinks[i].mProcLink, &accessor)) {
                const f32 y = accessor.getActorMtx().getTranslation().y;
                if (y > max_y)
                    max_y = y;
            }
        }
    }
    mData.mMaxOctaY = max_y;

    updateBoardContacts();

    if (auto* body = board->getMainBody()) {
        if (auto* tag =
                sead::DynamicCast<uking::act::ObjBoardWoodTriangleUserTag>(body->getUserTag())) {
            if (board->getInWater()) {
                const f32 inv_total = 1.0f / mData.mTotalOctaCount;
                const f32 rate = body->getWaterFlowEffectiveRate();
                const f32 mass = body->getMass();
                f32 factor = rate * mass * 4.0f;
                factor *= tag->mWaterFlowRate;
                factor *= inv_total;
                mData.mBoardVelocity = tag->mWaterFlowDirection;
                mData.mBoardVelocity *= factor;
            } else {
                mData.mBoardVelocity = sead::Vector3f::zero;
            }
        }
    }

    mData.mIsInWater = (mFlags >> 3) & 1;
    mData.mIsUnderwater = (mFlags >> 5) & 1;

    auto* msg = mMessages.getNext();
    msg->mData = &mData;
    msg->mMessageKind = 1;

    for (s32 i = 0; i < mOctaActorCount; ++i) {
        ksys::act::ActorLinkConstDataAccess accessor;
        if (ksys::act::acquireActor(&mOctaActorLinks[i].mProcLink, &accessor))
            mActor->sendMessageMaybe(*accessor.getMessageTransceiverId(),
                                     ksys::MessageType(0x080000c8), msg, false);
    }

    return true;
}

// NON_MATCHING: the ring buffer's next-slot computation and the surrounding register allocation
// differ (the same slots and messages are produced); the logic is identical.
void AirOctaMgr::sendOctaMessages() {
    if (!(mFlags & 1))
        return;
    mFlags &= ~1u;

    if (!(mFlags & 2))
        return;

    f32 move_dis = 0.0f;
    if (*mReactHorn_m)
        move_dis = *mMoveDis_m;

    auto* msg = mMessages.getNext();
    msg->mData = &mData;
    msg->mMessageKind = 2;
    msg->mParam = 3;
    msg->mValue = move_dis;

    for (s32 i = 0; i < mOctaActorCount; ++i) {
        ksys::act::ActorLinkConstDataAccess accessor;
        if (ksys::act::acquireActor(&mOctaActorLinks[i].mProcLink, &accessor))
            mActor->sendMessageMaybe(*accessor.getMessageTransceiverId(),
                                     ksys::MessageType(0x080000c8), msg, false);
    }

    if (move_dis != 0.0f) {
        auto* board = sead::DynamicCast<ksys::act::Actor>(mBoardLink.getProc(nullptr, mActor));
        bool send = true;
        if (board) {
            if (auto* lod = board->getLodState()) {
                if (lod->getFlags10().isOn(0x40))
                    send = false;
            }
        }

        if (send && !(mFlags & 0x80)) {
            auto* board_msg = mOnBoardMessages.getNext();
            board_msg->mMessageKind = 1;
            board_msg->mValue = 4;
            board_msg->mOnBoard = true;

            for (s32 i = 0; i < mOctaActorCount; ++i) {
                ksys::act::ActorLinkConstDataAccess accessor;
                if (ksys::act::acquireActor(&mBoardLink, &accessor))
                    mActor->sendMessageMaybe(*accessor.getMessageTransceiverId(),
                                             ksys::MessageType(0x080000c8), board_msg, false);
            }
            mFlags |= 0x80;
        }
    }

    mFlags &= ~2u;
}

void AirOctaMgr::calc_() {
    mFlags &= ~0x80u;

    if (updateBoardState()) {
        if (auto* awareness = mActor->getAwareness()) {
            updateOctaAwareness(awareness);
            updateOctaLeaveDistance(awareness);
            updateHungActorHeight(awareness);
        }
        sendOctaMessages();
        updateOctaAutoPlacement();
    }
}

}  // namespace uking::action
