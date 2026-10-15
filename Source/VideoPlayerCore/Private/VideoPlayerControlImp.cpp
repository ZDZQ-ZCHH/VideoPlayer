// Fill out your copyright notice in the Description page of Project Settings.


#include "VideoPlayerControlImp.h"
#include "Slate/SlateTextures.h"
#include "VideoPlayerLog.h"
#include "VideoPlayerOption.h"
#include "Async/Async.h"
#include "VideoPlayerConfig.h"
#include <thread>
#include <mutex>
#include <chrono>
#include "VideoPlayerSoundGenerator.h"


namespace videoplayer {

	//av_log_set_callback();
	void FFmpegLog(void* ptr, int level, const char* fmt, va_list vl) {
		if (FFmpegCall(av_log_get_level)() < level)return;
		char szLine[8192];	
		//snprintf(szLine,sizeof(szLine),"%s", fmt);
		vsnprintf(szLine, sizeof(szLine), fmt, vl);
		FString Line = UTF8_TO_TCHAR(szLine);
		Line = Line.Replace(TEXT("\n"),TEXT(""));
		switch (level&0xFF)
		{
		case AV_LOG_TRACE:
		case AV_LOG_DEBUG:
		case AV_LOG_VERBOSE:
		case AV_LOG_INFO:
			UE_LOG(VideoPlayerLog, Log, TEXT("%s"), *Line);
			break;
		case AV_LOG_WARNING:
			UE_LOG(VideoPlayerLog, Warning, TEXT("%s"), *Line);
			break;
		case AV_LOG_ERROR:
			UE_LOG(VideoPlayerLog, Error, TEXT("%s"), *Line);
			break;
		case AV_LOG_FATAL:
		case AV_LOG_PANIC:
			UE_LOG(VideoPlayerLog, Fatal, TEXT("%s"), *Line);
			break;
		}
	}

	class ControlMgr {
	public:
		void Registered(TWeakPtr<UVideoPlayerControl, ESPMode::ThreadSafe> C) {
			//std::scoped_lock lock(m);
			m.lock();
			if (!mControl.Contains(C.Pin().Get())) {
				mControl.Add(C.Pin().Get(),C);
			}
			m.unlock();
		}
		void UnRegistered(TWeakPtr<UVideoPlayerControl, ESPMode::ThreadSafe> C) {
			m.lock();
			if (mControl.Contains(C.Pin().Get())) {
				mControl.Remove(C.Pin().Get());
			}
			m.unlock();
		}
		void Close() {
			TMap<UVideoPlayerControl*, TWeakPtr<UVideoPlayerControl, ESPMode::ThreadSafe>> Copy;
			{m.lock();
			for (auto& it : mControl) {
				TWeakPtr<UVideoPlayerControl, ESPMode::ThreadSafe> a = it.Value;
				if (!a.IsValid())continue;
				Copy.Add(a.Pin().Get(), a);
			}
			m.unlock();
			}
			for (auto it : Copy) {
				if (it.Value.IsValid())it.Value.Pin()->Close();
			}
		}
	private:
		std::mutex m;
		TMap<const UVideoPlayerControl*, TWeakPtr<UVideoPlayerControl, ESPMode::ThreadSafe>> mControl;
	};
	ControlMgr g_ControlMgr;


	VIDEOPLAYERCORE_API TSharedPtr<UVideoPlayerControl, ESPMode::ThreadSafe> GetControl() {
		TSharedPtr<UVideoPlayerControlImp, ESPMode::ThreadSafe> Contorl = MakeShared<UVideoPlayerControlImp, ESPMode::ThreadSafe>();
		Contorl->SetOwner(Contorl);
		videoplayer::g_ControlMgr.Registered(Contorl);
		return Contorl;
	}
	VIDEOPLAYERCORE_API void OnBeginPIE(bool) {
		isPIE = true;
		UE_LOG(VideoPlayerLog, Log, TEXT("OnBeginPIE"));
	}
	VIDEOPLAYERCORE_API void OnEndPIE(bool) {
		isPIE = false;
		g_ControlMgr.Close();
		UE_LOG(VideoPlayerLog, Log, TEXT("OnEndPIE"));
	}

}

UVideoPlayerControlImp::UVideoPlayerControlImp() {
	Compose = std::make_shared<videoplayer::CAntCompose>();
	This = nullptr;
	Read = nullptr;
	Buffer = nullptr;
	duration = -1;
	position = 0;
}

UVideoPlayerControlImp::~UVideoPlayerControlImp() {
	videoplayer::g_ControlMgr.UnRegistered(This);
	Compose->SetOwner(nullptr);
	Compose = nullptr;
	//UE_LOG(VideoPlayerLog, Log, TEXT("~UVideoPlayerControlImp"));
	Close();
}

void UVideoPlayerControlImp::Close() {
	if (!Read) return;
	Read->SetCompose(nullptr);
	Read->Kill();
	//AsyncTask(ENamedThreads::AnyThread, [Read = Read]() {
	//	std::this_thread::sleep_for(std::chrono::milliseconds(10000));
	//	if (!videoplayer::isPIE)return;
	//	AsyncTask(ENamedThreads::GameThread, [Read]() {

	//		});
	//	});
	Read = nullptr;
	//UE_LOG(VideoPlayerLog, Log, TEXT("UVideoPlayerControlImp::Close"));
}

void UVideoPlayerControlImp::SetOwner(TWeakPtr<UVideoPlayerControlImp, ESPMode::ThreadSafe> T) {
	This = T;
	Compose->SetOwner(T);
}

void UVideoPlayerControlImp::ReOpen() {
	AsyncTask(ENamedThreads::GameThread,[This=This, URL= URL]() {
		std::this_thread::sleep_for(std::chrono::milliseconds(10));
		AsyncTask(ENamedThreads::GameThread, [This, URL]() {
			if (!videoplayer::isPIE)return;
			if(This.IsValid())
				This.Pin()->Open(URL);
			});
		});
}

bool UVideoPlayerControlImp::Open(FString url, FVideoPlayerOption& option) {
	opt.PkgCacheNumber = FMath::Clamp(option.PkgCacheNumber,30,1000);
	opt.Repeat = option.Repeat;
	//opt.WaitTime = option.WaitTime;
	opt.Hardware = option.Hardware;
	opt.WaitTime = FMath::Clamp(option.WaitTime, 1, 1000)*1000000;
	opt.FFmpegDictionary = option.FFmpegDictionary;
	Compose->AutoSize(false);
	return Open(url);
}

void UVideoPlayerControlImp::SetSound(TSharedPtr<FVideoPlayerSoundGenerator, ESPMode::ThreadSafe> SoundGenerator) {
	Compose->SetSound(SoundGenerator);
}

bool UVideoPlayerControlImp::Open(FString url) {
	url = url.Replace(TEXT(" "), TEXT("")).Replace(TEXT("\n"), TEXT(""));
	if (url.Len() == 0 || !Compose)return false;
	URL = url;
	Close();
	Read = std::make_shared<videoplayer::FThreadRead>();
	Read->SetCompose(Compose);
	return Read->Open(URL, opt);
}

//void UVideoPlayerControlImp::UpdateTexture(std::shared_ptr < videoplayer::CFrameBuffer > B) {
//	if (Buffer == B) {
//		Buffer->ReleaseCache();
//		return;
//	}
//	if (B->Group() != Read->Group())return;
//	Buffer = B;
//}
FGuid UVideoPlayerControlImp::Group() {
	return Read ? Read->Group() : FGuid();
}
std::shared_ptr<videoplayer::FThread> UVideoPlayerControlImp::SelfThread(videoplayer::FThread* self) {
	if (self == Read.get()) {
		return Read;
	}
	return Read ? Read->ParseThread(self) : nullptr;
}

UVideoPlayerControl::FOnLoadStatus& UVideoPlayerControlImp::OnLoadStatus() {
	return _OnLoadStatus;
}

UVideoPlayerControl::FOnTextureSync& UVideoPlayerControlImp::OnTextureSync() {
	return _OnTextureSync;
}

void UVideoPlayerControlImp::OnLoadStatusH(FString _URL, int status,FString Desc) {
	if (_OnLoadStatus.IsBound())_OnLoadStatus.Broadcast(_URL, status, Desc);
}

void UVideoPlayerControlImp::OnTextureSyncH(UTexture2D* NEW, UTexture2D* OLD) {
	if (_OnTextureSync.IsBound())_OnTextureSync.Broadcast(NEW, OLD);
}

UTexture2D* UVideoPlayerControlImp::GetTexture2D() {
	return Compose ? Compose->GetTexture2D() : nullptr;
}

void UVideoPlayerControlImp::Pause() {
	if (!Read)return;
	Read->SetPause(true);
}
void UVideoPlayerControlImp::Resume() {
	if (!Read)return;
	Read->SetPause(false);
}
void UVideoPlayerControlImp::Speed(uint32 sp) {
	//if (Compose) Compose->Speed(sp);
	if (Read) Read->SetSpeed(sp);
}

void UVideoPlayerControlImp::AddSize(std::shared_ptr<videoplayer::VideoSize> size) {
	if (Compose) Compose->AddSize(size);
}

void UVideoPlayerControlImp::DelSize(std::shared_ptr<videoplayer::VideoSize> size) {
	if (Compose) Compose->DelSize(size);
}

int  UVideoPlayerControlImp::Duration() {
	if (Compose)return Compose->Duration();
	return 0;
}

bool UVideoPlayerControlImp::Seek(int pos) {
	if (Duration() <= pos)return false;
//#define IMPSEEK_FLAG_BACKWARD 1 ///< seek backward
//#define IMPSEEK_FLAG_BYTE     2 ///< seeking based on position in bytes
//#define IMPSEEK_FLAG_ANY      4 ///< seek to any frame, even non-keyframes
//#define IMPSEEK_FLAG_FRAME    8 ///< seeking based on frame number
	Read->AddCmd([read = Read.get(), pos]() {read->Seek(pos*1000, 0,true); });
	return true;
}

void UVideoPlayerControlImp::ProgressSynchro(bool synchro) {

}

namespace videoplayer {
	void CAntCompose::UpdateTexture(std::shared_ptr < videoplayer::CFrameBuffer > NEW, std::shared_ptr<CFrameBuffer> OLD) {
		UTexture2D* oldTexture=nullptr;
		UTexture2D* newTexture = nullptr;
		//FThread* thread=nullptr;
		if (OLD) oldTexture = OLD->Texture2D();
		if (NEW) { newTexture = NEW->Texture2D(); /*thread = NEW->VideoDecode().get();*/ }
		//if (thread) thread->AddCmd([OLD]() {});// �ͷ��Ͼ��
		if (!Owner.IsValid() || NEW->Group() != Owner.Pin()->Group())return;
		Buffer = NEW;
		Owner.Pin()->OnTextureSyncH(newTexture, oldTexture);
	}

	void CAntCompose::Position(uint32_t p) {
		position = p;
	}
	void CAntCompose::SetOwner(TWeakPtr<UVideoPlayerControlImp, ESPMode::ThreadSafe> T) {
		Owner = T;
	}

	void CAntCompose::SetSound(TSharedPtr<FVideoPlayerSoundGenerator, ESPMode::ThreadSafe> _SoundGenerator) {
		SoundGenerator = _SoundGenerator;
	}
	void CAntCompose::ReOpen() {
		if (!Owner.IsValid())return;
		Owner.Pin()->ReOpen();
	}
	void CAntCompose::Duration(uint32_t d) {
		duration = d/1000;
	}

	UTexture2D* CAntCompose::GetTexture2D() {
		if (!Buffer)return nullptr;
		return Buffer->Texture2D();
	}

	std::shared_ptr<FThread> CAntCompose::SelfThread(videoplayer::FThread* self) {
		if (!Owner.IsValid())return nullptr;
		return Owner.Pin()->SelfThread(self);
	}

	void CAntCompose::OnLoadStatus(FString URL, int status, FString Desc) {
		if (!Owner.IsValid())return;
		Owner.Pin()->OnLoadStatusH(URL, status, Desc);
	}
	uint32 CAntCompose::Speed() {
		return speed;
	}

	void CAntCompose::Speed(uint32 sp) {
		speed=sp;
	}

	CAntCompose::CAntCompose() {
		speed = 100;
		duration = 100;
		bAutoSize = false;
		position = 0;
		duration = 0;
	}

	CAntCompose::~CAntCompose() {
		Buffer = nullptr;
		Owner = nullptr;
	}

	void CAntCompose::StartAudio(int InSampleRate, size_t NChannels) {
		if (!SoundGenerator.IsValid()) return;
		SoundGenerator.Pin()->StartAudio(InSampleRate, NChannels);
	}

	void CAntCompose::AddAudio(const float* AudioData, int InSampleRate, size_t NChannels, size_t NFrames) {
		if (!SoundGenerator.IsValid()) return;
		SoundGenerator.Pin()->AddAudio(AudioData,InSampleRate,NChannels,NFrames);
	}
	bool CAntCompose::GetSize(int& width, int& height) {
		bool autoSize = bAutoSize;
		if (autoSize == false || nullptr==pre_size) {
			return false;
		}
		videoplayer::VideoSize& s = *pre_size;
		int Twidth = s.width;
		int Theight = s.height;
		if (Twidth <= 1 || height <= 1)
			return false;
		width = FMath::Clamp(Twidth,16, width);
		height = FMath::Clamp(Theight,16, height);
		return true;
	}
	void CAntCompose::AddSize(std::shared_ptr<videoplayer::VideoSize> size) {
		if (Sizes.Contains(size))return;
		Sizes.Add(size);
		pre_size = size;
	}
	void CAntCompose::DelSize(std::shared_ptr<videoplayer::VideoSize> size) {
		if (!Sizes.Contains(size) || Sizes.Num() == 0)return;
		Sizes.Remove(size);
		if (size!=pre_size)return;
		pre_size = Sizes.Num() == 0 ? nullptr : Sizes[Sizes.Num() - 1];
	}
	void CAntCompose::AutoSize(bool autoSize) {
		bAutoSize = CVideoPlayerConfig::get()->AutoSize(autoSize);
	}

	int32 CAntCompose::Duration() {
		return duration;
	}
}