// Copyright Epic Games, Inc. All Rights Reserved.

#include "VideoPlayerModule.h"
#include "VideoPlayerControl.h"

#define LOCTEXT_NAMESPACE "FVideoPlayerModule"

void FVideoPlayerModule::StartupModule()
{
#if WITH_EDITOR
	FEditorDelegates::PausePIE.AddStatic(videoplayer::OnEndPIE);
	FEditorDelegates::BeginPIE.AddStatic(videoplayer::OnBeginPIE);
	FEditorDelegates::EndPIE.AddStatic(videoplayer::OnEndPIE);
	FEditorDelegates::ResumePIE.AddStatic(videoplayer::OnBeginPIE);
#endif
	// This code will execute after your module is loaded into memory; the exact timing is specified in the .uplugin file per-module
}

void FVideoPlayerModule::ShutdownModule()
{
	// This function may be called during shutdown to clean up your module.  For modules that support dynamic reloading,
	// we call this function before unloading the module.
}

#undef LOCTEXT_NAMESPACE
	
IMPLEMENT_MODULE(FVideoPlayerModule, VideoPlayer)