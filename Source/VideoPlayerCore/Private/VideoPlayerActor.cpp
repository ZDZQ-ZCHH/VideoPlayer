// Fill out your copyright notice in the Description page of Project Settings.


#include "VideoPlayerActor.h"
#include "VideoPlayerSoundComponent.h"

namespace videoplayer {
	void MakeComponent(UVideoPlayerSoundComponent*& SoundComponent,UObject* outer) {
		if (SoundComponent)return;
		SoundComponent = NewObject<UVideoPlayerSoundComponent>(outer, NAME_None, RF_Transactional | RF_Transient | RF_TextExportTransient);
	}
}

// Sets default values
AVideoPlayerActor::AVideoPlayerActor()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;
	SoundComponent = nullptr;
}


void AVideoPlayerActor::OnConstruction(const FTransform& Transform) {
	videoplayer::MakeComponent(SoundComponent,this);
}

// Called when the game starts or when spawned
void AVideoPlayerActor::BeginPlay()
{
	Super::BeginPlay();
	videoplayer::MakeComponent(SoundComponent, this);
}

void AVideoPlayerActor::SetContorl(TSharedPtr<UVideoPlayerControl, ESPMode::ThreadSafe> Control) {
	videoplayer::MakeComponent(SoundComponent, this); 
	SoundComponent->SetContorl(Control);
}

void AVideoPlayerActor::Slient(bool S) {
	videoplayer::MakeComponent(SoundComponent, this); 
	SoundComponent->Slient(S);
}

void AVideoPlayerActor::Volume(unsigned int value) {
	videoplayer::MakeComponent(SoundComponent, this); 
	SoundComponent->Volume(value);
}
// Called every frame
void AVideoPlayerActor::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
}

