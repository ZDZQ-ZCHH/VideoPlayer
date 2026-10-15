// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "UObject/NoExportTypes.h"
#include "VideoPlayerOption.generated.h"

/**
 * 
 */
USTRUCT(BlueprintType, Blueprintable)
struct VIDEOPLAYERCORE_API FVideoPlayerOption
{
	GENERATED_USTRUCT_BODY()
public:
	/** Package Cache Number */
	UPROPERTY(BlueprintReadWrite, EditAnywhere, meta = (DisplayName = "Package Cache Number", UIMin = 30), Category = "Video Player")
	int PkgCacheNumber;

	/** Package Cache Number */
	UPROPERTY(BlueprintReadWrite, EditAnywhere, meta = (DisplayName = "Wait Time", UIMin = 1), Category = "Video Player")
	int WaitTime;

	/** Package Cache Number */
	UPROPERTY(BlueprintReadWrite, EditAnywhere, meta = (DisplayName = "Hard ware"), Category = "Video Player")
	bool Hardware;

	/** Repeat Play */
	UPROPERTY(BlueprintReadWrite, EditAnywhere, meta = (DisplayName = "Repeat Play"), Category = "Video Player")
	bool Repeat;

	/** Repeat Play */
	UPROPERTY(BlueprintReadWrite, EditAnywhere, meta = (DisplayName = "Silent"), Category = "Video Player")
	bool Silent;

	/** Repeat Play */
	//UPROPERTY(BlueprintReadWrite, EditAnywhere, meta = (DisplayName = "Auto Size"), Category = "Video Player")
	//bool AutoSize;

	/**
	* param for avformat_open_input
	* timeout 1000 ms
	* scan_all_pmts 1
	**/
	UPROPERTY(BlueprintReadWrite, EditAnywhere, meta = (DisplayName = "FFmpeg Dictionary"), Category = "Video Player")
	TMap<FString, FString> FFmpegDictionary;

	FVideoPlayerOption();
};
