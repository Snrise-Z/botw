#include "Game/Actor/Action/actionAscendingCurrent.h"

#include <aal/Shape.h>
#include <aal/SoundSource.h>
#include <aal/SpatialCalculator.h>
#include <xlink2/xlink2AssetExecutorSLink.h>
#include <xlink2/xlink2EventELink.h>
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/Sound/sndEnvSoundChannel.h"

namespace uking::action {

namespace {

aal::SoundSource* getWindSource(xlink2::HandleSLink& handle) {
    auto* event = ksys::snd::env::getChannelEvent(handle);
    if (!event)
        return nullptr;
    auto* executor = event->getAliveAssetExecutor();
    return executor ? executor->getHandle()->getSoundSource() : nullptr;
}

void detachWindShape(xlink2::HandleSLink& handle) {
    if (auto* source = getWindSource(handle)) {
        if (auto* calculator = source->getSpatialCalculator())
            calculator->detachShape(true);
    }
}

void setEffectTransform(xlink2::HandleELink& handle, const sead::Matrix34f& matrix,
                        const sead::Vector3f& size) {
    auto* event = handle.getEvent();
    if (!event || event->getCreateId() != u32(handle.getCreateId()))
        return;
    auto& param = static_cast<xlink2::EventELink*>(event)->getDelayEmitParam();
    param.matrix34f = matrix;
    param.scale = size;
    param.flag1.setBit(3);
}

}  // namespace

AscendingCurrent::AscendingCurrent(const InitArg& arg) : ksys::act::ai::Action(arg) {}

AscendingCurrent::~AscendingCurrent() {
    detachWindShape(mWindSoundHandle);
    if (mShape) {
        mShape->destroy();
        mShape = nullptr;
    }
    mWindBox.deactivate(false);
}

bool AscendingCurrent::hasUpdateForPreDeleteCb() {
    return true;
}

bool AscendingCurrent::updateForPreDelete() {
    return mWindBox.updateForPreDelete();
}

bool AscendingCurrent::init_(sead::Heap* heap) {
    return ksys::act::ai::Action::init_(heap);
}

void AscendingCurrent::enter_(ksys::act::ai::InlineParamPack* params) {
    ksys::act::ai::Action::enter_(params);
}

void AscendingCurrent::updateWindBoxAndEffect() {
    sead::Matrix34f matrix;
    getCurrentMtx(&matrix);
    sead::Vector3f size;
    getCurrentSize(&size);

    sead::Vector3f direction;
    matrix.getBase(direction, 1);
    direction.normalize();
    const auto center = matrix.getTranslation() + direction * (size.y * 0.5f);
    matrix.setTranslation(center);
    mWindBox.setDirection(direction);
    mWindBox.setTransform(matrix);
    mWindBox.setExtents(size);

    // Only the effect on the support app stays upright as the current tilts.
    if (mActor->getName() == "Obj_SupportApp_Wind") {
        sead::Matrix34f upright;
        upright.makeT(matrix.getTranslation());
        setEffectTransform(mEffectHandle, upright, size);
    } else {
        setEffectTransform(mEffectHandle, matrix, size);
    }

    if (mShape) {
        mShape->setPosition(center);
        mShape->setRotate(matrix);
        mShape->setVector(size);
    }
}

void AscendingCurrent::calc_() {
    ksys::act::ai::Action::calc_();
}

void AscendingCurrent::leave_() {
    detachWindShape(mWindSoundHandle);
    ksys::snd::env::fadeChannel(mWindSoundHandle);
    auto* event = mEffectHandle.getEvent();
    if (event && event->getCreateId() == u32(mEffectHandle.getCreateId())) {
        auto* user = event->getUserInstance();
        user->checkAndErrorCallInCalc(
            "HandleELink::fade(%s)",
            xlink2::solveOffset<char>(event->getAssetCallTable()->keyNamePos));
        user->printLogFadeOrKill(
            mEffectHandle.getEvent(), "HandleELink::fade(%s)",
            xlink2::solveOffset<char>(mEffectHandle.getEvent()->getAssetCallTable()->keyNamePos));
        mEffectHandle.getEvent()->fade(-1);
    }
    mWindBox.deactivate(false);
}

void AscendingCurrent::activateCurrent() {
    mWindBox.activate();
}

void AscendingCurrent::loadParams_() {
    getStaticParam(&mWindSpeed_s, "WindSpeed");
}

void AscendingCurrent::getCurrentSize(sead::Vector3f* out) {
    *out = mActor->getScale() * 2.0f;
}

void AscendingCurrent::getCurrentMtx(sead::Matrix34f* out) {
    mActor->getHomeMtx(out);
}

}  // namespace uking::action
