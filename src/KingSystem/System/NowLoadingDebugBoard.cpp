#include "KingSystem/System/NowLoadingDebugBoard.h"

#include <gfx/seadCamera.h>
#include <prim/seadSafeString.h>

#include "Game/Actor/Player/actPlayerBase.h"
#include "Game/Actor/Player/actPlayerInfo.h"
#include "Game/Scene/GameSceneStatus.h"
#include "KingSystem/Camera/CameraMgr.h"
#include "KingSystem/Terrain/terrain.h"

namespace uking {

// NON_MATCHING: the three board-name temporaries each use one more stack slot than the original
// and the member stores are scheduled differently; the same members are initialised with the same
// values.
NowLoadingDebugBoard::NowLoadingDebugBoard() {
    mFreeList.setWork(mPool, sizeof(Entry), 2);
    mCapacity = 2;

    {
        sead::SafeString name;
        name = "NowLoading";
    }
    {
        sead::SafeString name;
        name = "NowLoading_effect1";
    }
    {
        sead::SafeString name;
        name = "NowLoading_effect2";
    }
}

// NON_MATCHING: the front entry and its position are kept in different registers from the
// original's, and the entry lookup is scheduled after the player lookup; same calls, conditions and
// values.
void NowLoadingDebugBoard::calc(CalcArg* arg, CalcParam* param) {
    switch (mState) {
    case 0:
        if (mList.size() == 0) {
            if (arg)
                arg->mStep = 0;
            return;
        }

        mState = 1;
        if (arg)
            arg->mStep = 1;
        return;

    case 1: {
        Entry* entry = mList.front();

        if (auto* player = act::PlayerInfo::instance()->getPlayer_()) {
            player->getMtx().m[0][3] = entry->mPos.x;
            player->getMtx().m[1][3] = entry->mPos.y;
            player->getMtx().m[2][3] = entry->mPos.z;
            static_cast<ksys::act::Actor*>(player)->setMtx(player->getMtx(), true, true);
            player->onMtxUpdated();
        }

        auto* camera = ksys::CameraMgr::instance()->getLookAtCamera();
        camera->setPos(entry->mPos);
        sead::Vector3f look_vec;
        camera->getLookVectorByMatrix(&look_vec);
        camera->setAt(entry->mPos - look_vec);
        camera->updateViewMatrix();

        ksys::terrainSetCameraLookAtPos(entry->mPos);
        mState = 2;
        if (arg)
            arg->mStep = 3;
        return;
    }

    case 2:
        drawNowLoadingDebugText(this);

        if (GameSceneStatus::instance()->isTitleMonitoringOrDemo()) {
            auto* camera = ksys::CameraMgr::instance()->getLookAtCamera();
            sead::FixedSafeString<256> name;
            if (!ksys::isResourceLoadDone(camera->getPos(), name)) {
                if (arg)
                    arg->mStep = 4;
                return;
            }
        }

        mState = 3;
        if (arg)
            arg->mStep = 5;
        return;

    case 3:
        if (sead::ListNode* node = mList.frontNode()) {
            auto* entry = reinterpret_cast<Entry*>(
                sead::PtrUtil::addOffset(node, -offsetof(Entry, mListNode)));
            if (entry) {
                mList.erase(node);
                entry->reset();
                mFreeList.free(entry);
            }
        }

        mState = 0;
        if (arg)
            arg->mStep = 7;
        return;
    }
}

}  // namespace uking
