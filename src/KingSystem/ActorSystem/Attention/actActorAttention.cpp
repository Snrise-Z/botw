#include "KingSystem/ActorSystem/Attention/actActorAttention.h"

#include <basis/seadNew.h>
#include <new>
#include "KingSystem/ActorSystem/Attention/actAttClient.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorParam.h"
#include "KingSystem/Resource/Actor/resResourceAttClient.h"

namespace ksys::act {

ActorAttention::~ActorAttention() {
    if (mClients) {
        delete[] mClients;
        mClients = nullptr;
        mNumClients = 0;
    }
}

s32 ActorAttention::getNumClients() {
    return mNumClients;
}

AttClient* ActorAttention::getClientByIdx(s32 idx) const {
    if (static_cast<u32>(idx) >= static_cast<u32>(mNumClients))
        return nullptr;
    return &mClients[idx];
}

// NON_MATCHING: instruction scheduling, register allocation and the order of the client count/
// buffer stores differ; the checks, allocations and calls are the same.
ActorAttention* ActorAttention::make(const InitArg& arg) {
    if (!arg.actor || !arg.actor_param || !arg.heap)
        return nullptr;

    res::AttClientList* att_client_list = arg.actor_param->getRes().mAttClientList;
    if (!att_client_list)
        return nullptr;

    auto* instance = new (arg.heap, 8) ActorAttention;
    if (!instance)
        return nullptr;

    instance->mAttClientList = att_client_list;
    instance->mActor = arg.actor;

    const s32 num_clients = att_client_list->getClients().size();
    if (num_clients >= 1) {
        instance->mClients = new (arg.heap, 8, std::nothrow) AttClient[num_clients];
        if (!instance->mClients) {
            delete instance;
            return nullptr;
        }
        instance->mNumClients = num_clients;
    }

    AttClient* client = instance->mClients;
    const s32 num = instance->mNumClients;
    for (s32 i = 0; i < num; ++i, ++client) {
        if (!client->init(instance->mActor, &att_client_list->getClients()[i], arg.heap)) {
            delete instance;
            return nullptr;
        }
    }

    if (instance->mAttClientList && instance->mActor && instance->mAttClientList->isForceEdit()) {
        const sead::SafeString& node = instance->mAttClientList->getAttPos().node.ref();
        if (!node.isEmpty()) {
            if (auto* model = instance->mActor->getModel())
                instance->mBoneKey.search(model, node);
        }
    }

    instance->init();
    return instance;
}

}  // namespace ksys::act
