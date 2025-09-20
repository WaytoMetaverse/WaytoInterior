#include "UI/BasePanel.h"
#include "Components/Border.h"
#include "Components/TextBlock.h"
#include "Components/Button.h"
#include "Components/CanvasPanel.h"
#include "Components/CanvasPanelSlot.h"
#include "WaytoInterior.h"

UBasePanel::UBasePanel(const FObjectInitializer& ObjectInitializer)
	: Super(ObjectInitializer)
{
	CurrentSize = DefaultSize;
}

void UBasePanel::NativeConstruct()
{
	Super::NativeConstruct();

	SetupPanelComponents();

	// Set initial size
	SetPanelSize(DefaultSize);

	UE_LOG(LogWaytoInterior, Log, TEXT("BasePanel constructed: %s"), *PanelTitle.ToString());
}

void UBasePanel::NativeDestruct()
{
	OnPanelClosed();

	Super::NativeDestruct();
}

void UBasePanel::ShowPanel()
{
	if (!bIsVisible)
	{
		SetVisibility(ESlateVisibility::Visible);
		bIsVisible = true;
		OnPanelShown();

		UE_LOG(LogWaytoInterior, Log, TEXT("Panel shown: %s"), *PanelTitle.ToString());
	}
}

void UBasePanel::HidePanel()
{
	if (bIsVisible)
	{
		SetVisibility(ESlateVisibility::Collapsed);
		bIsVisible = false;
		OnPanelHidden();

		UE_LOG(LogWaytoInterior, Log, TEXT("Panel hidden: %s"), *PanelTitle.ToString());
	}
}

void UBasePanel::ClosePanel()
{
	if (bCanClose)
	{
		HidePanel();
		OnPanelClosed();
		OnPanelClosed.Broadcast(this);

		UE_LOG(LogWaytoInterior, Log, TEXT("Panel closed: %s"), *PanelTitle.ToString());

		// Remove from parent
		RemoveFromParent();
	}
}

void UBasePanel::DockToPosition(EPanelDockPosition Position)
{
	if (!bCanDock)
	{
		return;
	}

	EPanelDockPosition OldPosition = DockPosition;
	DockPosition = Position;

	OnPanelDocked(Position);

	UE_LOG(LogWaytoInterior, Log, TEXT("Panel docked: %s to position %d"), *PanelTitle.ToString(), (int32)Position);
}

void UBasePanel::SetPanelSize(FVector2D NewSize)
{
	if (!bCanResize)
	{
		return;
	}

	// Clamp size to min/max bounds
	NewSize.X = FMath::Clamp(NewSize.X, MinSize.X, MaxSize.X);
	NewSize.Y = FMath::Clamp(NewSize.Y, MinSize.Y, MaxSize.Y);

	CurrentSize = NewSize;

	// Apply size to the widget
	if (UCanvasPanelSlot* CanvasSlot = Cast<UCanvasPanelSlot>(Slot))
	{
		CanvasSlot->SetSize(CurrentSize);
	}

	OnPanelResized(CurrentSize);
	OnPanelResized.Broadcast(this, CurrentSize);

	UE_LOG(LogWaytoInterior, VeryVerbose, TEXT("Panel resized: %s to %.0fx%.0f"),
		*PanelTitle.ToString(), CurrentSize.X, CurrentSize.Y);
}

FVector2D UBasePanel::GetPanelSize() const
{
	return CurrentSize;
}

void UBasePanel::SetupPanelComponents()
{
	// Setup title text
	if (TitleText)
	{
		TitleText->SetText(PanelTitle);
	}

	// Setup close button
	if (CloseButton)
	{
		CloseButton->OnClicked.AddDynamic(this, &UBasePanel::OnCloseButtonClicked);
		CloseButton->SetVisibility(bCanClose ? ESlateVisibility::Visible : ESlateVisibility::Collapsed);
	}

	// Setup panel border styling
	if (PanelBorder)
	{
		// Configure border appearance
		FLinearColor BorderColor = FLinearColor(0.1f, 0.1f, 0.1f, 0.9f);
		PanelBorder->SetBrushColor(BorderColor);
	}
}

void UBasePanel::OnCloseButtonClicked()
{
	ClosePanel();
}