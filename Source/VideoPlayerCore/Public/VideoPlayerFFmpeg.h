#pragma once

#include "CoreMinimal.h"

extern "C" {
#include "libavcodec/avcodec.h"
#include "libavutil/hwcontext.h"
#include "libavutil/imgutils.h"
#include "libavutil/pixdesc.h"
#include "libswscale/swscale.h"
}

namespace videoplayer
{
	VIDEOPLAYERCORE_API bool EnsureFFmpegLoaded();
	VIDEOPLAYERCORE_API bool EnsureFFmpegHardwareLoaded();
	VIDEOPLAYERCORE_API FString FFmpegErrorString(int ErrorCode);

	VIDEOPLAYERCORE_API const AVCodec* FFmpegAvcodecFindDecoder(AVCodecID CodecId);
	VIDEOPLAYERCORE_API AVCodecContext* FFmpegAvcodecAllocContext3(const AVCodec* Codec);
	VIDEOPLAYERCORE_API int FFmpegAvcodecOpen2(AVCodecContext* Context, const AVCodec* Codec, AVDictionary** Options);
	VIDEOPLAYERCORE_API void FFmpegAvcodecFreeContext(AVCodecContext** Context);
	VIDEOPLAYERCORE_API int FFmpegAvcodecSendPacket(AVCodecContext* Context, const AVPacket* Packet);
	VIDEOPLAYERCORE_API int FFmpegAvcodecReceiveFrame(AVCodecContext* Context, AVFrame* Frame);
	VIDEOPLAYERCORE_API const AVCodecHWConfig* FFmpegAvcodecGetHwConfig(const AVCodec* Codec, int Index);
	VIDEOPLAYERCORE_API int FFmpegAvHwdeviceCtxCreate(
		AVBufferRef** DeviceContext,
		AVHWDeviceType DeviceType,
		const char* Device,
		AVDictionary* Options,
		int Flags);
	VIDEOPLAYERCORE_API int FFmpegAvHwframeTransferData(AVFrame* Destination, const AVFrame* Source, int Flags);
	VIDEOPLAYERCORE_API AVBufferRef* FFmpegAvBufferRef(const AVBufferRef* Buffer);
	VIDEOPLAYERCORE_API void FFmpegAvBufferUnref(AVBufferRef** Buffer);
	VIDEOPLAYERCORE_API bool FFmpegIsHardwarePixelFormat(AVPixelFormat PixelFormat);

	VIDEOPLAYERCORE_API AVCodecParserContext* FFmpegAvParserInit(int CodecId);
	VIDEOPLAYERCORE_API int FFmpegAvParserParse2(
		AVCodecParserContext* ParserContext,
		AVCodecContext* CodecContext,
		uint8_t** OutData,
		int* OutSize,
		const uint8_t* InputData,
		int InputSize,
		int64_t Pts,
		int64_t Dts,
		int64_t Pos);
	VIDEOPLAYERCORE_API void FFmpegAvParserClose(AVCodecParserContext* ParserContext);

	VIDEOPLAYERCORE_API AVPacket* FFmpegAvPacketAlloc();
	VIDEOPLAYERCORE_API void FFmpegAvPacketFree(AVPacket** Packet);
	VIDEOPLAYERCORE_API AVFrame* FFmpegAvFrameAlloc();
	VIDEOPLAYERCORE_API void FFmpegAvFrameFree(AVFrame** Frame);
	VIDEOPLAYERCORE_API void FFmpegAvFrameUnref(AVFrame* Frame);

	VIDEOPLAYERCORE_API void* FFmpegAvMalloc(size_t Size);
	VIDEOPLAYERCORE_API void* FFmpegAvMallocz(size_t Size);
	VIDEOPLAYERCORE_API void FFmpegAvFreep(void* Ptr);

	VIDEOPLAYERCORE_API SwsContext* FFmpegSwsGetCachedContext(
		SwsContext* Context,
		int SrcW,
		int SrcH,
		AVPixelFormat SrcFormat,
		int DstW,
		int DstH,
		AVPixelFormat DstFormat,
		int Flags);
	VIDEOPLAYERCORE_API void FFmpegSwsFreeContext(SwsContext* Context);
	VIDEOPLAYERCORE_API int FFmpegSwsScale(
		SwsContext* Context,
		const uint8_t* const SrcSlice[],
		const int SrcStride[],
		int SrcSliceY,
		int SrcSliceH,
		uint8_t* const Dst[],
		const int DstStride[]);
}
