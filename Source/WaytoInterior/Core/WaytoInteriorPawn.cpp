#include "Core/WaytoInteriorPawn.h"
#include "Camera/CameraComponent.h"
#include "GameFramework/SpringArmComponent.h"
#include "Components/StaticMeshComponent.h"
#include "WaytoInterior.h"

AWaytoInteriorPawn::AWaytoInteriorPawn()
{
	PrimaryActorTick.bCanEverTick = true;

	InitializeComponents();
	SetupCameraDefaults();

	UE_LOG(LogWaytoInterior, Log, TEXT("WaytoInterior Pawn constructed"));
}

void AWaytoInteriorPawn::BeginPlay()
{
	Super::BeginPlay();

	UE_LOG(LogWaytoInterior, Log, TEXT("WaytoInterior Pawn BeginPlay"));

	// Set initial camera position
	SetCameraDistance(DefaultCameraDistance);
}

void AWaytoInteriorPawn::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);

	// Input bindings are handled in PlayerController for Enhanced Input
}

void AWaytoInteriorPawn::HandleZoom(float ZoomValue)
{
	if (SpringArmComponent)
	{
		float NewDistance = CurrentCameraDistance - (ZoomValue * ZoomSpeed);
		NewDistance = FMath::Clamp(NewDistance, MinZoomDistance, MaxZoomDistance);

		SetCameraDistance(NewDistance);
	}
}

void AWaytoInteriorPawn::SetCameraDistance(float Distance)
{
	if (SpringArmComponent)
	{
		CurrentCameraDistance = FMath::Clamp(Distance, MinZoomDistance, MaxZoomDistance);
		SpringArmComponent->TargetArmLength = CurrentCameraDistance;

		UE_LOG(LogWaytoInterior, VeryVerbose, TEXT("Camera distance set to: %f"), CurrentCameraDistance);
	}
}

void AWaytoInteriorPawn::SetCameraRotation(FRotator Rotation)
{
	if (SpringArmComponent)
	{
		SpringArmComponent->SetWorldRotation(Rotation);
	}
}

float AWaytoInteriorPawn::GetCameraDistance() const
{
	return CurrentCameraDistance;
}

void AWaytoInteriorPawn::InitializeComponents()
{
	// Create root component (scene component for positioning)
	RootComponent = CreateDefaultSubobject<USceneComponent>(TEXT("RootComponent"));

	// Create spring arm component for camera boom
	SpringArmComponent = CreateDefaultSubobject<USpringArmComponent>(TEXT("SpringArmComponent"));
	SpringArmComponent->SetupAttachment(RootComponent);

	// Create camera component
	CameraComponent = CreateDefaultSubobject<UCameraComponent>(TEXT("CameraComponent"));
	CameraComponent->SetupAttachment(SpringArmComponent);
}

void AWaytoInteriorPawn::SetupCameraDefaults()
{
	if (SpringArmComponent)
	{
		// Configure spring arm for architectural camera behavior
		SpringArmComponent->TargetArmLength = DefaultCameraDistance;
		SpringArmComponent->bUsePawnControlRotation = true;
		SpringArmComponent->bInheritPitch = true;
		SpringArmComponent->bInheritYaw = true;
		SpringArmComponent->bInheritRoll = false;
		SpringArmComponent->bDoCollisionTest = false; // Disable collision for smooth camera movement

		// Set socket offset for better viewing angle
		SpringArmComponent->SocketOffset = FVector(0.0f, 0.0f, 0.0f);
		SpringArmComponent->TargetOffset = FVector(0.0f, 0.0f, 0.0f);

		CurrentCameraDistance = DefaultCameraDistance;
	}

	if (CameraComponent)
	{
		// Configure camera for architectural viewing
		CameraComponent->SetFieldOfView(75.0f); // Good FOV for architectural viewing
		CameraComponent->SetConstraintAspectRatio(false);
	}
}