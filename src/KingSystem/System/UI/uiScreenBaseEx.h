#pragma once

#include <container/seadPtrArray.h>
#include "KingSystem/Framework/frmMessageReceivingStateMachine.h"
#include "KingSystem/System/UI/uiScreenBase.h"
#include "KingSystem/Utils/Thread/ActorMessageTransceiver.h"
#include "KingSystem/Utils/Thread/MessageReceiverAdapter.h"
#include "KingSystem/Utils/Thread/MessageTransceiverCommon.h"

namespace nn::ui2d {
class AnimTransform;
}

namespace ksys::ui {

class Control;

class ScreenBaseEx : public ScreenBase, public ActorMessageTransceiver::IHandler {
    SEAD_RTTI_OVERRIDE(ScreenBaseEx, ScreenBase)

public:
    ScreenBaseEx();
    ~ScreenBaseEx() override;

    int handleMessage(const Message& message) override;
    void handleAck(const MessageAck& ack) override;

private:
    class MessageTransceiver : public MessageTransceiverBase,
                               public frm::MessageReceivingStateMachine<ScreenBaseEx> {
    public:
        explicit MessageTransceiver(ScreenBaseEx* owner)
            : frm::MessageReceivingStateMachine<ScreenBaseEx>(owner),
              mAdapter(static_cast<MessageReceiver*>(this)) {
            registerReceiver(mAdapter);
        }

        MessageReceiverEx* getReceiver() override { return &mAdapter; }

        ~MessageTransceiver() override { deregisterReceiver(mAdapter); }

        bool sendMessage(const MesTransceiverId& dest, const MessageType& type, void* user_data,
                         bool ack) override {
            return sendMessageImpl(this, dest, type, user_data, ack);
        }
        bool sendMessageOnProcessingThread(const MesTransceiverId& dest, const MessageType& type,
                                           void* user_data, bool ack) override {
            return sendMessageOnProcessingThreadImpl(this, dest, type, user_data, ack);
        }
        bool sendMessage(IMessageBroker& broker, const MessageType& type, void* user_data,
                         bool ack) override {
            return sendMessageImpl(this, broker, type, user_data, ack);
        }
        bool sendMessageOnProcessingThread(IMessageBroker& broker, const MessageType& type,
                                           void* user_data, bool ack) override {
            return sendMessageOnProcessingThreadImpl(this, broker, type, user_data, ack);
        }

    private:
        MessageReceiverAdapter mAdapter;  // 0x90
    };

    /// Intrusive list of the screen's controls. Removing a node unlinks it and relinks it to
    /// itself so that it can no longer be reached from the list.
    class ControlList {
    public:
        struct Node {
            Node* mPrev;
            Node* mNext;
        };

        ControlList() {
            mRoot.mPrev = &mRoot;
            mRoot.mNext = &mRoot;
        }

        Node mRoot;      // 0x00
        s32 mCount = 0;  // 0x10
    };

    MessageTransceiver mMessageTransceiver;                   // 0x118
    ActorMessageTransceiver mMsgTransceiver;                  // 0x1e0
    ControlList mControlList;                                 // 0x238
    sead::PtrArray<Control> mControls;                        // 0x250
    s32 mNumValues = 0;                                       // 0x260
    s32* mValues = nullptr;                                   // 0x268
    f32 _270 = -1.0f;                                         // 0x270
    sead::PtrArray<nn::ui2d::AnimTransform> mAnimTransforms;  // 0x278
    nn::ui2d::AnimTransform* mAnimTransform = nullptr;        // 0x288
    u8 _290 = 0;                                              // 0x290
    u8 _291 = 0;                                              // 0x291
    u16 _292 = 0;                                             // 0x292
    u8 _294 = 0xff;                                           // 0x294
    u8 _295 = 0;                                              // 0x295
    u8 _296[2];                                               // 0x296
    sead::PtrArray<Control> _298;                             // 0x298
    Control* _2a8[10];                                        // 0x2a8
    u32 _2f8;                                                 // 0x2f8
    u32 _2fc;                                                 // 0x2fc
};

}  // namespace ksys::ui
