project(aal CXX ASM)

add_library(aal OBJECT
  include/aal/AudioFrameProcessMgr.h
  include/aal/AttenuatorReader.h
  include/aal/AuxBusCtrl.h
  include/aal/AuxBusDataCtrl.h
  include/aal/AuxBusDataSerialCtrl.h
  include/aal/AuxBusMgr.h
  include/aal/AuxBusRootFx.h
  include/aal/BiquadFilterPreset.h
  include/aal/FxBase.h
  include/aal/FxDelay.h
  include/aal/FxDelayInitializeArg.h
  include/aal/FxDelayParamSetter.h
  include/aal/FxInitializeArg.h
  include/aal/FxParamSetter.h
  include/aal/FxReverbI3DL2.h
  include/aal/FxReverbI3DL2ExpParamSetter.h
  include/aal/FxReverbI3DL2InitializeArg.h
  include/aal/Handle.h
  include/aal/IAssetInfoReadable.h
  include/aal/IAudioFrameProcess.h
  include/aal/ISpatialCalculatorFactory.h
  include/aal/ISpeakerBalanceSupplier.h
  include/aal/Listener.h
  include/aal/ListenerMgr.h
  include/aal/ListenerPoser.h
  include/aal/NamedObj.h
  include/aal/Shape.h
  include/aal/SimpleTimedFader.h
  include/aal/SoundSource.h
  include/aal/SpatialCalculator.h
  include/aal/StreamingViewer.h
  include/aal/TimedFader.h
  include/nn/atk/BiquadFilterCallback.h
  include/nn/atk/BiquadFilterCoefficients.h
  include/nn/atk/detail/SoundThread.h
  src/aal/AttenuatorReader.cpp
  src/aal/AudioFrameProcessMgr.cpp
  src/aal/AuxBusCtrl.cpp
  src/aal/AuxBusDataCtrl.cpp
  src/aal/AuxBusMgr.cpp
  src/aal/BiquadFilterPreset.cpp
  src/aal/NamedObj.cpp
  src/ListenerMgr.cpp
  src/dummy.cpp
)

target_compile_options(aal PRIVATE -fno-exceptions)
target_compile_options(aal PRIVATE -fno-strict-aliasing)
target_compile_options(aal PRIVATE -Wno-invalid-offsetof)
target_include_directories(aal PUBLIC include/)
# Several aal headers (TimedFader/SimpleTimedFader) need xlink2's aal::FadeCurveType declaration.
target_include_directories(aal PUBLIC ../xlink2/include)

if(NOT TARGET sead)
  add_subdirectory(../sead)
endif()
target_link_libraries(aal PUBLIC sead)
