// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/Widget.h"
#include <memory>
#include "Delegates/DelegateCombinations.h"
#include "Containers/Map.h"
#include "VideoPlayerOption.h"
#include "VideoPlayer.generated.h"

class AVideoPlayerActor;
class SVideoPlayerWidget;
class UVideoPlayerControl;
struct FVideoPlayerOption;
//UCLASS()
//class VideoPlayer_API UVideoPlayerCopy : public UObject
//{
//	GENERATED_UCLASS_BODY()
//public:
//	std::shared_ptr<UVideoPlayerControl>& Control();
//private:
//	std::shared_ptr<UVideoPlayerControl> _Control;
//};

UENUM(BlueprintType, Blueprintable)
enum class VIDEO_PLAYER_SPEED : uint8{
	VIDEO_PLAYER_SPEED_050  UMETA(DisplayName = "0.5x"),     // 0.5
	VIDEO_PLAYER_SPEED_075  UMETA(DisplayName = "0.75x"),     // 0.75
	VIDEO_PLAYER_SPEED_100  UMETA(DisplayName = "1.0x"),    // 1.0
	VIDEO_PLAYER_SPEED_125  UMETA(DisplayName = "1.25x"),    // 1.25
	VIDEO_PLAYER_SPEED_150  UMETA(DisplayName = "1.5x"),    // 1.5
	VIDEO_PLAYER_SPEED_175  UMETA(DisplayName = "1.75x"),    // 1.75
	VIDEO_PLAYER_SPEED_200  UMETA(DisplayName = "2.0x"),    // 2
	VIDEO_PLAYER_SPEED_225  UMETA(DisplayName = "2.25x"),    // 2.25
	VIDEO_PLAYER_SPEED_250  UMETA(DisplayName = "2.5x"),    // 2.5
	VIDEO_PLAYER_SPEED_300  UMETA(DisplayName = "3.0x"),    // 3
};

/**
 * 
 */
UCLASS(BlueprintType, Blueprintable)
class VIDEOPLAYER_API UVideoPlayer : public UWidget
{
	GENERATED_UCLASS_BODY()
public:
	DECLARE_DYNAMIC_MULTICAST_DELEGATE_ThreeParams(FOnLoadStatus, FString, URL, int, status,FString,Desc);
	DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FOnTextureSync, UTexture2D*, NEW, UTexture2D*, OLD);
public:
	UPROPERTY(BlueprintAssignable, Category = "Video Player")
	FOnLoadStatus OnLoadStatus;

	UPROPERTY(BlueprintAssignable, Category = "Video Player")
	FOnTextureSync OnTextureSync;
	/**
	 * Open the specified URL or file
	 */
	UFUNCTION(BlueprintCallable, Category = "Video Player")
	bool Open(FString URL, FVideoPlayerOption Option);
	/**
	 * Close vedio
	 */
	UFUNCTION(BlueprintCallable, Category = "Video Player")
	void Close();
	/**
	 * Default Option
	 */
	UFUNCTION(BlueprintCallable, Category = "Video Player")
	FVideoPlayerOption DefaultOption();

	UFUNCTION(BlueprintCallable, Category = "Video Player")
	void Slient(bool YesNo=false);

	UFUNCTION(BlueprintCallable, Category = "Video Player")
	void Pause();

	UFUNCTION(BlueprintCallable, Category = "Video Player")
	void Resume();

	/**
	 * Sound regulation
	 * value : Zoom factor,if zero will Turn off sound.
	 *         100 No sound amplification or reduction .
	 *         Max 500
	 */
	UFUNCTION(BlueprintCallable, Category = "Video Player")
	void Volume(int value=100);

	/**
	 * Sound speed
	 * value : Zoom factor,if zero will Turn off sound.
	 *         100 No sound amplification or reduction .
	 *         Max 500
	 */
	UFUNCTION(BlueprintCallable, Category = "Video Player")
	void Speed(VIDEO_PLAYER_SPEED value= VIDEO_PLAYER_SPEED::VIDEO_PLAYER_SPEED_100);


	/**
	 * Get video total duration ,unit ms
	 */
	UFUNCTION(BlueprintCallable, Category = "Video Player")
	int Duration() const;

	/**
	 * Seek video to postion ,unit ms
	 */
	UFUNCTION(BlueprintCallable, Category = "Video Player")
	bool Seek(int ms);


	/**
	 * get current texture
	 */
	UFUNCTION(BlueprintCallable, Category = "Video Player")
	UTexture2D* Texture2D();

	void CopyFrom(UVideoPlayer* From);

	virtual void BeginDestroy() override;

protected:
	virtual TSharedRef<SWidget> RebuildWidget() override;

	void OnLoadStatusH(FString URL,int status,FString Desc);
	void OnTextureSyncH(UTexture2D* NEW,UTexture2D* OLD);
	void BindHandle();
	void UnBindHandle();
	AVideoPlayerActor* GetSoundActor();
private:
	TSharedPtr<SVideoPlayerWidget> Widget;
	TSharedPtr<UVideoPlayerControl, ESPMode::ThreadSafe> Control;
	AVideoPlayerActor* SoundActor;
	FDelegateHandle load_status_handle;
	FDelegateHandle texture_sync_handle;
};
