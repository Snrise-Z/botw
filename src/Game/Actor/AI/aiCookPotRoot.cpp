#include "Game/Actor/AI/aiCookPotRoot.h"

#include <math/seadMathCalcCommon.h>
#include <math/seadMatrix.h>
#include <math/seadVector.h>

#include "Game/AOC/aocHardModeManager.h"
#include "Game/Actor/Area/AreaLocationMgr.h"
#include "Game/Actor/Player/actPlayerInfo.h"
#include "Game/Event/eventDemoCall.h"
#include "Game/UI/uiPauseMenuDataMgr.h"
#include "KingSystem/ActorSystem/Attention/actAttention.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorUtil.h"
#include "KingSystem/ActorSystem/actChemical.h"
#include "KingSystem/Utils/Thread/Message.h"
#include "KingSystem/World/worldEnvMgr.h"
#include "KingSystem/World/worldManager.h"

namespace uking::ai {

namespace {

/// Disables the attention clients that let the player cook on the pot.
void disableCookAttClients(ksys::act::Actor* actor) {
    ksys::act::disableAttClient(actor, "Cook");
    ksys::act::disableAttClient(actor, "KillTime");
}

}  // namespace

CookPotRoot::CookPotRoot(const InitArg& arg) : ksys::act::ai::Ai(arg), mAreaSender(mActor) {}

CookPotRoot::~CookPotRoot() {
    mCookIngredients.freeBuffer();
}

// NON_MATCHING
bool CookPotRoot::init_(sead::Heap* heap) {
    auto* ingredients =
        new (heap, std::nothrow) sead::FixedSafeString<64>[CookingMgr::NumIngredientsMax];
    mCookIngredients.setBuffer(CookingMgr::NumIngredientsMax, ingredients);
    if (!mCookIngredients.isBufferReady()) {
        return false;
    }
    if (*mInitBurnState_m) {
        // TODO
    }
    mActor->getChemicalStuff();
    mAreaSender.mPayload.data.link.reset();
    return true;
}

void CookPotRoot::enter_(ksys::act::ai::InlineParamPack* params) {
    if (mCurrentCookResultHolder_a) {
        auto* holder = static_cast<AITreeVariableBase**>(mCurrentCookResultHolder_a);
        if (!*holder)
            *holder = &mCookResultHolder;
    }

    if (mHasFinishedCookItem) {
        mIsCooking = false;
        mHasFinishedCookItem = false;
    }

    disableCookAttClients(mActor);

    if (auto* chemical = mActor->getChemicalStuff();
        chemical != nullptr && chemical->mElementState == ksys::act::ElementState::Burning) {
        auto* actor = mActor;
        ksys::act::enableAttClient(actor, "Cook");
        ksys::act::enableAttClient(actor, "KillTime");
        actor->emitBasicSigOn();
        changeChild("着火", nullptr);
    } else {
        auto* actor = mActor;
        ksys::act::disableAttClient(actor, "Cook");
        ksys::act::disableAttClient(actor, "KillTime");
        actor->emitBasicSigOff();
        changeChild("待機", nullptr);
    }

    updatePlayerNearIgnitedStateMaybe();
}

// NON_MATCHING: the address of the message sender is computed before the payload lock is acquired
// instead of after the lock is released. The calls and the order of the atomic operations are
// identical.
void CookPotRoot::leave_() {
    if (!isActorDeletedOrDeleting() && !isActorGoingBackToRootAi() && mIsPlayerNear) {
        mIsPlayerNear = false;

        auto& payload = mAreaSender.mPayload;
        payload.lock.lock();
        payload.entering = false;
        payload.lock.unlock();

        mAreaSender.sendMessage(*AreaLocationMgr::instance()->getMessageTransceiverId(), true);
    }

    if (!isActorGoingBackToRootAi()) {
        if (mCurrentCookResultHolder_a) {
            auto* holder = static_cast<AITreeVariableBase**>(mCurrentCookResultHolder_a);
            if (*holder == &mCookResultHolder)
                *holder = nullptr;
        }
    }
}

void CookPotRoot::loadParams_() {
    getMapUnitParam(&mInitBurnState_m, "InitBurnState");
    getAITreeVariable(&mCurrentCookResultHolder_a, "CurrentCookResultHolder");
}

// NON_MATCHING: the cached basic signal state is masked into a boolean value before it is tested,
// so the branch tests the whole value against zero instead of the low bit of the value returned by
// checkBasicSig. The calls and the control flow are identical.
void CookPotRoot::calc_() {
    if (mHasFinishedCookItem)
        return;

    if (mIsCooking) {
        auto& cook_item = mCookResultHolder.mCookItem;
        mHasFinishedCookItem = event::callCookingDemo(mActor, &cook_item, &cook_item);
        return;
    }

    if (mHasPlacementLinkForBasicSig) {
        const bool basic_sig_on = mActor->checkBasicSig();
        if (basic_sig_on != mBasicSigOn) {
            if (auto* chemical = mActor->getChemicalStuff()) {
                if (basic_sig_on) {
                    if (chemical->mElementState != ksys::act::ElementState::Burning)
                        chemical->setElementState(0, 2, false, true, false);
                } else if (chemical->mElementState == ksys::act::ElementState::Burning) {
                    chemical->resetElementState();
                }
            }
            mBasicSigOn = basic_sig_on;
        }
    }

    // The original evaluates the current child here even though the result is unused.
    getCurrentChild();

    bool ignited = false;
    if (auto* chemical = mActor->getChemicalStuff())
        ignited = chemical->mElementState == ksys::act::ElementState::Burning;

    if (ignited) {
        if (isCurrentChild("待機")) {
            auto* actor = mActor;
            ksys::act::enableAttClient(actor, "Cook");
            ksys::act::enableAttClient(actor, "KillTime");
            actor->emitBasicSigOn();
            changeChild("着火", nullptr);
        }
    } else if (isCurrentChild("着火")) {
        auto* actor = mActor;
        ksys::act::disableAttClient(actor, "Cook");
        ksys::act::disableAttClient(actor, "KillTime");
        actor->emitBasicSigOff();
        changeChild("待機", nullptr);
    }

    updatePlayerNearIgnitedStateMaybe();
}

// NON_MATCHING: the two horizontal distance components are assigned to opposite floating-point
// registers. The arithmetic, comparisons and calls are identical.
void CookPotRoot::updatePlayerNearIgnitedStateMaybe() {
    const bool was_near = mIsPlayerNear;

    bool near = false;
    if (isCurrentChild("着火")) {
        const sead::Vector3f& player_pos = uking::act::getPlayerPosition();
        const sead::Vector3f& pos = mActor->getMtx().getTranslation();
        const f32 dy = pos.y - player_pos.y;
        if (sead::Mathf::abs(dy) < 1.0f) {
            const f32 dx = pos.x - player_pos.x;
            const f32 dz = pos.z - player_pos.z;
            near = sead::Mathf::sqrt(dx * dx + dz * dz) < 2.5f;
        }
    }

    if (was_near == near)
        return;

    // The state changed, so the cached flag is simply toggled.
    const bool near_now = !mIsPlayerNear;
    mIsPlayerNear = near_now;

    auto& payload = mAreaSender.mPayload;
    payload.lock.lock();
    payload.entering = near_now;
    payload.lock.unlock();

    mAreaSender.sendMessage(*AreaLocationMgr::instance()->getMessageTransceiverId(), true);
}

// NON_MATCHING
bool CookPotRoot::handleMessage_(const ksys::Message& message) {
    if (message.getType().value == (u32)ksys::act::AttActionCode::Cook) {
        // 着火: "ignition" or "on fire"
        // This is checking if the pot is lit.
        if (isCurrentChild("着火")) {
            // TODO: sub_7100EDC4B8
            // TODO: PlayerCarryBoxMgr class
            // PlayerCarryBoxMgr handles carried items.
            // This needs to check if the player is targeting the pot.
            if (true /* TODO */) {
                if (!mIsCooking) {
                    mIsCooking = true;

                    const int num_ingredients = 5;  // TODO
                    auto* cooking_mgr = CookingMgr::instance();

                    cooking_mgr->resetArgCookData(mCookArg, mCookIngredients, num_ingredients,
                                                  mCookResultHolder.mCookItem);

                    CookingMgr::BoostArg boost_arg{.always_boost = false,
                                                   .enable_random_boost = true};

                    if (ksys::world::Manager::instance()->getEnvMgr()->isInBloodMoonTimeRange()) {
                        boost_arg.always_boost = true;
                    }

                    if (cooking_mgr->cook(mCookArg, mCookResultHolder.mCookItem, boost_arg)) {
                        if (const auto* hard_mode_manager = aoc::HardModeManager::instance()) {
                            if (hard_mode_manager->checkFlag(
                                    aoc::HardModeManager::Flag::EnableHardMode)) {
                                if (hard_mode_manager->isHardModeChangeOn(
                                        aoc::HardModeManager::HardModeChange::NerfHpRestore)) {
                                    hard_mode_manager->nerfHpRestore(
                                        &mCookResultHolder.mCookItem.life_recover);
                                }
                            }
                        }
                        if (true /* TODO: callCookingDemo */) {
                            ui::PauseMenuDataMgr::instance()->removeGrabbedItems();
                            cooking_mgr->setCookItem(mCookResultHolder.mCookItem);
                            mHasFinishedCookItem = true;
                            return true;
                        }
                        mIsCooking = false;
                        mHasFinishedCookItem = false;
                        // TODO
                    } else {
                        mIsCooking = false;
                        mHasFinishedCookItem = false;
                        // TODO
                    }
                }
            }
        }
    }

    if (message.getType().value != (u32)ksys::act::AttActionCode::KillTime) {
        return false;
    }

    // TODO: callDemo007_1
    return isCurrentChild("着火");
}

}  // namespace uking::ai
