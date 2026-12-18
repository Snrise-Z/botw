#include "Game/Scene/TitleStage.h"

#include <heap/seadHeap.h>

#include "Game/Scene/StageArg.h"
#include "Game/Scene/title.h"

namespace uking {

/// Set while the title stage is loaded; the demo/scene code checks it before tearing the stage
/// down.
bool sIsTitleStageAlive = false;

TitleStage::TitleStage() = default;

TitleStage::~TitleStage() {
    sIsTitleStageAlive = false;
    mHeap->destroy();
}

void TitleStage::setReceiverEnabled(StageReceiver* receiver, StageReceiver* /*source*/) {
    receiver->setEnabled(true);
}

}  // namespace uking
