#include "KingSystem/ActorSystem/aiDemoRootAI.h"

#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorParam.h"
#include "KingSystem/ActorSystem/actActorUtil.h"
#include "KingSystem/ActorSystem/aiRootAi.h"
#include "KingSystem/Resource/Actor/resResourceAIProgram.h"
#include "KingSystem/Utils/Thread/Message.h"
#include "KingSystem/Utils/Thread/MessageAck.h"

namespace ksys::act::ai {

DemoRootAI::DemoRootAI(const InitArg& arg) : Ai(arg) {}

DemoRootAI::~DemoRootAI() {
    for (auto*& child : mChildren) {
        if (child) {
            delete child;
            child = nullptr;
        }
    }
    mChildren.freeBuffer();
}

void DemoRootAI::loadParams_() {}

// NON_MATCHING: clang proves that num_children is positive after the successful
// tryAllocBuffer and drops the redundant first-iteration guard the original keeps.
bool DemoRootAI::init_(sead::Heap* heap) {
    s32 num_children = mActor->getRootAi()->mAt;
    if (num_children <= 0) {
        if (!hasTag(mActor, 0xfd5643b5))
            return true;
        num_children = 0x10;
    }

    if (!mChildren.tryAllocBuffer(num_children, heap))
        return false;

    for (s32 i = 0; i < num_children; ++i)
        mChildren(i) = nullptr;

    return true;
}

void DemoRootAI::enter_(InlineParamPack* params) {
    // Only the VisibleOff state persists across a re-entry.
    mFlags.setDirect(mFlags.getDirect() & u16(Flag::VisibleOff));
    mPrevFlags.makeAllZero();
    setFinished();
    updateDemo();
}

void DemoRootAI::calc_() {
    updateDemo();

    for (auto* child : mChildren) {
        if (child)
            child->calc();
    }

    // Move the flags seen this frame to the previous frame's flags, then clear them.
    const auto flags = mFlags.getDirect();
    mFlags.makeAllZero();
    mPrevFlags.setDirect(flags);
}

void DemoRootAI::leave_() {
    const s32 num_children = mChildren.size();
    for (s32 i = 0; i < num_children; ++i) {
        auto** slot = &mChildren[i];
        if (auto* child = *slot) {
            child->leave();
            child->hasUpdateForPreDeleteCb();
            child->onPreDelete();
            delete child;
            *slot = nullptr;
        }
    }

    mActor->getRootAi()->mActionContextMgr->clear(mActor);
}

bool DemoRootAI::handleMessage_(const Message& message) {
    const Message* msg = &message;
#ifdef MATCHING_HACK_NX_CLANG
    // The original null-checks the message even though it is passed by reference;
    // clang 4.0.1 assumes references are never null and would elide the check.
    // Reading the pointer through an empty asm block defeats that assumption.
    asm("" : "+r"(msg));
#endif
    if (!msg)
        return false;

    const MessageType& type = msg->getType();
    if (msg->getBrokerId() == 0xffffffff) {
        switch (type.value) {
        case 0x800006:
        case 0x800007:
        case 0x800008:
            return true;
        case 0x800010:
            mFlags.set(Flag::VisibleOff);
            break;
        case 0x800011:
            mFlags.set(Flag::Idling);
            break;
        case 0x800012:
            mFlags.set(Flag::BasicSigOn);
            break;
        case 0x800013:
            mFlags.set(Flag::BasicSigOff);
            break;
        default:
            break;
        }
    }

    for (auto* child : mChildren) {
        if (child && child->handleMessage(*msg))
            return true;
    }
    return false;
}

bool DemoRootAI::handleAck_(const MessageAck& message) {
    const MessageAck* msg = &message;
#ifdef MATCHING_HACK_NX_CLANG
    // The original keeps the same redundant null check as handleMessage_.
    asm("" : "+r"(msg));
#endif
    if (!msg)
        return false;

    if (msg->getType().value == 0x80000c)
        return true;

    for (auto* child : mChildren) {
        if (child && child->handleAck(*msg))
            return true;
    }
    return false;
}

bool DemoRootAI::initChildren(const AIDefSet& set, sead::Heap* heap) {
    auto& indices = mActor->getParam()->getRes().mAIProgram->getDemoAiActionIndices();
    if (indices.size() == 0)
        return true;
    return Ai::initChildren_(indices.size(), nullptr, indices, heap);
}

void DemoRootAI::getCurrentName(sead::BufferedSafeString* name, ActionBase* last) const {
    name->appendWithFormat("/%s{", getName());
    if (getCurrentChild())
        getCurrentChild()->getCurrentName(name, last);
    name->appendWithFormat(",");
    if (this != last) {
        for (auto* child : mChildren) {
            if (child)
                child->getCurrentName(name, last);
            name->appendWithFormat(",");
        }
    }
    name->appendWithFormat("}");
}

}  // namespace ksys::act::ai
