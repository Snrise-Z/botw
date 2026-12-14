#pragma once

#include <basis/seadTypes.h>
#include <container/seadSafeArray.h>
#include <prim/seadSafeString.h>
#include <prim/seadSizedEnum.h>

#include "KingSystem/Utils/Types.h"

namespace ksys {

namespace act {
class Actor;
class BaseProc;
class BaseProcLink;
}  // namespace act

struct AIDef;
class Rail;
enum class AIDefInstParamKind;

enum class AIDefParamType {
    String = 0,
    Int = 1,
    Float = 2,
    Vec3 = 3,
    Bool = 4,
    Tree = 5,
    AITreeVariablePointer = 6,
    UInt = 7,
    BaseProcLink = 8,
    MesTransceiverId = 9,
    BaseProcHandle = 10,
    Rail = 11,
    Other = 12,
};

namespace act::ai {

struct InlineParamPack;

struct ParamNameType {
    /* 0x00 */ const char* name;
    /* 0x08 */ AIDefParamType type;
    /* 0x0c */ s32 use_count;
};
KSYS_CHECK_SIZE_NX150(ParamNameType, 0x10);

struct ParamNameTypePairs {
    void addPair(AIDefParamType type, const sead::SafeString& name, bool update_use_count);

    sead::SafeArray<ParamNameType, 32> pairs{};
    s32 count = 0;
};
KSYS_CHECK_SIZE_NX150(ParamNameTypePairs, 0x208);

struct Param {
    /* 0x00 */ Param* next;
    /* 0x08 */ u32 hash;
    /* 0x10 */ const char* name;
    /* 0x18 */ void* data;
    /* 0x20 */ sead::SizedEnum<AIDefParamType, u16> type;
    /// Whether getVariable() with use-tracking enabled has read this parameter.
    /* 0x22 */ bool used;
    /// Whether the parameter came from the actor's creation parameters.
    /* 0x23 */ bool from_creation_params;
};
KSYS_CHECK_SIZE_NX150(Param, 0x28);

class ParamPack {
public:
    ParamPack();
    ~ParamPack();

    template <typename T>
    T* getVariable(const sead::SafeString& key, AIDefParamType type, bool a4 = true) const;

    template <typename T>
    bool setVariable(const sead::SafeString& key, AIDefParamType type, const T& val) const {
        T* variable = getVariable<T>(key, type, true);
        if (!variable)
            return false;
        *variable = val;
        return true;
    }

    template <typename T>
    bool setAITreeVariable(const sead::SafeString& key, AIDefParamType type, const T& val) const {
        auto* variable = static_cast<T*>(getAITreeVariablePointer(key, type, true));
        if (!variable)
            return false;
        *variable = val;
        return true;
    }

    /// Overload used as a callback for ActionBase::setDynamicParamImpl: the parameter type is
    /// fixed at compile time.
    template <typename T, AIDefParamType Type>
    bool setAITreeVariable(const T* value, const sead::SafeString& key) const {
        auto* variable = static_cast<T*>(getAITreeVariablePointer(key, Type, true));
        if (!variable)
            return false;
        *variable = *value;
        return true;
    }

    bool load(const Actor& actor, const ParamNameTypePairs& pairs, s32 count, sead::Heap* heap);
    void* getAITreeVariablePointer(const sead::SafeString& key, AIDefParamType type,
                                   bool x = false) const;
    void copy(InlineParamPack* dest, bool x) const;
    void getPairs(ParamNameTypePairs* pairs, bool update_use_count) const;

    template <typename T, AIDefParamType Type>
    bool getPtrGeneric(T** value, const sead::SafeString& key) const {
        auto* ptr = static_cast<T*>(getAITreeVariablePointer(key, Type));
        *value = ptr;
        return ptr != nullptr;
    }

    // likely duplicated by compiler?
    template <typename T, AIDefParamType Type>
    bool getPtrGeneric_2(T** value, const sead::SafeString& key) const {
        auto* ptr = static_cast<T*>(getAITreeVariablePointer(key, Type));
        *value = ptr;
        return ptr != nullptr;
    }

    bool getString(sead::SafeString* value, const sead::SafeString& key) const;
    bool setString(const sead::SafeString& value, const sead::SafeString& key) const;

    bool getActor(BaseProc* proc, const sead::SafeString& key) const;
    bool setActor(const BaseProcLink& link, const sead::SafeString& key) const;

    bool load(const Actor& actor, const AIDef& def, sead::Heap* heap, AIDefInstParamKind kind);

private:
    Param* mParams = nullptr;
};

}  // namespace act::ai

}  // namespace ksys
