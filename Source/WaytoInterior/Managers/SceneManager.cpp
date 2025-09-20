#include "Managers/SceneManager.h"
#include "Engine/World.h"
#include "Engine/StaticMeshActor.h"
#include "Components/StaticMeshComponent.h"
#include "UObject/ConstructorHelpers.h"
#include "WaytoInterior.h"

USceneManager::USceneManager()
{
}

void USceneManager::Initialize()
{
	if (bIsInitialized)
	{
		UE_LOG(LogWaytoInterior, Warning, TEXT("SceneManager already initialized"));
		return;
	}

	UE_LOG(LogWaytoInterior, Log, TEXT("Initializing SceneManager"));

	SceneObjects.Empty();
	SelectedActor = nullptr;
	CurrentScenePath.Empty();

	SetupDefaultScene();

	bIsInitialized = true;
}

void USceneManager::Shutdown()
{
	if (!bIsInitialized)
	{
		return;
	}

	UE_LOG(LogWaytoInterior, Log, TEXT("Shutting down SceneManager"));

	DeselectAll();
	SceneObjects.Empty();

	bIsInitialized = false;
}

void USceneManager::NewScene()
{
	UE_LOG(LogWaytoInterior, Log, TEXT("Creating new scene"));

	// Clear current scene
	DeselectAll();

	// Remove all scene objects
	for (auto& WeakActor : SceneObjects)
	{
		if (AActor* Actor = WeakActor.Get())
		{
			Actor->Destroy();
		}
	}

	SceneObjects.Empty();
	CurrentScenePath.Empty();

	// Setup default scene
	SetupDefaultScene();
}

bool USceneManager::LoadScene(const FString& ScenePath)
{
	UE_LOG(LogWaytoInterior, Log, TEXT("Loading scene: %s"), *ScenePath);

	// TODO: Implement scene loading from file
	// For now, create a basic scene

	NewScene();
	CurrentScenePath = ScenePath;

	return true;
}

bool USceneManager::SaveScene(const FString& ScenePath)
{
	UE_LOG(LogWaytoInterior, Log, TEXT("Saving scene: %s"), *ScenePath);

	// TODO: Implement scene saving to file
	CurrentScenePath = ScenePath;

	return true;
}

AActor* USceneManager::AddObjectToScene(UClass* ActorClass, FVector Location, FRotator Rotation)
{
	if (!ActorClass)
	{
		UE_LOG(LogWaytoInterior, Warning, TEXT("Cannot add object: ActorClass is null"));
		return nullptr;
	}

	UWorld* World = GetWorld();
	if (!World)
	{
		UE_LOG(LogWaytoInterior, Error, TEXT("Cannot add object: World is null"));
		return nullptr;
	}

	// Spawn the actor
	FActorSpawnParameters SpawnParams;
	SpawnParams.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AdjustIfPossibleButAlwaysSpawn;

	AActor* NewActor = World->SpawnActor<AActor>(ActorClass, Location, Rotation, SpawnParams);
	if (NewActor)
	{
		SceneObjects.Add(NewActor);
		OnObjectAdded.Broadcast(NewActor);

		UE_LOG(LogWaytoInterior, Log, TEXT("Added object to scene: %s"), *NewActor->GetName());
	}

	return NewActor;
}

void USceneManager::RemoveObjectFromScene(AActor* Actor)
{
	if (!Actor)
	{
		return;
	}

	// Deselect if this actor is selected
	if (SelectedActor.Get() == Actor)
	{
		DeselectAll();
	}

	// Remove from scene objects list
	SceneObjects.RemoveAll([Actor](const TWeakObjectPtr<AActor>& WeakActor)
	{
		return WeakActor.Get() == Actor;
	});

	// Destroy the actor
	Actor->Destroy();

	OnObjectRemoved.Broadcast(Actor);

	UE_LOG(LogWaytoInterior, Log, TEXT("Removed object from scene: %s"), *Actor->GetName());
}

void USceneManager::SelectObject(AActor* Actor)
{
	if (SelectedActor.Get() == Actor)
	{
		return; // Already selected
	}

	// Deselect previous object
	if (AActor* PreviousSelected = SelectedActor.Get())
	{
		// TODO: Remove selection highlight
	}

	// Select new object
	SelectedActor = Actor;

	if (Actor)
	{
		// TODO: Add selection highlight
		UE_LOG(LogWaytoInterior, Log, TEXT("Selected object: %s"), *Actor->GetName());
	}

	OnObjectSelected.Broadcast(Actor);
}

void USceneManager::DeselectAll()
{
	if (AActor* CurrentSelected = SelectedActor.Get())
	{
		// TODO: Remove selection highlight
		UE_LOG(LogWaytoInterior, Log, TEXT("Deselected object: %s"), *CurrentSelected->GetName());
	}

	SelectedActor = nullptr;
	OnObjectSelected.Broadcast(nullptr);
}

TArray<AActor*> USceneManager::GetSceneObjects() const
{
	TArray<AActor*> ValidObjects;

	for (const auto& WeakActor : SceneObjects)
	{
		if (AActor* Actor = WeakActor.Get())
		{
			ValidObjects.Add(Actor);
		}
	}

	return ValidObjects;
}

void USceneManager::CleanupInvalidObjects()
{
	SceneObjects.RemoveAll([](const TWeakObjectPtr<AActor>& WeakActor)
	{
		return !WeakActor.IsValid();
	});
}

void USceneManager::SetupDefaultScene()
{
	UWorld* World = GetWorld();
	if (!World)
	{
		return;
	}

	UE_LOG(LogWaytoInterior, Log, TEXT("Setting up default scene"));

	// Add some basic objects for testing
	// TODO: Replace with proper furniture/material objects

	// Add a floor plane
	if (AActor* FloorActor = AddObjectToScene(AStaticMeshActor::StaticClass(), FVector(0, 0, -50), FRotator::ZeroRotator))
	{
		if (AStaticMeshActor* FloorMeshActor = Cast<AStaticMeshActor>(FloorActor))
		{
			// TODO: Set up floor mesh and material
		}
	}

	// Add some test objects
	AddObjectToScene(AStaticMeshActor::StaticClass(), FVector(200, 0, 0), FRotator::ZeroRotator);
	AddObjectToScene(AStaticMeshActor::StaticClass(), FVector(-200, 200, 0), FRotator::ZeroRotator);
	AddObjectToScene(AStaticMeshActor::StaticClass(), FVector(-200, -200, 100), FRotator::ZeroRotator);
}