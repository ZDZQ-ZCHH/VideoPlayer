// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "UObject/NoExportTypes.h"
#include "Slate/SlateTextures.h"
#include "Textures/SlateShaderResource.h"
#include <memory>
struct FVideoPlayerOption;
class FSlateShaderResource;
class FVideoPlayerSoundGenerator;
/**
 * 
 */

namespace videoplayer {
	struct VideoSize {
		std::atomic<int>  width;
		std::atomic<int>  height;
	};
}

class VIDEOPLAYERCORE_API UVideoPlayerControl
{
public:
	DECLARE_MULTICAST_DELEGATE_ThreeParams(FOnLoadStatus, FString, int, FString);
	DECLARE_MULTICAST_DELEGATE_TwoParams(FOnTextureSync, UTexture2D*, UTexture2D*);
	virtual FOnLoadStatus& OnLoadStatus()=0;
	virtual FOnTextureSync& OnTextureSync() = 0;
	virtual UTexture2D* GetTexture2D()=0;
	virtual void Close();
	virtual bool Open(FString URL, FVideoPlayerOption& option);
	virtual void SetSound(TSharedPtr<FVideoPlayerSoundGenerator, ESPMode::ThreadSafe> SoundGenerator);
	virtual void Pause();
	virtual void Resume();
	virtual void Speed(uint32);
	virtual void AddSize(std::shared_ptr<videoplayer::VideoSize> size);
	virtual void DelSize(std::shared_ptr<videoplayer::VideoSize> size);
	virtual int  Duration();
	virtual bool Seek(int ms);
	virtual void ProgressSynchro(bool synchro);
	virtual ~UVideoPlayerControl();
	UVideoPlayerControl();
};

namespace videoplayer {
	VIDEOPLAYERCORE_API TSharedPtr<UVideoPlayerControl, ESPMode::ThreadSafe> GetControl();
	VIDEOPLAYERCORE_API void OnBeginPIE(bool);
	VIDEOPLAYERCORE_API void OnEndPIE(bool);
	VIDEOPLAYERCORE_API void WritePic(int Height, int Width, void* data, FString prefix, int index);

}