#include "Game/Actor/AI/aiTargetInAreaSelect.h"

#include "KingSystem/ActorSystem/actAiInlineParam.h"

namespace uking::ai {

TargetInAreaSelect::TargetInAreaSelect(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

TargetInAreaSelect::~TargetInAreaSelect() = default;

bool TargetInAreaSelect::init_(sead::Heap* heap) {
    return ksys::act::ai::Ai::init_(heap);
}

void TargetInAreaSelect::enter_(ksys::act::ai::InlineParamPack* params) {
    if (isTargetInArea()) {
        ksys::act::ai::InlineParamPack pack;
        addChildParams(&pack);
        changeChild("エリア内", &pack);  // "Inside area"
    } else {
        ksys::act::ai::InlineParamPack pack;
        addChildParams(&pack);
        changeChild("エリア外", &pack);  // "Outside area"
    }
}

void TargetInAreaSelect::calc_() {
    auto* child = getCurrentChild();
    if (child->isFinished() || child->isFailed()) {
        if (child->isFinished())
            setFinished();
        else
            setFailed();
    }

    if (*mOption_s == 0 || !child->isChangeable())
        return;

    // The case order matches the original function's block layout.
    switch (*mOption_s) {
    case 3:
        if (isCurrentChild("エリア内")) {
            if (!isTargetInArea()) {
                ksys::act::ai::InlineParamPack pack;
                addChildParams(&pack);
                changeChild("エリア外", &pack);
            }
        } else if (isTargetInArea()) {
            ksys::act::ai::InlineParamPack pack;
            addChildParams(&pack);
            changeChild("エリア内", &pack);
        }
        break;
    case 2:
        if (isCurrentChild("エリア内") && !isTargetInArea()) {
            ksys::act::ai::InlineParamPack pack;
            addChildParams(&pack);
            changeChild("エリア外", &pack);
        }
        break;
    case 1:
        if (isCurrentChild("エリア外") && isTargetInArea()) {
            ksys::act::ai::InlineParamPack pack;
            addChildParams(&pack);
            changeChild("エリア内", &pack);
        }
        break;
    }
}

void TargetInAreaSelect::leave_() {
    ksys::act::ai::Ai::leave_();
}

void TargetInAreaSelect::loadParams_() {
    getStaticParam(&mOption_s, "Option");
}

void TargetInAreaSelect::addChildParams(ksys::act::ai::InlineParamPack* params) {}

void TargetInAreaSelect::addTargetPosToChildParams(ksys::act::ai::InlineParamPack* params) {}

}  // namespace uking::ai
