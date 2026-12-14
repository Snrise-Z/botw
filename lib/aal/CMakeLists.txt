project(aal CXX ASM)

add_library(aal OBJECT
  include/aal/Arbiter.h
  include/aal/AssetInfo.h
  include/aal/AttenuatorReader.h
  include/aal/AudioFrameProcessMgr.h
  include/aal/AudioMetaEntry.h
  include/aal/AudioMetaEntryTable.h
  include/aal/AudioMetaHeader.h
  include/aal/AudioMetaInfo.h
  include/aal/AudioMetaParam.h
  include/aal/AudioMetaParamTable.h
  include/aal/AudioMetaReader.h
  include/aal/AuxBusCtrl.h
  include/aal/AuxBusDataCtrl.h
  include/aal/AuxBusDataSerialCtrl.h
  include/aal/AuxBusMgr.h
  include/aal/AuxBusRootFx.h
  include/aal/BiquadFilterPreset.h
  include/aal/BusType.h
  include/aal/comm/Command.h
  include/aal/Cone.h
  include/aal/ConeFactory.h
  include/aal/DevAssetServer.h
  include/aal/DeviceType.h
  include/aal/FinalFxCtrl.h
  include/aal/FinalFxMgr.h
  include/aal/FinalOutputMeasure.h
  include/aal/FixedNamedObj.h
  include/aal/DevAssetManager.h
  include/aal/Emitter.h
  include/aal/FxBase.h
  include/aal/FxDelay.h
  include/aal/FxDelayInitializeArg.h
  include/aal/FxDelayParamSetter.h
  include/aal/FxInitializeArg.h
  include/aal/FxParamSetter.h
  include/aal/FxReverbI3DL2.h
  include/aal/FxReverbI3DL2ExpParamSetter.h
  include/aal/FxReverbI3DL2InitializeArg.h
  include/aal/Group.h
  include/aal/GroupDucker.h
  include/aal/GroupLimiter.h
  include/aal/GroupMgr.h
  include/aal/Handle.h
  include/aal/IAssetInfoReadable.h
  include/aal/IAudioFrameProcess.h
  include/aal/IDuckingSource.h
  include/aal/Interior.h
  include/aal/Interior4point1ch.h
  include/aal/Interior5point1ch.h
  include/aal/InteriorSquare.h
  include/aal/InteriorStereo.h
  include/aal/InteriorType.h
  include/aal/InteriorWide.h
  include/aal/ISpatialCalculatorFactory.h
  include/aal/ISpeakerBalanceSupplier.h
  include/aal/Listener.h
  include/aal/ListenerMgr.h
  include/aal/ListenerPoser.h
  include/aal/LoopAssetListReader.h
  include/aal/Meter.h
  include/aal/NamedObj.h
  include/aal/RequestSoundLimiter.h
  include/aal/RollOffCurveXmlReader.h
  include/aal/RollOffCurveXmlWriter.h
  include/aal/SDKFoundation.h
  include/aal/Shape.h
  include/aal/ShapeMgr.h
  include/aal/ShapeParam.h
  include/aal/ShapeTemplate.h
  include/aal/SimpleTimedFader.h
  include/aal/Settings.h
  include/aal/SoundGroup.h
  include/aal/SoundParam.h
  include/aal/SoundSource.h
  include/aal/SoundSourceSortFuncs.h
  include/aal/SoundSourceUnifier.h
  include/aal/SoundSourceUnifierCondition.h
  include/aal/SoundSourceUnifierSource.h
  include/aal/SoundSourceUnifierTarget.h
  include/aal/SpatialCalcResult.h
  include/aal/SpatialCalculator.h
  include/aal/SpatialCalculatorPool.h
  include/aal/SpatialPlayingParam.h
  include/aal/SpatialPlayingParamPool.h
  include/aal/SpeakerBalanceUnifierMgr.h
  include/aal/SpeakerChannel.h
  include/aal/StreamingViewer.h
  include/aal/System.h
  include/aal/SystemAccessor.h
  include/aal/TimedFader.h
  include/aal/VirtualizeMode.h
  include/nn/atk/BiquadFilterCallback.h
  include/nn/atk/BiquadFilterCoefficients.h
  include/nn/atk/detail/SoundThread.h
  src/aal/DevAssetServer.cpp
  src/aal/DeviceType.cpp
  src/aal/FinalFxCtrl.cpp
  src/aal/FinalFxMgr.cpp
  src/aal/FinalOutputMeasure.cpp
  src/aal/FixedNamedObj.cpp
  src/aal/FxBase.cpp
  src/aal/Group.cpp
  src/aal/RequestSoundLimiter.cpp
  src/aal/RollOffCurveXmlReader.cpp
  src/aal/RollOffCurveXmlWriter.cpp
  src/aal/SDKFoundation.cpp
  src/Arbiter.cpp
  src/AudioMetaReader.cpp
  src/AuxBusMgr.cpp
  src/ConeFactory.cpp
  src/Handle.cpp
  src/Interior.cpp
  src/ListenerMgr.cpp
  src/ShapeMgr.cpp
  src/ShapeTemplate.cpp
  src/SimpleTimedFader.cpp
  src/SoundSourceUnifier.cpp
  src/SpatialPlayingParam.cpp
  src/SpatialPlayingParamPool.cpp
  src/System.cpp
  src/aal/AttenuatorReader.cpp
  src/aal/AudioFrameProcessMgr.cpp
  src/aal/AuxBusCtrl.cpp
  src/aal/AuxBusDataCtrl.cpp
  src/aal/BiquadFilterPreset.cpp
  src/aal/NamedObj.cpp
  src/dummy.cpp
)

target_compile_options(aal PRIVATE -fno-exceptions)
target_compile_options(aal PRIVATE -fno-strict-aliasing)
target_compile_options(aal PRIVATE -Wno-invalid-offsetof)
target_include_directories(aal PUBLIC include/)
target_include_directories(aal PRIVATE ${CMAKE_SOURCE_DIR}/src)
# Several aal headers (TimedFader/SimpleTimedFader) need xlink2's aal::FadeCurveType declaration.
target_include_directories(aal PUBLIC ../xlink2/include)

if(NOT TARGET sead)
  add_subdirectory(../sead)
endif()
target_link_libraries(aal PUBLIC sead xlink2)
