#include "Game/Actor/Area/actAreaManagement.h"

#include <basis/seadNew.h>
#include <heap/seadHeap.h>

#include "Game/Actor/Area/actAreaActor.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"
#include "KingSystem/ActorSystem/actBaseProcJob.h"
#include "KingSystem/Map/mapObject.h"
#include "KingSystem/Map/mapObjectLink.h"
#include "KingSystem/Physics/System/physCollisionInfo.h"
#include "KingSystem/Physics/System/physContactPointInfo.h"
#include "KingSystem/ksys.h"

namespace uking::act {

AreaManagement::AreaManagement(const CreateArg& arg) : Actor(arg) {
    mJobHandlers[int(ksys::act::JobType::PreCalc)] = nullptr;
    mJobHandlers[int(ksys::act::JobType::Calc1)] = nullptr;
}

AreaManagement::~AreaManagement() = default;

AreaManagement* AreaManagement::construct(const CreateArg& arg, sead::Heap* heap) {
    return new (heap, std::nothrow) AreaManagement(arg);
}

void AreaManagement::onEnterCalcInit() {
    mMapObject->stubbed(false);
    mHasContact = false;
    mIsWatchingNpc = false;

    if (isActorObserverTagWatchingNpc(this)) {
        mIsWatchingNpc = true;
        mWaitTimer = getId() % 10;
    }
}

// NON_MATCHING: the spawn check and the contact point begin/end iterator are laid out in a
// different order, so the wait flag and the iterator temporary are materialised differently;
// the logic and all calls are identical.
void AreaManagement::onJobPush2_(ksys::act::JobType type) {
    if (type == ksys::act::JobType::Calc2) {
        if (!mIsSpawned && ksys::isGenStage()) {
            // The actors managed by this actor cannot be created yet; refresh and try again
            // on the next Calc2 job.
            if (!mIsSpawned)
                refreshState();
        } else {
            if (!mIsSpawned)
                mIsSpawned = true;

            // While an NPC observer tag is being watched, only refresh every 10 Calc2 jobs.
            bool can_update = true;
            if (mIsWatchingNpc) {
                if (mWaitTimer != 0)
                    --mWaitTimer;
                if (mWaitTimer == 0)
                    mWaitTimer = 10;
                else
                    can_update = false;
            }

            mNumSpawnableActors = 0;
            deleteIfPlacementStuff();

            auto* link_data = mMapObject ? mMapObject->getLinkData() : nullptr;
            if (link_data) {
                const bool had_contact = mHasContact;
                mHasContact = false;

                bool any_deleted = false;
                bool has_contact_layers = false;
                ksys::act::ActorLinkConstDataAccess accessor;
                auto& links = link_data->mLinksOther.links;
                for (s32 i = 0; i < links.size(); ++i) {
                    const ksys::map::ObjectLink& link = links[i];
                    if (link.type != ksys::map::MapLinkDefType::AreaCol)
                        continue;

                    auto* obj = link.other_obj;
                    if (!obj)
                        continue;

                    if (!obj->shouldSkipSpawn())
                        ++mNumSpawnableActors;

                    obj->getActorWithAccessor(accessor);
                    any_deleted |= accessor.isDeletedOrDeleting();
                    has_contact_layers |= AreaActor::isContactLayersEnabled(accessor);

                    auto* collision = AreaActor::getCollisionInfoMaybe(accessor);
                    if (collision && !collision->getCollidingBodies().isEmpty()) {
                        mHasContact = true;
                    } else {
                        auto* info = AreaActor::getContactPointInfoMaybe(accessor);
                        if (info && info->getNumContactPoints() != 0 &&
                            info->begin() != info->end())
                            mHasContact = true;
                    }
                }

                if (any_deleted ||
                    !mSpecialJobTypesMaskOverride.isOnBit(int(ksys::act::JobType::Calc2))) {
                    refreshState();
                } else if (has_contact_layers) {
                    if (mHasContact) {
                        if (can_update)
                            refreshState();
                    } else if (had_contact) {
                        refreshState();
                    }
                } else if (mHasContact || had_contact) {
                    refreshState();
                }
            }
        }

        if (!isSpecialJobType(ksys::act::JobType::Calc2))
            decrementSkipJobPushTimer();
    }

    shouldSkipJobPush(type);
}

void AreaManagement::postSensorCalc() {
    mActorFlags2Prev = mActorFlags2;
}

int AreaManagement::getCalcTiming() {
    return 2;
}

}  // namespace uking::act
