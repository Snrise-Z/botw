#pragma once

#include <prim/seadEnum.h>
#include "KingSystem/Utils/Types.h"

namespace ksys::snd {

class MusicPartNode {
public:
    SEAD_ENUM(Result, Wait, Next, Finish)

    virtual ~MusicPartNode() = default;
    virtual Result calc() = 0;
    virtual MusicPartNode* getNext() const = 0;
    virtual void setNext(MusicPartNode* next) = 0;
    virtual void setNext(MusicPartNode* next, s32 branch) {}
    virtual void enter() = 0;
    virtual void leave() {}

private:
    friend class MusicPartChain;

    void enterIfNeeded() {
        if (mEntered)
            return;
        enter();
        mEntered = true;
    }

    void leaveIfNeeded() {
        if (!mEntered)
            return;
        leave();
        mEntered = false;
    }

    bool mEntered = false;
};
KSYS_CHECK_SIZE_NX150(MusicPartNode, 0x10);

/// Nodes belong to the player. A chain can revisit the same node, even within one update.
class MusicPartChain {
public:
    virtual ~MusicPartChain();

    void setFirst(MusicPartNode* node) { mFirst = node; }
    void start();
    bool update();
    void reset();
    bool isAtStart() const;

private:
    MusicPartNode* mFirst = nullptr;
    MusicPartNode* mCurrent = nullptr;
    bool mActive = false;
};
KSYS_CHECK_SIZE_NX150(MusicPartChain, 0x20);

}  // namespace ksys::snd
