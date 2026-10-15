// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "VideoPlayerControl.h"
#include "VideoPlayerData.h"
#include <map>
#include <atomic>
//#include "VideoPlayerControlImp.generated.h"
class UVideoPlayerControlImp;
class FVideoPlayerSoundGenerator;
namespace videoplayer {
	class CAntCompose : public AntCompose {
	public:
		CAntCompose();
		virtual ~CAntCompose();
		virtual void UpdateTexture(std::shared_ptr < videoplayer::CFrameBuffer >, std::shared_ptr<CFrameBuffer>);
		virtual void Duration(uint32_t);
		virtual void Position(uint32_t);
		virtual void ReOpen();
		virtual void StartAudio(int InSampleRate, size_t NChannels);
		virtual void AddAudio(const float* AudioData, int InSampleRate, size_t NChannels, size_t NFrames);
		virtual bool GetSize(int&,int&);
		virtual std::shared_ptr<FThread> SelfThread(FThread*);
		virtual void OnLoadStatus(FString, int, FString Desc);
		virtual uint32 Speed();
		void SetOwner(TWeakPtr<UVideoPlayerControlImp, ESPMode::ThreadSafe> T);
		void SetSound(TSharedPtr<FVideoPlayerSoundGenerator, ESPMode::ThreadSafe> SoundGenerator);
		void AddSize(std::shared_ptr<videoplayer::VideoSize> size);
		void DelSize(std::shared_ptr<videoplayer::VideoSize> size);
		void AutoSize(bool autoSize);
		int32 Duration();
		virtual void Speed(uint32 sp);
		UTexture2D* GetTexture2D();
	private:
		std::shared_ptr<videoplayer::VideoSize> pre_size;
		TArray<std::shared_ptr<videoplayer::VideoSize>> Sizes;
		TWeakPtr<UVideoPlayerControlImp, ESPMode::ThreadSafe> Owner;
		std::shared_ptr < videoplayer::CFrameBuffer > Buffer;
		uint32_t duration;
		uint32_t position;
		std::atomic<bool> bAutoSize;
		std::atomic<uint32> speed;
		TWeakPtr<FVideoPlayerSoundGenerator, ESPMode::ThreadSafe> SoundGenerator;
	};
}

/**
 * 
 */
//UCLASS()
class UVideoPlayerControlImp : public UVideoPlayerControl/*,public videoplayer::AntCompose*//*,public TSharedFromThis<UVideoPlayerControlImp, ESPMode::ThreadSafe>*/
{
	//GENERATED_UCLASS_BODY()
public:
	UVideoPlayerControlImp();
	~UVideoPlayerControlImp();
	//void RegisteredSkin(UObject* Skin);
	//virtual void UnregisteredSkin(UObject* Skin);
	virtual FOnLoadStatus& OnLoadStatus();
	virtual FOnTextureSync& OnTextureSync();
	virtual UTexture2D* GetTexture2D();
	virtual bool Open(FString URL, FVideoPlayerOption& option);
	virtual void SetSound(TSharedPtr<FVideoPlayerSoundGenerator, ESPMode::ThreadSafe> SoundGenerator);
	virtual void Pause();
	virtual void Resume();
	virtual void Speed(uint32);
	virtual void AddSize(std::shared_ptr<videoplayer::VideoSize> size);
	virtual void DelSize(std::shared_ptr<videoplayer::VideoSize> size);
	//virtual void UpdateTexture(std::shared_ptr < videoplayer:: CFrameBuffer > );
	//virtual void Duration(uint32_t);
	//virtual void Position(uint32_t);
	virtual int  Duration();
	virtual bool Seek(int pos);
	virtual void ProgressSynchro(bool synchro);
	virtual void ReOpen();
	void SetOwner(TWeakPtr<UVideoPlayerControlImp, ESPMode::ThreadSafe> T);
	void Close();
	FGuid Group();
	std::shared_ptr<videoplayer::FThread> SelfThread(videoplayer::FThread*);

	void OnLoadStatusH(FString, int, FString Desc);
	void OnTextureSyncH(UTexture2D*, UTexture2D*);
private:
	bool Open(FString URL);

private:
	FOnLoadStatus _OnLoadStatus;
	FOnTextureSync _OnTextureSync;
	videoplayer::FThreadRead::Option opt;
	FString URL;
	std::shared_ptr<videoplayer::FThreadRead> Read;
	std::shared_ptr < videoplayer::CFrameBuffer > Buffer;
	uint32_t duration;
	uint32_t position;
	std::shared_ptr<videoplayer::CAntCompose> Compose;
	TWeakPtr<UVideoPlayerControlImp, ESPMode::ThreadSafe> This;
};
