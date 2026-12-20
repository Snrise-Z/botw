#pragma once

#include <container/seadPtrArray.h>
#include "KingSystem/Framework/frmMessageReceivingStateMachine.h"
#include "KingSystem/System/UI/uiScreenBase.h"
#include "KingSystem/Utils/Thread/ActorMessageTransceiver.h"
#include "KingSystem/Utils/Thread/MessageReceiverAdapter.h"
#include "KingSystem/Utils/Thread/MessageTransceiverCommon.h"
#include "KingSystem/Utils/Types.h"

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

    /// Returns the control that the given group index and item index select, or null.
    Control* getControlByGroupIndex(s32 groupIndex, s32 index);

    /// Returns the number of controls that belong to the group with the given index.
    s32 getNumControlsInGroup(s32 group_index) const;

    int handleMessage(const Message& message) override;
    void handleAck(const MessageAck& ack) override;

    /// Per-screen flags.
    enum Flags : u16 {
        /// Gates the screen's update: the update is skipped while this flag is clear.
        Flag_UpdateEnabled = 1 << 0,
        /// Gates the marker widgets of the 3D screens. Set by default.
        Flag_MarkerWidgetsEnabled = 1 << 1,
        /// Whether the screen may close itself once the box cursor is active.
        Flag_CanCloseByBoxCursor = 1 << 6,
        /// Set once every save slot picture loader has released its texture.
        Flag_AllPictureLoadersReleased = 1 << 5,
    };

    /// Bits of mAnimFlags; the animation handlers set them as the transitions play.
    enum AnimFlags : u8 {
        AnimFlag_OpenStarted = 1 << 0,
        AnimFlag_OpenEnded = 1 << 1,
        AnimFlag_CloseStarted = 1 << 2,
        AnimFlag_CloseEnded = 1 << 3,
    };

    /// Sets whether the screen is updated.
    void setUpdateEnabled(bool enabled) {
        mFlags = enabled ? mFlags | Flag_UpdateEnabled : mFlags & ~Flag_UpdateEnabled;
    }

protected:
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

    /// Intrusive list of the screen's controls. This mirrors sead::ListImpl's layout (sentinel
    /// node followed by a count), but the original's node removal relinks the removed node to
    /// itself instead of clearing its links the way sead::ListImpl::erase does, so a local list is
    /// kept to reproduce the removal exactly.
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
    /// Bits set by the open/close start/end handlers as the screen's animation progresses.
    u8 mAnimFlags = 0;  // 0x291
    u16 mFlags = 0;     // 0x292
    /// Copy of mRenderType made by doInitialize; the screens distinguish their variants with it.
    u8 mScreenType = 0xff;  // 0x294
    u8 _295 = 0;            // 0x295
    u8 _296[2];             // 0x296
    // Fixed-size array of controls; the buffer is only used as long as the screen lives.
    sead::PtrArray<Control> mControlArray;  // 0x298
    Control* mControlArrayBuffer[10];       // 0x2a8
    // The remaining fields have not been used by any decompiled function yet.
    u32 _2f8;  // 0x2f8

protected:
    // Scratch field shared by the derived screens (a timer for one, a state for another).
    u32 _2fc;  // 0x2fc
};

KSYS_CHECK_SIZE_NX150(ScreenBaseEx, 0x300);

}  // namespace ksys::ui
