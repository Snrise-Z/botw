#pragma once

#include <basis/seadTypes.h>
#include <container/seadBuffer.h>
#include <math/seadVectorFwd.h>
#include <prim/seadRuntimeTypeInfo.h>
#include <prim/seadSafeString.h>
#include "KingSystem/Utils/Types.h"

namespace ksys::act {
class Actor;
}

namespace ksys::act::ai {

class Behavior {
    SEAD_RTTI_BASE(Behavior)

public:
    struct InitArg {
        Actor* actor;
        /// The index of the behavior definition in the actor's AI program.
        s32 def_idx;
    };
    KSYS_CHECK_SIZE_NX150(InitArg, 0x10);

    explicit Behavior(const InitArg& arg);
    virtual ~Behavior() = default;

    bool init(sead::Heap* heap);

    bool isNoStop();
    s32 getCalcTiming();

    bool getBool(const bool** value, const sead::SafeString& key) const;
    bool getString(sead::SafeString* value, const sead::SafeString& key) const;
    bool getS32(const s32** value, const sead::SafeString& key) const;
    bool getF32(const f32** value, const sead::SafeString& key) const;
    bool getVec3Static(const sead::Vector3f** value, const sead::SafeString& key) const;

    /// Looks up a map unit parameter. The value is updated with a default if the key is missing.
    template <typename T>
    bool getMapUnitParam(T* value, const sead::SafeString& key) const;

    template <typename T>
    bool getAITreeVariable(T** value, const sead::SafeString& key) const;

    /// Registers this behavior in the given lists, updating its pending state.
    void set(Behavior** behaviors, Behavior** dynamic_params_behaviors);
    /// Unregisters this behavior from the given lists, updating its pending state.
    void reset(Behavior** behaviors, Behavior** dynamic_params_behaviors);
    /// Applies a pending leave and returns the next behavior in the list.
    Behavior* leaveIfPending();
    /// Applies a pending enter and returns the next behavior in the list.
    Behavior* enterIfPending();

    virtual bool hasPreDeleteCb() { return false; }
    virtual bool hasUpdateForPreDeleteCb() { return false; }
    virtual bool init_(sead::Heap*) { return true; }
    virtual void calc() {}
    virtual void enter() {}
    virtual void leave() {}
    virtual void loadParams() {}
    virtual void onChangeChild() {}
    virtual bool updateForPreDelete() { return true; }
    virtual void onPreDelete() {}

protected:
    friend class RootAi;

    Actor* mActor{};
    /* 0x10 */ s16 mDefIdx{};
    u8 _12{};
    u8 _13{};
    /// Next behavior in the root AI's timed behavior list.
    Behavior* mNext{};
    /// Next behavior in the root AI's dynamic-parameter behavior list.
    Behavior* mNextDynamicParams{};
};
KSYS_CHECK_SIZE_NX150(Behavior, 0x28);

struct BehaviorFactory {
    using CreateFn = Behavior* (*)(const Behavior::InitArg& arg, sead::Heap* heap);
    u32 hash;
    CreateFn create_fn;

    template <typename T>
    static Behavior* make(const Behavior::InitArg& arg, sead::Heap* heap) {
        return new (heap) T(arg);
    }
};

class Behaviors {
public:
    Behaviors();
    ~Behaviors();

    void finalize();

    bool init(Actor* actor, sead::Heap* heap);
    bool updateForPreDelete() const;
    void onPreDelete() const;

    const sead::Buffer<Behavior*>& getClasses() const { return mClasses; }

    static BehaviorFactory* getFactory(const sead::SafeString& name);
    static void setFactories(int count, BehaviorFactory* factories);

private:
    static inline sead::Buffer<BehaviorFactory> sFactories;
    sead::Buffer<Behavior*> mClasses;
    // Non-owning buffer.
    sead::Buffer<Behavior*> mOnPreDeleteCbs;
    // Non-owning buffer.
    sead::Buffer<Behavior*> mUpdateForPreDeleteCbs;
};

}  // namespace ksys::act::ai
