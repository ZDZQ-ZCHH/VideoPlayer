

#include "VideoPlayerConfig.h"
#include "Misc/ConfigCacheIni.h"

CVideoPlayerConfig* CVideoPlayerConfig::get() {
	static CVideoPlayerConfig* instanse = nullptr;
	if (!instanse) { instanse = new CVideoPlayerConfig(); instanse->Init(); }
	return instanse;
}

void CVideoPlayerConfig::Init() {
	bool bValue=false;
	if (GConfig->GetBool(TEXT("VideoPlayer"), TEXT("fast_play"), bValue, GGameIni)) {
		fast_play = bValue;
	}
	bValue = false;
	if (GConfig->GetBool(TEXT("VideoPlayer"), TEXT("auto_size"), bValue, GGameIni)) {
		auto_size = bValue;
	}
}

bool CVideoPlayerConfig::FastPlay(bool& fast) {
	if (!fast_play.IsSet())return fast;
	fast = fast_play.GetValue();
	return fast;
}

bool CVideoPlayerConfig::AutoSize(bool& autosize) {
	if (!auto_size.IsSet())return autosize;
	autosize = auto_size.GetValue();
	return autosize;
}