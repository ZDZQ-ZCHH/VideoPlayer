// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "VideoPlayerActor.generated.h"

class UVideoPlayerSoundComponent;
class UVideoPlayerControl;
UCLASS()
class VIDEOPLAYERCORE_API AVideoPlayerActor : public AActor
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	AVideoPlayerActor();
	void SetContorl(TSharedPtr<UVideoPlayerControl, ESPMode::ThreadSafe> Control);
	void Slient(bool S);
	void Volume(unsigned int value = 100);
protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;
	virtual void OnConstruction(const FTransform& Transform);
	//virtual TSharedPtr<UVideoPlayerControl, ESPMode::ThreadSafe> Control;
public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;

private:
	UVideoPlayerSoundComponent* SoundComponent;
};
