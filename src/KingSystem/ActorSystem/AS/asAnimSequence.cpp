#include "KingSystem/ActorSystem/AS/asAnimSequence.h"

namespace ksys::as {

void updateSequence(void* model, void* anim, void* scene);

SEAD_SINGLETON_DISPOSER_IMPL(AnimSequence)

AnimSequence::~AnimSequence() {}

void AnimSequence::init(sead::Heap* heap) {
    mSequences = new (heap) Sequence[0x100];

    mModel = new (heap) u8;
    mASList = nullptr;

    mHolder = new (heap) SequenceHolder;

    KingEditor::instance()->registerComponent(this);
}

void AnimSequence::drawScene(void* scene) {
    if ((mFlags & 1) == 0)
        return;
    if (!mASList)
        return;
    if (!mModel)
        return;

    updateSequence(mModel, mASList, scene);
}

}  // namespace ksys::as
