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

    const auto flags = mFlags.getDirect();
    mFlags.makeAllZero();
    mPrevFlags.setDirect(flags);
}

void DemoRootAI::leave_() {
    for (s32 i = 0; i < mChildren.size(); ++i) {
        auto*& child = mChildren[i];
        if (!child)
            continue;

        child->leave();
        child->hasUpdateForPreDeleteCb();
        child->onPreDelete();
        delete child;
        child = nullptr;
    }

    mActor->getRootAi()->_140->clear();
}

bool DemoRootAI::handleMessage_(const Message& message) {
    if (!&message)
        return false;

    const MessageType& type = message.getType();
    if (message.getBrokerId() == 0xffffffff) {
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
            mFlags.set(Flag::_1);
            break;
        case 0x800013:
            mFlags.set(Flag::_2);
            break;
        default:
            break;
        }
    }

    for (auto* child : mChildren) {
        if (child && child->handleMessage(message))
            return true;
    }
    return false;
}

bool DemoRootAI::handleAck_(const MessageAck& message) {
    if (!&message)
        return false;

    if (message.getType().value == 0x80000c)
        return true;

    for (auto* child : mChildren) {
        if (child && child->handleAck(message))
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
