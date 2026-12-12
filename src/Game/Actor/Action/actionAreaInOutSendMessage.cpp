#include "Game/Actor/Action/actionAreaInOutSendMessage.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"

namespace uking::action {

AreaInOutSendMessage::AreaInOutSendMessage(const InitArg& arg) : AreaActionBase(arg) {}

AreaInOutSendMessage::~AreaInOutSendMessage() {
    mBuffers[0].freeBuffer();
    mBuffers[1].freeBuffer();
}

bool AreaInOutSendMessage::init_(sead::Heap* heap) {
    mBuffers[0].tryAllocBuffer(*mBufferNum_s, heap);
    mBuffers[1].tryAllocBuffer(*mBufferNum_s, heap);
    return true;
}

void AreaInOutSendMessage::enter_(ksys::act::ai::InlineParamPack* params) {
    AreaActionBase::enter_(params);

    mBufferIndex = 0;
    ksys::act::BaseProcLink* links = mBuffers[0].getBufferPtr();
    for (s32 i = 0; i != mBuffers[0].size(); ++i)
        links[i].reset();
    links = mBuffers[1].getBufferPtr();
    for (s32 i = 0; i != mBuffers[1].size(); ++i)
        links[i].reset();
}

void AreaInOutSendMessage::leave_() {
    sead::Buffer<ksys::act::BaseProcLink>& buffer = mBuffers[mBufferIndex];
    ksys::act::BaseProcLink* links = buffer.getBufferPtr();
    for (s32 i = 0; i != buffer.size(); ++i) {
        ksys::act::ActorLinkConstDataAccess accessor;
        ksys::act::acquireActor(&links[i], &accessor);
        onActorLeave(&accessor);
    }
}

void AreaInOutSendMessage::loadParams_() {
    getStaticParam(&mBufferNum_s, "BufferNum");
}

void AreaInOutSendMessage::preObserve() {
    const u32 next = mBufferIndex + 1;
    mBufferIndex = next > 1 ? 0 : next;

    sead::Buffer<ksys::act::BaseProcLink>& buffer = mBuffers[mBufferIndex];
    ksys::act::BaseProcLink* links = buffer.getBufferPtr();
    for (s32 i = 0; i != buffer.size(); ++i)
        links[i].reset();
}

bool AreaInOutSendMessage::observeActor(ksys::act::ActorLinkConstDataAccess* accessor) {
    if (isIgnoredActor())
        return false;

    sead::Buffer<ksys::act::BaseProcLink>& buffer = mBuffers[mBufferIndex];
    const s32 count = buffer.size();
    for (s32 i = 0; i < count; ++i) {
        if (!buffer[i].hasProcInCalcState()) {
            accessor->linkAcquire(&buffer[i]);
            return false;
        }
    }
    return true;
}

// NON_MATCHING: equivalent comparisons (e.g. `prev_num <= 0` emitted as `prev_num < 1`) and
// register allocation / instruction scheduling differences only.
void AreaInOutSendMessage::postObserve() {
    const s32 cur_index = mBufferIndex;
    const s32 prev_index = cur_index >= 1 ? cur_index - 1 : 1;

    sead::Buffer<ksys::act::BaseProcLink>& cur = mBuffers[cur_index];
    sead::Buffer<ksys::act::BaseProcLink>& prev = mBuffers[prev_index];
    const s32 cur_num = cur.size();
    const s32 prev_num = prev.size();

    mMatchedFlags = 0;

    if (cur_num >= 1) {
        if (prev_num <= 0) {
            for (s32 i = 0; i < cur_num; ++i) {
                if (!cur[i].hasProcInCalcState())
                    continue;
                ksys::act::ActorLinkConstDataAccess accessor;
                ksys::act::acquireActor(&cur[i], &accessor);
                onActorEnter(&accessor);
            }
        } else {
            for (s32 i = 0; i < cur_num; ++i) {
                bool has = cur[i].hasProcInCalcState();
                s32 j = 0;
                for (; j < prev_num; ++j) {
                    if (has && cur[i] == prev[j]) {
                        mMatchedFlags |= 1 << j;
                        break;
                    }
                    has = cur[i].hasProcInCalcState();
                }
                if (j == prev_num && has) {
                    ksys::act::ActorLinkConstDataAccess accessor;
                    ksys::act::acquireActor(&cur[i], &accessor);
                    onActorEnter(&accessor);
                }
            }
        }
    }

    if (prev_num < 1)
        return;

    for (s32 j = 0; j < prev_num; ++j) {
        if ((mMatchedFlags & (1 << j)) != 0)
            continue;
        if (!prev[j].hasProcInCalcState())
            continue;
        ksys::act::ActorLinkConstDataAccess accessor;
        ksys::act::acquireActor(&prev[j], &accessor);
        onActorLeave(&accessor);
    }
}

void AreaInOutSendMessage::onActorEnter(ksys::act::ActorLinkConstDataAccess* accessor) {}

void AreaInOutSendMessage::onActorLeave(ksys::act::ActorLinkConstDataAccess* accessor) {}

bool AreaInOutSendMessage::isIgnoredActor() {
    return false;
}

void AreaInOutSendMessage::calc_() {
    AreaActionBase::calc_();
}

}  // namespace uking::action
