#include "Viewport/ViewportWidget.h"
#include "Components/CanvasPanel.h"
#include "Components/TextBlock.h"
#include "Components/Button.h"
#include "Components/Border.h"
#include "Components/ProgressBar.h"
#include "Core/WaytoInteriorApp.h"
#include "Managers/SceneManager.h"
#include "Engine/GameInstance.h"
#include "Engine/World.h"
#include "GameFramework/PlayerController.h"
#include "WaytoInterior.h"

UViewportWidget::UViewportWidget(const FObjectInitializer& ObjectInitializer)
	: Super(ObjectInitializer)
{
	// Enable ticking for real-time updates
	bHasScriptImplementedTick = true;
}

void UViewportWidget::NativeConstruct()
{
	Super::NativeConstruct();

	UE_LOG(LogWaytoInterior, Log, TEXT("ViewportWidget constructed"));

	SetupToolbarButtons();
	SetupPanels();

	// Start periodic updates
	GetWorld()->GetTimerManager().SetTimer(UpdateTimerHandle, this, &UViewportWidget::UpdateViewportInfo, 0.1f, true);

	// Initial status
	UpdateStatusText(TEXT("Ready"));
}

void UViewportWidget::NativeDestruct()
{
	// Clean up timer
	if (GetWorld())
	{
		GetWorld()->GetTimerManager().ClearTimer(UpdateTimerHandle);
	}

	Super::NativeDestruct();
}

void UViewportWidget::NativeTick(const FGeometry& MyGeometry, float InDeltaTime)
{
	Super::NativeTick(MyGeometry, InDeltaTime);

	// Update viewport info less frequently via timer instead of every tick
}

void UViewportWidget::OnNewSceneClicked()
{
	UE_LOG(LogWaytoInterior, Log, TEXT("New Scene button clicked"));

	if (UGameInstance* GameInstance = GetGameInstance())
	{
		if (UWaytoInteriorApp* App = GameInstance->GetSubsystem<UWaytoInteriorApp>())
		{
			if (USceneManager* SceneManager = App->GetSceneManager())
			{
				SceneManager->NewScene();
				UpdateStatusText(TEXT("New scene created"));
			}
		}
	}
}

void UViewportWidget::OnSaveSceneClicked()
{
	UE_LOG(LogWaytoInterior, Log, TEXT("Save Scene button clicked"));

	if (UGameInstance* GameInstance = GetGameInstance())
	{
		if (UWaytoInteriorApp* App = GameInstance->GetSubsystem<UWaytoInteriorApp>())
		{
			if (USceneManager* SceneManager = App->GetSceneManager())
			{
				FString SavePath = TEXT("DefaultScene.json");
				if (SceneManager->SaveScene(SavePath))
				{
					UpdateStatusText(FString::Printf(TEXT("Scene saved: %s"), *SavePath));
				}
				else
				{
					UpdateStatusText(TEXT("Failed to save scene"));
				}
			}
		}
	}
}

void UViewportWidget::OnLoadSceneClicked()
{
	UE_LOG(LogWaytoInterior, Log, TEXT("Load Scene button clicked"));

	if (UGameInstance* GameInstance = GetGameInstance())
	{
		if (UWaytoInteriorApp* App = GameInstance->GetSubsystem<UWaytoInteriorApp>())
		{
			if (USceneManager* SceneManager = App->GetSceneManager())
			{
				FString LoadPath = TEXT("DefaultScene.json");
				if (SceneManager->LoadScene(LoadPath))
				{
					UpdateStatusText(FString::Printf(TEXT("Scene loaded: %s"), *LoadPath));
				}
				else
				{
					UpdateStatusText(TEXT("Failed to load scene"));
				}
			}
		}
	}
}

void UViewportWidget::UpdateStatusText(const FString& Text)
{
	if (StatusText)
	{
		StatusText->SetText(FText::FromString(Text));
	}
}

void UViewportWidget::UpdateCameraInfo(FVector Location, FRotator Rotation, float Distance)
{
	if (CameraInfoText)
	{
		FString CameraInfo = FString::Printf(TEXT("Camera: Loc(%.0f,%.0f,%.0f) Rot(%.0f,%.0f,%.0f) Dist(%.0f)"),
			Location.X, Location.Y, Location.Z,
			Rotation.Pitch, Rotation.Yaw, Rotation.Roll,
			Distance);

		CameraInfoText->SetText(FText::FromString(CameraInfo));
	}
}

void UViewportWidget::UpdateObjectCount(int32 Count)
{
	if (ObjectCountText)
	{
		FString CountText = FString::Printf(TEXT("Objects: %d"), Count);
		ObjectCountText->SetText(FText::FromString(CountText));
	}
}

void UViewportWidget::ShowPanel(const FString& PanelName, bool bShow)
{
	UWidget* Panel = nullptr;

	if (PanelName == TEXT("Left"))
	{
		Panel = LeftPanel;
	}
	else if (PanelName == TEXT("Right"))
	{
		Panel = RightPanel;
	}

	if (Panel)
	{
		Panel->SetVisibility(bShow ? ESlateVisibility::Visible : ESlateVisibility::Collapsed);
	}
}

void UViewportWidget::SetupToolbarButtons()
{
	// Bind button events
	if (NewSceneButton)
	{
		NewSceneButton->OnClicked.AddDynamic(this, &UViewportWidget::OnNewSceneClicked);
	}

	if (SaveSceneButton)
	{
		SaveSceneButton->OnClicked.AddDynamic(this, &UViewportWidget::OnSaveSceneClicked);
	}

	if (LoadSceneButton)
	{
		LoadSceneButton->OnClicked.AddDynamic(this, &UViewportWidget::OnLoadSceneClicked);
	}
}

void UViewportWidget::SetupPanels()
{
	// Configure panel visibility and layout
	if (LeftPanel)
	{
		LeftPanel->SetVisibility(ESlateVisibility::Visible);
	}

	if (RightPanel)
	{
		RightPanel->SetVisibility(ESlateVisibility::Visible);
	}

	if (ViewportBorder)
	{
		// Configure viewport border styling
		ViewportBorder->SetBrushColor(FLinearColor::Black);
	}
}

void UViewportWidget::UpdateViewportInfo()
{
	// Update camera information
	if (APlayerController* PC = GetWorld()->GetFirstPlayerController())
	{
		if (APawn* Pawn = PC->GetPawn())
		{
			FVector Location = Pawn->GetActorLocation();
			FRotator Rotation = PC->GetControlRotation();
			float Distance = 1000.0f; // TODO: Get actual camera distance

			UpdateCameraInfo(Location, Rotation, Distance);
		}
	}

	// Update object count
	if (UGameInstance* GameInstance = GetGameInstance())
	{
		if (UWaytoInteriorApp* App = GameInstance->GetSubsystem<UWaytoInteriorApp>())
		{
			if (USceneManager* SceneManager = App->GetSceneManager())
			{
				UpdateObjectCount(SceneManager->GetObjectCount());
			}
		}
	}

	// Update viewport info text
	if (ViewportInfoText)
	{
		FString InfoText = FString::Printf(TEXT("FPS: %.1f | Frame: %d"),
			1.0f / GetWorld()->GetDeltaSeconds(),
			GFrameCounter);

		ViewportInfoText->SetText(FText::FromString(InfoText));
	}
}