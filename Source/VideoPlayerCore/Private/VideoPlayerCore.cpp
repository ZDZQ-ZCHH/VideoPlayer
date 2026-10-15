// Copyright Epic Games, Inc. All Rights Reserved.

#include "VideoPlayerCore.h"
#include "VideoPlayerLog.h"
#include "FFmpegLib.h"
#include "ffmpeg.hpp"
#include "VideoPlayerControl.h"
#include "IFFmpgeLoad.h"
#define LOCTEXT_NAMESPACE "FVideoPlayerCoreModule"

DEFINE_LOG_CATEGORY(VideoPlayerLog);


namespace videoplayer {
	void FFmpegLog(void* ptr, int level, const char* fmt, va_list vl);
}

void FVideoPlayerCoreModule::StartupModule()
{
	IFFmpgeLoad::get();
	// This code will execute after your module is loaded into memory; the exact timing is specified in the .uplugin file per-module
	//IFFmpegLIB::get()->LoadCEF3Modules();
	if (FFmpegCall(av_log_set_level)) {
		FFmpegCall(av_log_set_level)(AV_LOG_WARNING);// AV_LOG_VERBOSE AV_LOG_INFO AV_LOG_DEBUG
	}
	if (FFmpegCall(av_log_set_callback)) {
		FFmpegCall(av_log_set_callback)(videoplayer::FFmpegLog);
	}
	//avdevice_register_all();
	//av_regisger_all();
	//avcodec_register_all();
	if (FFmpegCall(avdevice_register_all)) {
		FFmpegCall(avdevice_register_all)();
	}
	if (FFmpegCall(avformat_network_init)) {
		FFmpegCall(avformat_network_init)();
	}
}

void FVideoPlayerCoreModule::ShutdownModule()
{
	// This function may be called during shutdown to clean up your module.  For modules that support dynamic reloading,
	// we call this function before unloading the module.
	videoplayer::OnEndPIE(false);
}

#undef LOCTEXT_NAMESPACE

IMPLEMENT_MODULE(FVideoPlayerCoreModule, VideoPlayerCore)
