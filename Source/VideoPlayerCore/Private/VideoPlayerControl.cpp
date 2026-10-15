// Fill out your copyright notice in the Description page of Project Settings.


#include "VideoPlayerControl.h"
//#include "VideoPlayerControlImp.h"
#include "Slate/SlateTextures.h"


//UVideoPlayerControl::UVideoPlayerControl(const FObjectInitializer& ObjectInitializer)
//	: Super(ObjectInitializer)
//	//, Texture(nullptr)
//{
//}
//

UVideoPlayerControl::UVideoPlayerControl() {

}

UVideoPlayerControl::~UVideoPlayerControl() {

}
UTexture2D* UVideoPlayerControl::GetTexture2D() {
	return nullptr;
}

void UVideoPlayerControl::Close() {

}
bool UVideoPlayerControl::Open(FString URL, FVideoPlayerOption& option) {
	return false;
}

void UVideoPlayerControl::SetSound(TSharedPtr<FVideoPlayerSoundGenerator, ESPMode::ThreadSafe> SoundGenerator) {

}
void UVideoPlayerControl::Pause() {

}
void UVideoPlayerControl::Resume() {

}
void UVideoPlayerControl::Speed(uint32) {

}
void UVideoPlayerControl::AddSize(std::shared_ptr<videoplayer::VideoSize> size) {

}
void UVideoPlayerControl::DelSize(std::shared_ptr<videoplayer::VideoSize> size) {

}
int  UVideoPlayerControl::Duration() {
	return 0;
}
bool UVideoPlayerControl::Seek(int pos) {
	return false;
}
void UVideoPlayerControl::ProgressSynchro(bool synchro) {
	
}