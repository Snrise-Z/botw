#pragma once

#include <heap/seadDisposer.h>

namespace uking {

// Manages the color and material information of horses.
// HorseColorInfoMgr is a SEAD singleton whose instance accessor is
// destroyInstance() rather than deleteInstance(), so the disposer is declared by hand.
// TODO: the rest of the class has not been decompiled yet.
class HorseColorInfoMgr {
public:
    class SingletonDisposer_ : public sead::IDisposer {
    public:
        using sead::IDisposer::IDisposer;
        virtual ~SingletonDisposer_();

        static SingletonDisposer_* sStaticDisposer;
    };

    static HorseColorInfoMgr* instance() { return sInstance; }
    static HorseColorInfoMgr* createInstance(sead::Heap* heap);
    static void destroyInstance();

    HorseColorInfoMgr(const HorseColorInfoMgr&) = delete;
    HorseColorInfoMgr& operator=(const HorseColorInfoMgr&) = delete;
    HorseColorInfoMgr(HorseColorInfoMgr&&) = delete;
    HorseColorInfoMgr& operator=(HorseColorInfoMgr&&) = delete;

    virtual ~HorseColorInfoMgr();

protected:
    static HorseColorInfoMgr* sInstance;

    friend class SingletonDisposer_;

    u32 mSingletonDisposerBuf_[sizeof(SingletonDisposer_) / sizeof(u32)];
};

}  // namespace uking
