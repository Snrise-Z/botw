#include <aal/System.h>

#include <aal/DevAssetManager.h>

namespace aal {

SEAD_SINGLETON_DISPOSER_IMPL(System)

// NON_MATCHING: the compiler schedules the member initialiser stores in a different order; every
// field is still initialised to the same value and the emitted function has the same size.
System::InitializeArg::InitializeArg()
    : mHeap(nullptr), _08(nullptr), mNumSoundSource(0x200), mEmitterHeapMode(0),
      mEmitterHeapNum(0x80), mEmitterHeapSize(0), mListenerNumMax(4), mShapeData(nullptr),
      _30(0x20), _34(0x18), _38(0x100), mConeNum(0x40), mArbiterNumSoundSource(0x200),
      mArbiterNumSpatialCalculator(0x200), mArbiterSpatialCalculatorFactory(nullptr), _50(nullptr),
      _58(nullptr), _60(0), mGroupData(nullptr), mUseWorkerThread(false), mWorkerAffinity(1),
      _78(0x21), mWorkerCount(0x8000), mWorkerPriority(0x11), _84(0x21), _88(0x8000), _8c(0x12),
      mSampleRate(32000), _94(0x60), _98(0x20000), _9c(false), _a0(8), _a4(4), _a8(32000),
      _ac(nullptr), _b4(nullptr), _bc(4), _c0(0x4000), _c8(3), _d0(0x4000), _d8(nullptr),
      _e0(false), _e8(nullptr), mStreamBufferSizeRate(1.0f), mStreamReadCacheSize(0), _f8(5),
      _100(nullptr), _108(nullptr), _110(0x2000000), _114(false), _118(10), _11c(0),
      _120(0x2000000), mSkipSDKFoundation(true), _140(0), _142(false), _144(0.0f), _148(0) {
    mSubsets.initOffset(8);
}

void System::drawInformation3D(sead::DrawContext* context, const sead::Camera& camera,
                               const sead::Projection& projection,
                               const sead::Viewport& viewport) const {}

LoopAssetListReader* System::getLoopAssetListReader() const {
    if (mDevAssetManager != nullptr) {
        sead::RingBuffer<LoopAssetListReader>& readers =
            mDevAssetManager->getLoopAssetListReaders();
        LoopAssetListReader* reader = readers.unsafeGet(readers.size() - 1);
        if (reader->getNum() >= 1)
            return readers.empty() ? nullptr : reader;
    }
    return const_cast<LoopAssetListReader*>(&mLoopAssetListReader);
}

void System::setLoopAssetListReader(LoopAssetListReader& reader) {
    mLoopAssetListReader = reader;
}

}  // namespace aal
