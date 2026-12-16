#include "Game/Actor/Action/actionBasicSignalBossAwakeSleep.h"

#include <prim/seadSafeString.h>

#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"
#include "KingSystem/Event/evtManager.h"
#include "KingSystem/GameData/gdtManager.h"
#include "KingSystem/Map/mapObject.h"
#include "KingSystem/Map/mapObjectLink.h"

namespace uking::action {

BasicSignalBossAwakeSleep::BasicSignalBossAwakeSleep(const InitArg& arg)
    : BasicSignalEnemyNotice(arg), mSleepSender(*getActor()), mAwakeSender(*getActor()) {}

BasicSignalBossAwakeSleep::~BasicSignalBossAwakeSleep() = default;

bool BasicSignalBossAwakeSleep::init_(sead::Heap* heap) {
    return BasicSignalEnemyNotice::init_(heap);
}

void BasicSignalBossAwakeSleep::enter_(ksys::act::ai::InlineParamPack* params) {
    BasicSignalEnemyNotice::enter_(params);

    mCountdown = 3;
    mBasicSigOnPending = false;

    if (mBasicSigOn) {
        wakeUpLinkedActors();
        mActor->emitBasicSigOn();
        return;
    }

    if (isAnyLinkedActorInStateCalc()) {
        // Some linked actor is active: tell every linked actor the boss is asleep.
        if (auto* map_obj = mActor->getMapObject()) {
            if (auto* link_data = map_obj->getLinkData()) {
                auto& objs = link_data->mObjects;
                ksys::map::Object** objects = objs.getBufferPtr();
                for (s32 i = 0, n = objs.size(); i < n; ++i) {
                    ksys::act::ActorLinkConstDataAccess acc;
                    objects[i]->getActorWithAccessor(acc);
                    mSleepSender.sendMessage(*acc.getMessageTransceiverId(), true);
                }
            }
        }
        return;
    }

    mActor->emitBasicSigOff();
}

void BasicSignalBossAwakeSleep::leave_() {
    mActor->emitBasicSigOff();
    BasicSignalEnemyNotice::leave_();
}

void BasicSignalBossAwakeSleep::loadParams_() {
    BasicSignalEnemyNotice::loadParams_();
}

void BasicSignalBossAwakeSleep::onBasicSigOn() {
    mActor->requestUpdate();
    mBasicSigOnPending = true;
}

void BasicSignalBossAwakeSleep::onBasicSigOff() {
    mActor->requestUpdate();
}

void BasicSignalBossAwakeSleep::wakeUpLinkedActors() {
    auto* map_obj = mActor->getMapObject();
    if (!map_obj)
        return;

    auto* link_data = map_obj->getLinkData();
    if (!link_data)
        return;

    auto& objs = link_data->mObjects;
    ksys::map::Object** objects = objs.getBufferPtr();
    for (s32 i = 0, n = objs.size(); i < n; ++i) {
        ksys::act::ActorLinkConstDataAccess accessor;
        objects[i]->getActorWithAccessor(accessor);
        if (accessor.isStateSleep()) {
            sead::Matrix34f home_mtx;
            ksys::act::acc::getHomeMtx(accessor, &home_mtx);
            accessor.setProperties(home_mtx, nullptr, nullptr, nullptr, false, 6, -1);
        } else {
            mAwakeSender.sendMessage(*accessor.getMessageTransceiverId(), true);
        }
    }
}

inline bool BasicSignalBossAwakeSleep::isAnyLinkedActorInStateCalc() {
    auto* map_obj = mActor->getMapObject();
    if (!map_obj)
        return false;

    auto* link_data = map_obj->getLinkData();
    if (!link_data)
        return false;

    auto& objs = link_data->mObjects;
    ksys::map::Object** objects = objs.getBufferPtr();
    for (s32 i = 0, n = objs.size(); i < n; ++i) {
        ksys::act::ActorLinkConstDataAccess accessor;
        objects[i]->getActorWithAccessor(accessor);
        if (accessor.isStateCalc())
            return true;
    }
    return false;
}

inline bool BasicSignalBossAwakeSleep::isAnyLinkedActorNotInStateCalc() {
    auto* map_obj = mActor->getMapObject();
    if (!map_obj)
        return false;

    auto* link_data = map_obj->getLinkData();
    if (!link_data)
        return false;

    auto& objs = link_data->mObjects;
    ksys::map::Object** objects = objs.getBufferPtr();
    for (s32 i = 0, n = objs.size(); i < n; ++i) {
        ksys::act::ActorLinkConstDataAccess accessor;
        objects[i]->getActorWithAccessor(accessor);
        if (!accessor.isStateCalc())
            return true;
    }
    return false;
}

void BasicSignalBossAwakeSleep::calc_() {
    BasicSignalEnemyNotice::calc_();

    if (ksys::evt::Manager::instance()->hasActiveEvent()) {
        mActor->requestUpdate();
        return;
    }

    if (mBasicSigOn) {
        // If a linked "Assassin_Senior" is waiting to be revived, clear its revival flag so that it
        // is not recreated when the boss wakes up again.
        if (auto* map_obj = mActor->getMapObject()) {
            if (auto* link_data = map_obj->getLinkData()) {
                auto& objs = link_data->mObjects;
                ksys::map::Object** objects = objs.getBufferPtr();
                for (s32 i = 0, n = objs.size(); i < n; ++i) {
                    sead::FormatFixedSafeString<128> name(objects[i]->getUnitConfigName());
                    if (name.findIndex("Assassin_Senior") == -1)
                        continue;

                    if (objects[i]->checkRevivalFlag(ksys::map::ActorData::Flag::RevivalEnable)) {
                        auto* mgr = ksys::gdt::Manager::instance();
                        if (mgr) {
                            bool value = false;
                            mgr->getParam().get().getBool(&value, "AssassinBoss_TreasureBoxCreate");
                            if (!value)
                                objects[i]->setRevivalFlagValueIf(
                                    ksys::map::ActorData::Flag::RevivalEnable, false);
                        }
                    }
                    break;
                }
            }
        }

        if (mBasicSigOnPending || isAnyLinkedActorNotInStateCalc()) {
            wakeUpLinkedActors();
            mActor->emitBasicSigOn();
            mActor->requestUpdate();
            mCountdown = 3;
        } else if (mCountdown >= 0) {
            --mCountdown;
            mActor->requestUpdate();
        }
    } else {
        if (isAnyLinkedActorInStateCalc()) {
            if (auto* map_obj = mActor->getMapObject()) {
                if (auto* link_data = map_obj->getLinkData()) {
                    auto& objs = link_data->mObjects;
                    ksys::map::Object** objects = objs.getBufferPtr();
                    for (s32 i = 0, n = objs.size(); i < n; ++i) {
                        ksys::act::ActorLinkConstDataAccess accessor;
                        objects[i]->getActorWithAccessor(accessor);
                        mSleepSender.sendMessage(*accessor.getMessageTransceiverId(), true);
                    }
                }
            }
            mActor->requestUpdate();
            mCountdown = 3;
        } else {
            if (mCountdown >= 0) {
                --mCountdown;
                mActor->requestUpdate();
            }
            mActor->emitBasicSigOff();
        }
    }

    mBasicSigOnPending = false;
}

}  // namespace uking::action
