// Fill out your copyright notice in the Description page of Project Settings.


#include "IFFmpgeLoad.h"
#include "VideoPlayerFFmpeg.h"
#include "GenericPlatform/GenericPlatformProcess.h"
#include "GenericPlatform/GenericPlatformMisc.h"
#if PLATFORM_WINDOWS
#include "Windows/WindowsPlatformProcess.h"
#include "Windows/WindowsPlatformMisc.h"
#elif PLATFORM_LINUX
#include "Linux/LinuxPlatformProcess.h"
#include "Linux/LinuxPlatformMisc.h"
#elif PLATFORM_MAC
#include "Mac/MacPlatformProcess.h"
#include "Mac/MacPlatformMisc.h"
#endif
#include "HAL/FileManager.h"
#include "VideoPlayerLog.h"
#include "Interfaces/IPluginManager.h"
#include <map>
#include <string>

namespace videoplayer {
#define FFmpegDef(name) f_##name v_##name = nullptr
	FFmpegDef(av_strerror);
	FFmpegDef(av_frame_unref);
	FFmpegDef(av_frame_free);
	FFmpegDef(av_frame_alloc);
	FFmpegDef(av_frame_clone);
	FFmpegDef(av_gettime_relative);
	FFmpegDef(av_hwframe_transfer_data);
	FFmpegDef(av_hwdevice_ctx_create);
	FFmpegDef(av_buffer_ref);
	FFmpegDef(av_buffer_unref);
	FFmpegDef(av_pix_fmt_desc_get);
	FFmpegDef(av_dict_free);
	FFmpegDef(av_dict_set);
	FFmpegDef(av_dict_get);
	FFmpegDef(av_channel_layout_copy);
	FFmpegDef(av_channel_layout_compare);
	FFmpegDef(av_samples_alloc_array_and_samples);
	FFmpegDef(av_freep);
	FFmpegDef(av_samples_alloc);
	FFmpegDef(av_image_fill_arrays);
	FFmpegDef(av_malloc);
	FFmpegDef(av_mallocz);
	FFmpegDef(av_log_set_level);
	FFmpegDef(av_log_set_callback);
	FFmpegDef(av_log_get_level);
	FFmpegDef(avcodec_receive_frame);
	FFmpegDef(avcodec_send_packet);
	FFmpegDef(av_packet_unref);
	FFmpegDef(av_packet_ref);
	FFmpegDef(av_packet_free);
	FFmpegDef(av_packet_alloc);
	FFmpegDef(av_packet_clone);
	FFmpegDef(avcodec_find_decoder);
	FFmpegDef(avcodec_alloc_context3);
	FFmpegDef(avcodec_free_context);
	FFmpegDef(avcodec_parameters_to_context);
	FFmpegDef(avcodec_get_hw_config);
	FFmpegDef(avcodec_open2);
	FFmpegDef(av_parser_init);
	FFmpegDef(av_parser_parse2);
	FFmpegDef(av_parser_close);
	FFmpegDef(avformat_alloc_context);
	FFmpegDef(avformat_open_input);
	FFmpegDef(avformat_close_input);
	FFmpegDef(av_format_inject_global_side_data);
	FFmpegDef(av_find_best_stream);
	FFmpegDef(avformat_find_stream_info);
	FFmpegDef(av_dump_format);
	FFmpegDef(avformat_seek_file);
	FFmpegDef(avformat_network_init);
	FFmpegDef(av_read_frame);
	FFmpegDef(swr_alloc);
	FFmpegDef(swr_init);
	FFmpegDef(swr_free);
	FFmpegDef(swr_alloc_set_opts2);
	FFmpegDef(swr_alloc_set_opts);
	FFmpegDef(swr_convert);
	FFmpegDef(sws_getCachedContext);
	FFmpegDef(sws_freeContext);
	FFmpegDef(sws_scale);
	FFmpegDef(avdevice_register_all);
#undef FFmpegDef
}

class CFFmpgeLoad : public IFFmpgeLoad {
public:
	struct LibInfo{
		LibInfo(std::string m,std::string n, void* l=nullptr) {
			module = UTF8_TO_TCHAR(m.c_str());
			Name = UTF8_TO_TCHAR(n.c_str());
			lib = l;
		}
		FString module;
		FString Name;
		void* lib;
		bool operator==(const FString& m)const {
			return module == m;
		}
	};

	CFFmpgeLoad();
	void InitLibName();
	FString LibPath();
	void* GetLib(std::string& module);
	void* GetFunc(std::string module, std::string name);
	void* LoadLib(FString path);
	void LoadFunc() ;
	void UnloadFunc() ;
	TArray<LibInfo> Libs;
};

bool operator==(const CFFmpgeLoad::LibInfo& info,const FString& m) {
	return info.module == m;
}

void* CFFmpgeLoad::LoadLib(FString name) {
	if (name.Len()==0)return nullptr;
	FString file_path = FPaths::Combine(*LibPath(), *name);
	void* Handle = FPlatformProcess::GetDllHandle(*file_path);
	if (!Handle)
	{
		int32 ErrorNum = FPlatformMisc::GetLastError();
		TCHAR ErrorMsg[1024];
		FPlatformMisc::GetSystemErrorMessage(ErrorMsg, 1024, ErrorNum);
		UE_LOG(VideoPlayerLog, Error, TEXT("Failed to get ffmpeg lib handle for %s: %s (%d)"), *file_path, ErrorMsg, ErrorNum);
	}
	return Handle;
}

void* CFFmpgeLoad::GetLib(std::string& module) {
	FString m = UTF8_TO_TCHAR(module.c_str());
	for (auto& it : Libs) {
		if (it.module == m)return it.lib;
	}
	//if (Libs.Contains(module))return Libs.FindByKey(m)->lib;
	return nullptr;
}

void* CFFmpgeLoad::GetFunc(std::string module, std::string name) {
	FString Name = UTF8_TO_TCHAR(name.c_str());
	void* m = GetLib(module);
	if (nullptr == m) {
		UE_LOG(VideoPlayerLog, Error, TEXT("GetFunc module:%s = nullptr function:%s load failed!"), UTF8_TO_TCHAR(module.c_str()), *Name);
		return nullptr;
	}
	void* func = FPlatformProcess::GetDllExport(m, *Name);
	if (func == nullptr) {
		UE_LOG(VideoPlayerLog, Error, TEXT("GetFunc module:%s function:%s = nullptr load failed!"), UTF8_TO_TCHAR(module.c_str()), *Name);
		return nullptr;
	}
	return func;
}

FString CFFmpgeLoad::LibPath() {
	TSharedPtr<IPlugin> Plugin = IPluginManager::Get().FindPlugin(TEXT("VideoPlayer"));
	const FString BaseDir = FPaths::ConvertRelativePathToFull(Plugin->GetBaseDir());
	FString LibPath;
	FString Version = FString::Printf(TEXT("%d.%d"), FFMPEG_MAJOR, FFMPEG_MINOR);
#if PLATFORM_WINDOWS
	LibPath = FPaths::Combine(*BaseDir, TEXT("Source/ThirdParty/VideoPlayerFfmpeg"), *Version, TEXT("Win64/lib"));
#elif PLATFORM_MAC
	LibPath = FPaths::Combine(*BaseDir, TEXT("Source/ThirdParty/VideoPlayerFfmpeg"), *Version, TEXT("mac/lib"));
#elif PLATFORM_LINUX
	LibPath = FPaths::Combine(*BaseDir, TEXT("Source/ThirdParty/VideoPlayerFfmpeg"), *Version, TEXT("Linux/lib"));
#elif PLATFORM_ANDROID
	LibPath = FPaths::Combine(*BaseDir, TEXT("Source/ThirdParty/VideoPlayerFfmpeg"), *Version, TEXT("Android/lib"));
#endif
	return LibPath;
}

void CFFmpgeLoad::InitLibName() {
	FString envName;
#if PLATFORM_WINDOWS
	envName = TEXT("Path");
#   if FFMPEG_MAJOR==6
	Libs.Add({ "avutil","avutil-58.dll" });
	Libs.Add({ "swresample","swresample-4.dll" });
	Libs.Add({ "swscale","swscale-7.dll" });
	Libs.Add({ "postproc","postproc-57.dll" });
	Libs.Add({ "avcodec","avcodec-60.dll" });
	Libs.Add({ "avformat","avformat-60.dll" });
	Libs.Add({ "avfilter","avfilter-9.dll" });
	Libs.Add({ "avdevice","avdevice-60.dll" });
#   else if FFMPEG_MAJOR==4
	Libs.Add({ "avutil","avutil-56.dll" });
	Libs.Add({ "swresample","swresample-3.dll" });
	Libs.Add({ "swscale","swscale-5.dll" });
	Libs.Add({ "avcodec","avcodec-58.dll" });
	Libs.Add({ "avformat","avformat-58.dll" });
	Libs.Add({ "avfilter","avfilter-7.dll" });
	Libs.Add({ "avdevice","avdevice-58.dll" });
#   endif
#elif PLATFORM_MAC
	envName = TEXT("LD_LIBRARY_PATH");
	Libs.Add({ "avutil","libavutil.so" });
	Libs.Add({ "swresample","libswresample.so" });
	Libs.Add({ "swscale","libswscale.so" });
	Libs.Add({ "avcodec","libavcodec.so" });
	Libs.Add({ "avformat","libavformat.so" });
	Libs.Add({ "avfilter","libavfilter.so" });
	Libs.Add({ "avdevice","libavdevice.so" });
#elif PLATFORM_LINUX
	envName = TEXT("LD_LIBRARY_PATH");
	Libs.Add({ "avutil","libavutil.so" });
	Libs.Add({ "swresample","libswresample.so" });
	Libs.Add({ "swscale","libswscale.so" }); 
	Libs.Add({ "avcodec","libavcodec.so" });
	Libs.Add({ "avformat","libavformat.so" });
	// Keep Linux runtime dependencies minimal: current playback path doesn't require avfilter/avdevice.
	// Some FFmpeg builds link avfilter against extra libs (e.g. glslang), which may be absent on target machines.
#elif PLATFORM_ANDROID
	//Libs.Add({ "avutil","libavutil.so" });
	//Libs.Add({ "swresample","libswresample.so" });
	//Libs.Add({ "swscale","libswscale.so" });
	//Libs.Add({ "avcodec","libavcodec.so" });
	//Libs.Add({ "avformat","libavformat.so" });
	//Libs.Add({ "avfilter","libavfilter.so" });
	//Libs.Add({ "avdevice","libavdevice.so" });
#endif
	FString libPath = LibPath();
	FString envPath = FPlatformMisc::GetEnvironmentVariable(*envName);
#if PLATFORM_LINUX || PLATFORM_MAC
	const TCHAR* PathSeparator = TEXT(":");
#else
	const TCHAR* PathSeparator = TEXT(";");
#endif
	if (!envPath.IsEmpty()) {
		envPath += PathSeparator;
	}
	envPath += libPath;
	FPlatformMisc::SetEnvironmentVar(*envName, *envPath);
	FPlatformProcess::PushDllDirectory(*libPath);
	for (auto& it : Libs) {
		it.lib = LoadLib(it.Name);
	}
	FPlatformProcess::PopDllDirectory(*libPath);
}

CFFmpgeLoad::CFFmpgeLoad() {
	InitLibName();
	LoadFunc();
}

void CFFmpgeLoad::LoadFunc() {
#if !PLATFORM_ANDROID
#define GetMoudleFunc(module,name) \
	videoplayer::v_##name = (f_##name)GetFunc(#module,#name)
#else
#define GetMoudleFunc(module,name) 
#endif

	GetMoudleFunc(avutil, av_strerror);
	GetMoudleFunc(avutil, av_frame_unref);
	GetMoudleFunc(avutil, av_frame_free);
	GetMoudleFunc(avutil, av_frame_alloc);
	GetMoudleFunc(avutil, av_frame_clone);
	GetMoudleFunc(avutil, av_gettime_relative);
	GetMoudleFunc(avutil, av_hwframe_transfer_data);
	GetMoudleFunc(avutil, av_hwdevice_ctx_create);
	GetMoudleFunc(avutil, av_buffer_ref);
	GetMoudleFunc(avutil, av_buffer_unref);
	GetMoudleFunc(avutil, av_pix_fmt_desc_get);
	GetMoudleFunc(avutil, av_dict_free);
	GetMoudleFunc(avutil, av_dict_set);
	GetMoudleFunc(avutil, av_dict_get);
#if FFMPEG_MAJOR==6
	GetMoudleFunc(avutil, av_channel_layout_copy);
	GetMoudleFunc(avutil, av_channel_layout_compare);
#else 
	videoplayer::v_av_channel_layout_copy = av_channel_layout_copy;
	videoplayer::v_av_channel_layout_compare = av_channel_layout_compare;
#endif
	GetMoudleFunc(avutil, av_samples_alloc_array_and_samples);
	GetMoudleFunc(avutil, av_freep);
	GetMoudleFunc(avutil, av_samples_alloc);
	GetMoudleFunc(avutil, av_image_fill_arrays);
	GetMoudleFunc(avutil, av_malloc);
	GetMoudleFunc(avutil, av_mallocz);
	GetMoudleFunc(avutil, av_log_set_level);
	GetMoudleFunc(avutil, av_log_set_callback);
	GetMoudleFunc(avutil, av_log_get_level);
	GetMoudleFunc(avcodec, avcodec_receive_frame);
	GetMoudleFunc(avcodec, avcodec_send_packet);
	GetMoudleFunc(avcodec, av_packet_unref);
	GetMoudleFunc(avcodec, av_packet_ref);
	GetMoudleFunc(avcodec, av_packet_free);
	GetMoudleFunc(avcodec, av_packet_alloc);
	GetMoudleFunc(avcodec, av_packet_clone);
	GetMoudleFunc(avcodec, avcodec_find_decoder);
	GetMoudleFunc(avcodec, avcodec_alloc_context3);
	GetMoudleFunc(avcodec, avcodec_free_context);
	GetMoudleFunc(avcodec, avcodec_parameters_to_context);
	GetMoudleFunc(avcodec, avcodec_get_hw_config);
	GetMoudleFunc(avcodec, avcodec_open2);
	GetMoudleFunc(avcodec, av_parser_init);
	GetMoudleFunc(avcodec, av_parser_parse2);
	GetMoudleFunc(avcodec, av_parser_close);
	GetMoudleFunc(avformat, avformat_alloc_context);
	GetMoudleFunc(avformat, avformat_open_input);
	GetMoudleFunc(avformat, avformat_close_input);
	GetMoudleFunc(avformat, av_format_inject_global_side_data);
	GetMoudleFunc(avformat, av_find_best_stream);
	GetMoudleFunc(avformat, avformat_find_stream_info);
	GetMoudleFunc(avformat, av_dump_format);
	GetMoudleFunc(avformat, avformat_seek_file);
	GetMoudleFunc(avformat, avformat_network_init);
	GetMoudleFunc(avformat, av_read_frame);
	GetMoudleFunc(swresample, swr_alloc);
	GetMoudleFunc(swresample, swr_init);
	GetMoudleFunc(swresample, swr_free);
#if FFMPEG_MAJOR==6
	GetMoudleFunc(swresample, swr_alloc_set_opts2);
#else 
	videoplayer::v_swr_alloc_set_opts2 = swr_alloc_set_opts2;
#endif
	GetMoudleFunc(swresample, swr_alloc_set_opts);
	GetMoudleFunc(swresample, swr_convert);
	GetMoudleFunc(swscale, sws_getCachedContext);
	GetMoudleFunc(swscale, sws_freeContext);
	GetMoudleFunc(swscale, sws_scale);
	std::string avdeviceModule("avdevice");
	if (GetLib(avdeviceModule) != nullptr) {
		GetMoudleFunc(avdevice, avdevice_register_all);
	}
}

void CFFmpgeLoad::UnloadFunc() {
	for (int id = Libs.Num()-1; id; id--) {
		FPlatformProcess::FreeDllHandle(Libs[id].lib);
	}
	Libs.Empty();
}

IFFmpgeLoad* IFFmpgeLoad::get() {
	static CFFmpgeLoad* load=nullptr;
	if (nullptr == load) {
		load = new CFFmpgeLoad;
	}
	return load;
}

namespace videoplayer
{
	bool EnsureFFmpegLoaded()
	{
		IFFmpgeLoad::get();
		return FFmpegCall(avcodec_find_decoder)
			&& FFmpegCall(avcodec_alloc_context3)
			&& FFmpegCall(avcodec_open2)
			&& FFmpegCall(avcodec_send_packet)
			&& FFmpegCall(avcodec_receive_frame)
			&& FFmpegCall(av_parser_init)
			&& FFmpegCall(av_parser_parse2)
			&& FFmpegCall(av_parser_close)
			&& FFmpegCall(av_packet_alloc)
			&& FFmpegCall(av_frame_alloc)
			&& FFmpegCall(av_malloc)
			&& FFmpegCall(av_mallocz)
			&& FFmpegCall(sws_getCachedContext)
			&& FFmpegCall(sws_scale);
	}

	bool EnsureFFmpegHardwareLoaded()
	{
		return EnsureFFmpegLoaded()
			&& FFmpegCall(avcodec_get_hw_config)
			&& FFmpegCall(av_hwdevice_ctx_create)
			&& FFmpegCall(av_hwframe_transfer_data)
			&& FFmpegCall(av_buffer_ref)
			&& FFmpegCall(av_buffer_unref)
			&& FFmpegCall(av_pix_fmt_desc_get)
			&& FFmpegCall(av_frame_unref);
	}

	FString FFmpegErrorString(int ErrorCode)
	{
		if (!EnsureFFmpegLoaded() || !FFmpegCall(av_strerror))
		{
			return FString::Printf(TEXT("FFmpeg error %d"), ErrorCode);
		}

		char ErrorBuffer[AV_ERROR_MAX_STRING_SIZE] = { 0 };
		FFmpegCall(av_strerror)(ErrorCode, ErrorBuffer, AV_ERROR_MAX_STRING_SIZE);
		return UTF8_TO_TCHAR(ErrorBuffer);
	}

	const AVCodec* FFmpegAvcodecFindDecoder(AVCodecID CodecId)
	{
		return EnsureFFmpegLoaded() ? FFmpegCall(avcodec_find_decoder)(CodecId) : nullptr;
	}

	AVCodecContext* FFmpegAvcodecAllocContext3(const AVCodec* Codec)
	{
		return EnsureFFmpegLoaded() ? FFmpegCall(avcodec_alloc_context3)(Codec) : nullptr;
	}

	int FFmpegAvcodecOpen2(AVCodecContext* Context, const AVCodec* Codec, AVDictionary** Options)
	{
		return EnsureFFmpegLoaded() ? FFmpegCall(avcodec_open2)(Context, Codec, Options) : AVERROR_EXTERNAL;
	}

	void FFmpegAvcodecFreeContext(AVCodecContext** Context)
	{
		if (Context && *Context && EnsureFFmpegLoaded())
		{
			FFmpegCall(avcodec_free_context)(Context);
		}
	}

	int FFmpegAvcodecSendPacket(AVCodecContext* Context, const AVPacket* Packet)
	{
		return EnsureFFmpegLoaded() ? FFmpegCall(avcodec_send_packet)(Context, Packet) : AVERROR_EXTERNAL;
	}

	int FFmpegAvcodecReceiveFrame(AVCodecContext* Context, AVFrame* Frame)
	{
		return EnsureFFmpegLoaded() ? FFmpegCall(avcodec_receive_frame)(Context, Frame) : AVERROR_EXTERNAL;
	}

	const AVCodecHWConfig* FFmpegAvcodecGetHwConfig(const AVCodec* Codec, int Index)
	{
		return EnsureFFmpegHardwareLoaded() ? FFmpegCall(avcodec_get_hw_config)(Codec, Index) : nullptr;
	}

	int FFmpegAvHwdeviceCtxCreate(
		AVBufferRef** DeviceContext,
		AVHWDeviceType DeviceType,
		const char* Device,
		AVDictionary* Options,
		int Flags)
	{
		return EnsureFFmpegHardwareLoaded()
			? FFmpegCall(av_hwdevice_ctx_create)(DeviceContext, DeviceType, Device, Options, Flags)
			: AVERROR_EXTERNAL;
	}

	int FFmpegAvHwframeTransferData(AVFrame* Destination, const AVFrame* Source, int Flags)
	{
		return EnsureFFmpegHardwareLoaded()
			? FFmpegCall(av_hwframe_transfer_data)(Destination, Source, Flags)
			: AVERROR_EXTERNAL;
	}

	AVBufferRef* FFmpegAvBufferRef(const AVBufferRef* Buffer)
	{
		return EnsureFFmpegHardwareLoaded() ? FFmpegCall(av_buffer_ref)(Buffer) : nullptr;
	}

	void FFmpegAvBufferUnref(AVBufferRef** Buffer)
	{
		if (Buffer && *Buffer && EnsureFFmpegHardwareLoaded())
		{
			FFmpegCall(av_buffer_unref)(Buffer);
		}
	}

	bool FFmpegIsHardwarePixelFormat(AVPixelFormat PixelFormat)
	{
		if (!EnsureFFmpegHardwareLoaded())
		{
			return false;
		}

		const AVPixFmtDescriptor* Descriptor = FFmpegCall(av_pix_fmt_desc_get)(PixelFormat);
		return Descriptor && (Descriptor->flags & AV_PIX_FMT_FLAG_HWACCEL) != 0;
	}

	AVCodecParserContext* FFmpegAvParserInit(int CodecId)
	{
		return EnsureFFmpegLoaded() ? FFmpegCall(av_parser_init)(CodecId) : nullptr;
	}

	int FFmpegAvParserParse2(
		AVCodecParserContext* ParserContext,
		AVCodecContext* CodecContext,
		uint8_t** OutData,
		int* OutSize,
		const uint8_t* InputData,
		int InputSize,
		int64_t Pts,
		int64_t Dts,
		int64_t Pos)
	{
		return EnsureFFmpegLoaded()
			? FFmpegCall(av_parser_parse2)(ParserContext, CodecContext, OutData, OutSize, InputData, InputSize, Pts, Dts, Pos)
			: AVERROR_EXTERNAL;
	}

	void FFmpegAvParserClose(AVCodecParserContext* ParserContext)
	{
		if (ParserContext && EnsureFFmpegLoaded())
		{
			FFmpegCall(av_parser_close)(ParserContext);
		}
	}

	AVPacket* FFmpegAvPacketAlloc()
	{
		return EnsureFFmpegLoaded() ? FFmpegCall(av_packet_alloc)() : nullptr;
	}

	void FFmpegAvPacketFree(AVPacket** Packet)
	{
		if (Packet && *Packet && EnsureFFmpegLoaded())
		{
			FFmpegCall(av_packet_free)(Packet);
		}
	}

	AVFrame* FFmpegAvFrameAlloc()
	{
		return EnsureFFmpegLoaded() ? FFmpegCall(av_frame_alloc)() : nullptr;
	}

	void FFmpegAvFrameFree(AVFrame** Frame)
	{
		if (Frame && *Frame && EnsureFFmpegLoaded())
		{
			FFmpegCall(av_frame_free)(Frame);
		}
	}

	void FFmpegAvFrameUnref(AVFrame* Frame)
	{
		if (Frame && EnsureFFmpegHardwareLoaded())
		{
			FFmpegCall(av_frame_unref)(Frame);
		}
	}


	void* FFmpegAvMalloc(size_t Size)
	{
		return EnsureFFmpegLoaded() ? FFmpegCall(av_malloc)(Size) : nullptr;
	}

	void* FFmpegAvMallocz(size_t Size)
	{
		return EnsureFFmpegLoaded() ? FFmpegCall(av_mallocz)(Size) : nullptr;
	}

	void FFmpegAvFreep(void* Ptr)
	{
		if (Ptr && EnsureFFmpegLoaded())
		{
			FFmpegCall(av_freep)(Ptr);
		}
	}

	SwsContext* FFmpegSwsGetCachedContext(
		SwsContext* Context,
		int SrcW,
		int SrcH,
		AVPixelFormat SrcFormat,
		int DstW,
		int DstH,
		AVPixelFormat DstFormat,
		int Flags)
	{
		return EnsureFFmpegLoaded()
			? FFmpegCall(sws_getCachedContext)(Context, SrcW, SrcH, SrcFormat, DstW, DstH, DstFormat, Flags, nullptr, nullptr, nullptr)
			: nullptr;
	}

	void FFmpegSwsFreeContext(SwsContext* Context)
	{
		if (Context && EnsureFFmpegLoaded())
		{
			FFmpegCall(sws_freeContext)(Context);
		}
	}

	int FFmpegSwsScale(
		SwsContext* Context,
		const uint8_t* const SrcSlice[],
		const int SrcStride[],
		int SrcSliceY,
		int SrcSliceH,
		uint8_t* const Dst[],
		const int DstStride[])
	{
		return EnsureFFmpegLoaded()
			? FFmpegCall(sws_scale)(Context, SrcSlice, SrcStride, SrcSliceY, SrcSliceH, Dst, DstStride)
			: AVERROR_EXTERNAL;
	}
}
