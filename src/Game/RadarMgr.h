#pragma once

#include <heap/seadDisposer.h>

namespace uking {

// Manager for the Sheikah Sensor / radar search.
// RadarMgr is a SEAD singleton, but its instance accessor is destroyInstance()
// rather than deleteInstance(), so the disposer is declared by hand.
class RadarMgr {
public:
    class SingletonDisposer_ : public sead::IDisposer {
    public:
        using sead::IDisposer::IDisposer;
        virtual ~SingletonDisposer_();

        static SingletonDisposer_* sStaticDisposer;
    };

    static RadarMgr* instance() { return sInstance; }
    static RadarMgr* createInstance(sead::Heap* heap);
    static void destroyInstance();

    RadarMgr(const RadarMgr&) = delete;
    RadarMgr& operator=(const RadarMgr&) = delete;
    RadarMgr(RadarMgr&&) = delete;
    RadarMgr& operator=(RadarMgr&&) = delete;

    virtual ~RadarMgr();

protected:
    static RadarMgr* sInstance;

    friend class SingletonDisposer_;

    u32 mSingletonDisposerBuf_[sizeof(SingletonDisposer_) / sizeof(u32)];
};

}  // namespace uking
