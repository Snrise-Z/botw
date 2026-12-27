#include "Game/Actor/actMessage3DText.h"

#include "Game/UI/uiUtils.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorUtil.h"
#include "KingSystem/System/UI/euiMessageString.h"

namespace uking::act {

Message3DText::Message3DText() = default;
Message3DText::~Message3DText() = default;

void Message3DText::init(ksys::act::Actor* actor, bool shout) {
    mActor = actor;

    if (!actor) {
        if (shout)
            mMessageSet.format("ShoutMsg/Shout_");
        else
            mMessageSet.format("EventFlowMsg/");
        mBalloonUpToDate = true;
        return;
    }

    sead::SafeString group;
    if (actor->getName() == "Npc_HiddenKorokGround" || actor->getName() == "Npc_HiddenKorokFly") {
        group = "Npc_HiddenKorok";
    } else {
        ksys::act::getSameGroupActorName(&group, actor);
    }

    if (shout)
        mMessageSet.format("ShoutMsg/Shout_%s", group.cstr());
    else
        mMessageSet.format("EventFlowMsg/%s", group.cstr());

    mBalloonUpToDate = true;
}

void Message3DText::set(const sead::SafeString& label, f32 duration) {
    if (!mActor || !mBalloonUpToDate)
        return;

    eui::MessageString message;
    if (uking::ui::getMessage(mMessageSet, label, message) != 0)
        return;

    mBalloonUpToDate = false;
    mTimer.reset(duration);
    mLabel = label;
}

}  // namespace uking::act
