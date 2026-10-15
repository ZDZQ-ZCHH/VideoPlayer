// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Kismet/BlueprintFunctionLibrary.h"
#include "VideoPlayerFuncLib.generated.h"

class UVideoPlayer;
/**
 * 
 */
UCLASS()
class VIDEOPLAYER_API UVideoPlayerFuncLib : public UBlueprintFunctionLibrary
{
	GENERATED_BODY()
public:
	UFUNCTION(BlueprintCallable, Category = "Video Player")
	static UVideoPlayer* Copy(UVideoPlayer* from, UVideoPlayer* to);
};
