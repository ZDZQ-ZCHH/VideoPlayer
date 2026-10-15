
#pragma once

#include "CoreMinimal.h"

class CVideoPlayerConfig {
public:
	static CVideoPlayerConfig* get();
	bool FastPlay(bool& fast);
	bool AutoSize(bool& fast);
private:
	void Init();
private:
	TOptional<bool> fast_play;
	TOptional<bool> auto_size;
};

