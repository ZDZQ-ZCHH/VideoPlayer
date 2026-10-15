// Fill out your copyright notice in the Description page of Project Settings.


#include "VideoPlayerFuncLib.h"
#include "VideoPlayer.h"


UVideoPlayer* UVideoPlayerFuncLib::Copy(UVideoPlayer* from, UVideoPlayer* to) {
	if(to)to->CopyFrom(from);
	return to;
}