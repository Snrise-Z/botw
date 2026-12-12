#include "KingSystem/ActorSystem/AS/asAnimSequence.h"

namespace ksys::as {

void updateSequence(void* model, void* anim, void* scene);

SEAD_SINGLETON_DISPOSER_IMPL(AnimSequence)

AnimSequence::~AnimSequence() {}

void AnimSequence::init(sead::Heap* heap) {
    mSequences = new (heap) Sequence[0x100];

    _68 = new (heap) u8;
    _70 = nullptr;

    mHolder = new (heap) SequenceHolder;

    KingEditor::instance()->registerComponent(this);
}

void AnimSequence::drawScene(void* scene) {
    if ((mFlags & 1) == 0)
        return;
    if (!_70)
        return;
    if (!_68)
        return;

    updateSequence(_68, _70, scene);
}

}  // namespace ksys::as
