#pragma once

#include <basis/seadTypes.h>
#include <heap/seadHeap.h>
#include <hostio/seadHostIONode.h>
#include <prim/seadRuntimeTypeInfo.h>

namespace sead {
class DrawContext;
class TextWriter;
class XmlDocument;
}  // namespace sead

namespace aal {

enum class SampleFormat : s32;
enum class DeviceType : s32;

/// Base class for FX parameter setters. Only the layout is relevant here; the implementation
/// lives in the (currently undecompiled) aal library.
class FxParamSetter {
public:
    SEAD_RTTI_BASE(FxParamSetter)

    FxParamSetter();
    virtual ~FxParamSetter() = default;

    virtual void resetImpl_();
    virtual void setupByXmlDocument(sead::XmlDocument* doc);
    virtual void save();
    virtual void load();

private:
    u32 mFlags;  // 0x08
};
static_assert(sizeof(FxParamSetter) == 0x10, "aal::FxParamSetter size mismatch");

/// Parameter setter for a delay FX.
class FxDelayParamSetter : public FxParamSetter {
public:
    FxDelayParamSetter();

    void resetImpl_() override;
    void setupByXmlDocument(sead::XmlDocument* doc) override;
    void save() override;
    void load() override;

    void setDelay(f32 value);
    void setFeedback(f32 value);
    void setLpf(f32 value);
    void setOutGain(f32 gain, f32 value);

private:
    f32 mDelay;     // 0x0c
    f32 mFeedback;  // 0x10
    f32 m_14;       // 0x14
    f32 mLpf;       // 0x18
    f32 mOutGain;   // 0x1c
};
static_assert(sizeof(FxDelayParamSetter) == 0x20, "aal::FxDelayParamSetter size mismatch");

/// Parameter setter for an I3DL2 reverb FX.
class FxReverbI3DL2ExpParamSetter : public FxParamSetter {
public:
    FxReverbI3DL2ExpParamSetter();

    void resetImpl_() override;
    void setupByXmlDocument(sead::XmlDocument* doc) override;
    void save() override;
    void load() override;

    void setRoom(s32 index, f32 value);
    void setRoomHf(s32 value);
    void setDecayTime(f32 value);
    void setReverb(s32 value);
    void setEarlyReflectionFeedbackMaybe(f32 value);

private:
    u8 _10[0x38];  // 0x10
};
static_assert(sizeof(FxReverbI3DL2ExpParamSetter) == 0x48,
              "aal::FxReverbI3DL2ExpParamSetter size mismatch");

/// Argument passed to an FX object's initialize() method.
class FxInitializeArg {
public:
    SEAD_RTTI_BASE(FxInitializeArg)

    FxInitializeArg();
    virtual ~FxInitializeArg() = default;
    virtual void save();

    f32 mValue;  // 0x08
};
static_assert(sizeof(FxInitializeArg) == 0x10, "aal::FxInitializeArg size mismatch");

class FxDelayInitializeArg : public FxInitializeArg {
public:
    SEAD_RTTI_OVERRIDE(FxDelayInitializeArg, FxInitializeArg)

    FxDelayInitializeArg();
};
static_assert(sizeof(FxDelayInitializeArg) == 0x10, "aal::FxDelayInitializeArg size mismatch");

class FxReverbI3DL2InitializeArg : public FxInitializeArg {
public:
    SEAD_RTTI_OVERRIDE(FxReverbI3DL2InitializeArg, FxInitializeArg)

    FxReverbI3DL2InitializeArg();

    f32 m_0c;  // 0x0c
    f32 m_10;  // 0x10
    f32 m_14;  // 0x14
    u32 m_18;  // 0x18
    u32 _1c;   // 0x1c
};
static_assert(sizeof(FxReverbI3DL2InitializeArg) == 0x20,
              "aal::FxReverbI3DL2InitializeArg size mismatch");

/// Common base for classes that send FX data to an aux bus.
class AuxBusDataCtrl : public sead::hostio::Node {
public:
    SEAD_RTTI_BASE(AuxBusDataCtrl)

    virtual ~AuxBusDataCtrl() = default;

    virtual void calc();
    virtual void stop(f32 fade_time);
    virtual void execOnBusConnect();
    virtual void execOnBusDisconnect();
    virtual void updateBusData(s32 channel, void** buffers, void* out, SampleFormat format,
                               f32 gain, DeviceType device);
    virtual void drawInformation(sead::DrawContext* draw_context, sead::TextWriter* text_writer);
};

class AuxBusDataSerialCtrl : public AuxBusDataCtrl {
public:
    SEAD_RTTI_OVERRIDE(AuxBusDataSerialCtrl, AuxBusDataCtrl)

    virtual ~AuxBusDataSerialCtrl() = default;

private:
    u8 _08[0x80];  // 0x08
};
static_assert(sizeof(AuxBusDataSerialCtrl) == 0x88, "aal::AuxBusDataSerialCtrl size mismatch");

/// Base class for I3DL2/Onsen FX objects.
class FxBase : public AuxBusDataSerialCtrl {
public:
    SEAD_RTTI_OVERRIDE(FxBase, AuxBusDataSerialCtrl)
};
static_assert(sizeof(FxBase) == 0x88, "aal::FxBase size mismatch");

class FxDelay : public FxBase {
public:
    SEAD_RTTI_OVERRIDE(FxDelay, FxBase)

    FxDelay();
    virtual ~FxDelay() = default;

    virtual void initialize(const FxInitializeArg& arg, const FxParamSetter& setter,
                            sead::Heap* heap);
    virtual void updateParam(const FxParamSetter& setter);

private:
    u8 _88[0x78];  // 0x88
};
static_assert(sizeof(FxDelay) == 0x100, "aal::FxDelay size mismatch");

class FxReverbI3DL2 : public FxBase {
public:
    SEAD_RTTI_OVERRIDE(FxReverbI3DL2, FxBase)

    FxReverbI3DL2();
    virtual ~FxReverbI3DL2() = default;

    virtual void initialize(const FxInitializeArg& arg, const FxParamSetter& setter,
                            sead::Heap* heap);
    virtual void updateParam(const FxParamSetter& setter);

private:
    u8 _88[0x100];  // 0x88
};
static_assert(sizeof(FxReverbI3DL2) == 0x188, "aal::FxReverbI3DL2 size mismatch");

}  // namespace aal
