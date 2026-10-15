#pragma once

#include "CoreMinimal.h"
#include "Layout/Visibility.h"
#include "Input/Reply.h"
#include "Widgets/DeclarativeSyntaxSupport.h"
#include "Widgets/SCompoundWidget.h"
#include "Framework/SlateDelegates.h"
#include "Styling/SlateTypes.h"


class UVideoPlayerControl;
class UVideoPlayerWidgetImp;

class VIDEOPLAYERCORE_API SVideoPlayerWidget
	: public SCompoundWidget
{
public:
	SLATE_BEGIN_ARGS(SVideoPlayerWidget)
	{}

	SLATE_END_ARGS()

public:
	/** Default constructor. */
	SVideoPlayerWidget();
	~SVideoPlayerWidget();
	/**
	 * Construct the widget.
	 * @param InArgs  Declaration from which to construct the widget.
	 */
	void Construct(const FArguments& InArgs);

	void UpdateTexture(UTexture2D* Texture2D);

	void SetControl(TWeakPtr<UVideoPlayerControl, ESPMode::ThreadSafe> C);

	virtual void Tick(const FGeometry& AllottedGeometry, double InCurrentTime, float DeltaTime) override;
private:
	TSharedPtr<UVideoPlayerWidgetImp> _imp;
};
