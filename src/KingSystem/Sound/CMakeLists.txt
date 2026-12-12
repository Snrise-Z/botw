add_subdirectory(Actor)

target_sources(uking PRIVATE
  sndBgm.h
  sndEnvSeEmitPoint.h
  sndEnvSePointMgr.h
  sndFxMgr.h
  sndInfoData.cpp
  sndInfoData.h
  sndMusicDefinition.cpp
  sndMusicDefinition.h
  sndMusicInfo.cpp
  sndMusicInfo.h
  sndOcclusionMgr.h
  sndResourceList.h
  sndResourceManager.h
  sndSound.cpp
  sndSound.h
  sndSoundReverbArea.cpp
  sndSoundReverbArea.h
  sndSoundReverbAreaMgr.h
  sndSoundVoiceLimiter.cpp
  sndSoundVoiceLimiter.h
  sndUiSoundMgr.cpp
  sndUiSoundMgr.h
  sndWindEnvSound.cpp
  sndWindEnvSound.h
)
