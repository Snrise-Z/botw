#include "KingSystem/Sound/sndMusicPartChain.h"

namespace ksys::snd {

MusicPartChain::~MusicPartChain() = default;

void MusicPartChain::start() {
    if (!mActive && mFirst) {
        mCurrent = mFirst;
        mActive = true;
    }
}

// NON_MATCHING: The compiler shares the true return for the step limit and normal completion
// instead of combining separate flags at the loop exit, changing register allocation.
bool MusicPartChain::update() {
    if (!mActive || !mCurrent)
        return true;

    // Limit immediate transitions in case the chain loops without waiting.
    s32 steps = 0;
    do {
        mCurrent->enterIfNeeded();
        switch (mCurrent->calc()) {
        case MusicPartNode::Result::Wait:
            return false;
        case MusicPartNode::Result::Next: {
            mCurrent->leaveIfNeeded();
            auto* next = mCurrent->getNext();
            if (!next)
                return true;
            next->mEntered = false;
            mCurrent = next;
            break;
        }
        case MusicPartNode::Result::Finish:
            mCurrent->leaveIfNeeded();
            return true;
        }
    } while (++steps < 20);
    return true;
}

void MusicPartChain::reset() {
    if (mCurrent)
        mCurrent->mEntered = false;
    mCurrent = mFirst;
}

bool MusicPartChain::isAtStart() const {
    if (!mFirst)
        return true;
    return mFirst == mCurrent && !mFirst->mEntered;
}

}  // namespace ksys::snd
