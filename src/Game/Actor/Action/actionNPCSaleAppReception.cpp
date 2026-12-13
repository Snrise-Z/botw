#include "Game/Actor/Action/actionNPCSaleAppReception.h"

#include "Game/Actor/actActorUtil.h"
#include "KingSystem/GameData/gdtManager.h"

namespace uking::action {

NPCSaleAppReception::NPCSaleAppReception(const InitArg& arg) : ksys::act::ai::Action(arg) {}

NPCSaleAppReception::~NPCSaleAppReception() = default;

bool NPCSaleAppReception::init_(sead::Heap* heap) {
    mHeap = heap;
    return true;
}

void NPCSaleAppReception::enter_(ksys::act::ai::InlineParamPack* params) {
    if (auto* gdm = ksys::gdt::Manager::instance())
        gdm->setBool(false, "Shop_IsDecide");

    mCounter = 0;
}

// NON_MATCHING: the stack frame is 16 bytes smaller and the boolean conditions are combined with a
// different branch layout; the logic is identical.
void NPCSaleAppReception::calc_() {
    uking::act::dampHorizontalLinearVelocity(getActor(), -sead::Vector3f::ey, 0.0f);
    uking::act::reduceAngularVelocityByRatio(getActor(), 0.0f);

    if (mCounter >= 2) {
        auto* gdm = ksys::gdt::Manager::instance();
        if (!gdm)
            return;

        s32 screen_type = -1;
        bool decide = false;
        if (!gdm->getParam().get().getBuffer()->getS32IfCopied(&screen_type, "Shop_ScreenType",
                                                               false, true)) {
            if (!gdm->getParam().get().getBool(&decide, "Shop_DecideTrig"))
                return;
            if (!decide)
                return;

            gdm->setBool(true, "Shop_IsDecide");

            s32 item_state = 0;
            if (gdm->getParam().get().getS32(&item_state, "Shop_ItemState"))
                gdm->setS32(item_state, "Shop_CurrentItemState");

            const char* item_name;
            if (gdm->getParam().get().getStr64(&item_name, "Shop_SelectItemName"))
                gdm->setStr64(item_name, "Shop_SelectItemNameJpn");
        }

        setFinished();
    } else {
        ++mCounter;
    }
}

}  // namespace uking::action
