// Fill out your copyright notice in the Description page of Project Settings.


#include "VideoPlayerSoundGenerator.h"


/*
* ---------------- FWebRTCSoundGenerator -------------------------
*/

FVideoPlayerSoundGenerator::FVideoPlayerSoundGenerator()
	: Params()
	, Buffer()
{
	volume = 100;
}

void FVideoPlayerSoundGenerator::SetParameters(const FSoundGeneratorInitParams& InitParams)
{
	Params = InitParams;
}

void FVideoPlayerSoundGenerator::SetParameters(int32 InSampleRate, int32 InNumChannels) {
	Params.SampleRate = InSampleRate;
	Params.NumChannels = InNumChannels;
}

int32 FVideoPlayerSoundGenerator::GetDesiredNumSamplesToRenderPerCallback() const
{
	return Params.NumFramesPerCallback * Params.NumChannels;
}

void FVideoPlayerSoundGenerator::EmptyBuffers()
{
	//FScopeLock Lock(&CriticalSection);
	QBuffer.Empty();
}


void FVideoPlayerSoundGenerator::StartAudio(int InSampleRate, size_t NChannels) {
	Channels = NChannels;
	SampleRate = InSampleRate;
	OnSoundInit().ExecuteIfBound(SampleRate,Channels);
}

void FVideoPlayerSoundGenerator::Slient(bool S) {
	silent = S;
}

void FVideoPlayerSoundGenerator::Volume(unsigned int value) {
	volume.store(value);
}

void FVideoPlayerSoundGenerator::AddAudio(const float* AudioData, int InSampleRate, size_t NChannels, size_t NFrames)
{
	if (silent) return;
	int NSamples = NFrames * NChannels;
	TArray<float> Data(AudioData, NSamples);// (NSamples);
	if (volume != 100) {// 
		float fVolume = volume / 100.0f;
		for (auto& it : Data) {
			it *= fVolume;
		}
	}
	QBuffer.Enqueue(Data);
}

// Called when a new buffer is required.
int32 FVideoPlayerSoundGenerator::OnGenerateAudio(float* OutAudio, int32 NumSamples)
{
	if (silent){
		Buffer.Empty();
		QBuffer.Empty();
		return NumSamples;//
	}
	int32 ReadNum = 0;
	int32 ArrayRead = 0;
	for (;ArrayRead<NumSamples; ArrayRead += ReadNum) {
		if (Buffer.Num() == 0 && !QBuffer.Dequeue(Buffer)) {
			break;
		}
		ReadNum = FGenericPlatformMath::Min(Buffer.Num(),NumSamples-ArrayRead);
		memcpy(OutAudio+ArrayRead,Buffer.GetData(),ReadNum*sizeof(float));
		if (ReadNum == Buffer.Num())Buffer.Empty();
		else Buffer.RemoveAt(0, ReadNum, false);
	}
	return ArrayRead ==0?NumSamples: ArrayRead;
}

FVideoPlayerSoundGenerator::FOnSoundInit& FVideoPlayerSoundGenerator::OnSoundInit() {
	return _OnSoundInit;
}
