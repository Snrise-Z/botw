#include "Game/Actor/Action/actionMessageSenderGiveUpPosOnNavMesh.h"

namespace uking::action {

void* MessageSenderGiveUpPosOnNavMesh::getUserData() {
    return &mPayload;
}

}  // namespace uking::action
