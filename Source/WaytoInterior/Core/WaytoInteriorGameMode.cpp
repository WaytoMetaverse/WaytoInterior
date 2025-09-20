#include "Core/WaytoInteriorGameMode.h"
#include "Core/WaytoInteriorPlayerController.h"
#include "Core/WaytoInteriorPawn.h"
#include "WaytoInterior.h"

AWaytoInteriorGameMode::AWaytoInteriorGameMode()
{
	PrimaryActorTick.bCanEverTick = false;

	SetupDefaultClasses();

	UE_LOG(LogWaytoInterior, Log, TEXT("WaytoInterior GameMode constructed"));
}

void AWaytoInteriorGameMode::BeginPlay()
{
	Super::BeginPlay();

	UE_LOG(LogWaytoInterior, Log, TEXT("WaytoInterior GameMode BeginPlay"));
}

void AWaytoInteriorGameMode::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
	UE_LOG(LogWaytoInterior, Log, TEXT("WaytoInterior GameMode EndPlay"));

	Super::EndPlay(EndPlayReason);
}

void AWaytoInteriorGameMode::InitGame(const FString& MapName, const FString& Options, FString& ErrorMessage)
{
	Super::InitGame(MapName, Options, ErrorMessage);

	UE_LOG(LogWaytoInterior, Log, TEXT("Initializing game with map: %s"), *MapName);
}

void AWaytoInteriorGameMode::RestartPlayer(AController* NewPlayer)
{
	// Custom player restart logic for architectural viewport
	Super::RestartPlayer(NewPlayer);
}

void AWaytoInteriorGameMode::SetupDefaultClasses()
{
	// Set default player controller class
	PlayerControllerClass = AWaytoInteriorPlayerController::StaticClass();

	// Set default pawn class
	DefaultPawnClass = AWaytoInteriorPawn::StaticClass();

	// Disable spectator class (not needed for design application)
	SpectatorClass = nullptr;
}