#include "Core/WaytoInteriorPlayerController.h"
#include "Core/WaytoInteriorPawn.h"
#include "Viewport/ViewportWidget.h"
#include "EnhancedInputComponent.h"
#include "EnhancedInputSubsystems.h"
#include "InputMappingContext.h"
#include "InputAction.h"
#include "Engine/World.h"
#include "WaytoInterior.h"

AWaytoInteriorPlayerController::AWaytoInteriorPlayerController()
{
	PrimaryActorTick.bCanEverTick = true;

	// Show mouse cursor for UI interaction
	bShowMouseCursor = true;
	bEnableClickEvents = true;
	bEnableMouseOverEvents = true;

	UE_LOG(LogWaytoInterior, Log, TEXT("WaytoInterior PlayerController constructed"));
}

void AWaytoInteriorPlayerController::BeginPlay()
{
	Super::BeginPlay();

	UE_LOG(LogWaytoInterior, Log, TEXT("WaytoInterior PlayerController BeginPlay"));

	// Setup input mapping context
	SetupDefaultInputMapping();

	// Initialize UI
	ShowMainUI();
}

void AWaytoInteriorPlayerController::SetupInputComponent()
{
	Super::SetupInputComponent();

	// Set up action bindings
	if (UEnhancedInputComponent* EnhancedInputComponent = CastChecked<UEnhancedInputComponent>(InputComponent))
	{
		// Moving
		if (MoveAction)
		{
			EnhancedInputComponent->BindAction(MoveAction, ETriggerEvent::Triggered, this, &AWaytoInteriorPlayerController::Move);
		}

		// Looking
		if (LookAction)
		{
			EnhancedInputComponent->BindAction(LookAction, ETriggerEvent::Triggered, this, &AWaytoInteriorPlayerController::Look);
		}

		// Selecting
		if (SelectAction)
		{
			EnhancedInputComponent->BindAction(SelectAction, ETriggerEvent::Started, this, &AWaytoInteriorPlayerController::Select);
		}

		// Zooming
		if (ZoomAction)
		{
			EnhancedInputComponent->BindAction(ZoomAction, ETriggerEvent::Triggered, this, &AWaytoInteriorPlayerController::Zoom);
		}
	}
}

void AWaytoInteriorPlayerController::Move(const FInputActionValue& Value)
{
	// Get movement vector from input
	FVector2D MovementVector = Value.Get<FVector2D>();

	if (APawn* ControlledPawn = GetPawn())
	{
		// Forward/backward movement
		ControlledPawn->AddMovementInput(ControlledPawn->GetActorForwardVector(), MovementVector.Y);

		// Left/right movement
		ControlledPawn->AddMovementInput(ControlledPawn->GetActorRightVector(), MovementVector.X);
	}
}

void AWaytoInteriorPlayerController::Look(const FInputActionValue& Value)
{
	// Get look vector from input
	FVector2D LookAxisVector = Value.Get<FVector2D>();

	if (APawn* ControlledPawn = GetPawn())
	{
		// Add yaw and pitch input to pawn
		ControlledPawn->AddControllerYawInput(LookAxisVector.X);
		ControlledPawn->AddControllerPitchInput(LookAxisVector.Y);
	}
}

void AWaytoInteriorPlayerController::Select(const FInputActionValue& Value)
{
	// Handle object selection
	FVector2D MousePosition;
	if (GetMousePosition(MousePosition.X, MousePosition.Y))
	{
		HandleObjectSelection(MousePosition);
	}
}

void AWaytoInteriorPlayerController::Zoom(const FInputActionValue& Value)
{
	float ZoomValue = Value.Get<float>();

	if (AWaytoInteriorPawn* ControlledPawn = Cast<AWaytoInteriorPawn>(GetPawn()))
	{
		ControlledPawn->HandleZoom(ZoomValue);
	}
}

bool AWaytoInteriorPlayerController::InputKey(const FInputKeyParams& Params)
{
	// Handle additional input processing
	return Super::InputKey(Params);
}

void AWaytoInteriorPlayerController::ShowMainUI()
{
	if (!MainViewportWidget)
	{
		// Create main viewport widget
		if (UClass* ViewportWidgetClass = UViewportWidget::StaticClass())
		{
			MainViewportWidget = CreateWidget<UViewportWidget>(this, ViewportWidgetClass);
			if (MainViewportWidget)
			{
				MainViewportWidget->AddToViewport();
				UE_LOG(LogWaytoInterior, Log, TEXT("Main UI created and added to viewport"));
			}
		}
	}
}

void AWaytoInteriorPlayerController::HideMainUI()
{
	if (MainViewportWidget)
	{
		MainViewportWidget->RemoveFromParent();
		UE_LOG(LogWaytoInterior, Log, TEXT("Main UI hidden"));
	}
}

void AWaytoInteriorPlayerController::SetupDefaultInputMapping()
{
	// Add Input Mapping Context
	if (UEnhancedInputLocalPlayerSubsystem* Subsystem = ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(GetLocalPlayer()))
	{
		if (DefaultMappingContext)
		{
			Subsystem->AddMappingContext(DefaultMappingContext, 0);
			UE_LOG(LogWaytoInterior, Log, TEXT("Default input mapping context added"));
		}
	}
}

void AWaytoInteriorPlayerController::HandleObjectSelection(FVector2D ScreenPosition)
{
	// Perform raycast from screen position
	FVector WorldLocation, WorldDirection;
	if (DeprojectScreenPositionToWorld(ScreenPosition.X, ScreenPosition.Y, WorldLocation, WorldDirection))
	{
		FVector TraceEnd = WorldLocation + (WorldDirection * 10000.0f);

		FHitResult HitResult;
		FCollisionQueryParams QueryParams;
		QueryParams.bTraceComplex = true;
		QueryParams.AddIgnoredActor(GetPawn());

		if (GetWorld()->LineTraceSingleByChannel(HitResult, WorldLocation, TraceEnd, ECC_Visibility, QueryParams))
		{
			if (AActor* HitActor = HitResult.GetActor())
			{
				UE_LOG(LogWaytoInterior, Log, TEXT("Selected object: %s"), *HitActor->GetName());

				// TODO: Handle object selection (highlight, show properties, etc.)
			}
		}
	}
}