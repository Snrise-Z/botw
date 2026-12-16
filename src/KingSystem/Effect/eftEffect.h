#pragma once

#include <gfx/seadTextWriter.h>

#include "xlink2/xlink2IEventCallbackELink.h"

namespace ksys::eft {

// Virtual interface of the effect system. The concrete implementation lives in System.
class Effect {
public:
    virtual ~Effect();

    void debugLog(const char* fmt, ...);
    void calcMostProbably();
    void calcMostProbably2();

    virtual void initialize();
    virtual void eventCreate(const xlink2::IEventCallbackELink::EventArg& arg);
    virtual void eventDestroy(const xlink2::IEventCallbackELink::EventArg& arg);
    virtual void effectEmited(const xlink2::IEventCallbackELink::EventArg& arg);
    virtual void eventCalced(const xlink2::IEventCallbackELink::EventArg& arg);
    virtual void drawDebugInformation(sead::TextWriter* writer);
    virtual void drawEsetDebugInformation(sead::BufferedSafeString* string,
                                          sead::ptcl::EmitterSet* emitter_set);
    virtual void replaceResEset(xlink2::ResEset* eset, const xlink2::ResAssetCallTable& table,
                                const xlink2::ResourceAccessorELink& accessor, const char* name);
};

}  // namespace ksys::eft
