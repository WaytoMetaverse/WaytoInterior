#pragma once

#include "CoreMinimal.h"
#include "UObject/NoExportTypes.h"
#include "Engine/World.h"
#include "SceneManager.generated.h"

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnSceneObjectSelected, AActor*, SelectedActor);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnSceneObjectAdded, AActor*, AddedActor);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnSceneObjectRemoved, AActor*, RemovedActor);

UCLASS(BlueprintType)
class WAYTOINTERIOR_API USceneManager : public UObject
{
	GENERATED_BODY()

public:
	USceneManager();

	// Lifecycle
	UFUNCTION(BlueprintCallable, Category = "Scene")
	void Initialize();

	UFUNCTION(BlueprintCallable, Category = "Scene")
	void Shutdown();

	// Scene management
	UFUNCTION(BlueprintCallable, Category = "Scene")
	void NewScene();

	UFUNCTION(BlueprintCallable, Category = "Scene")
	bool LoadScene(const FString& ScenePath);

	UFUNCTION(BlueprintCallable, Category = "Scene")
	bool SaveScene(const FString& ScenePath);

	// Object management
	UFUNCTION(BlueprintCallable, Category = "Scene")
	AActor* AddObjectToScene(UClass* ActorClass, FVector Location = FVector::ZeroVector, FRotator Rotation = FRotator::ZeroRotator);

	UFUNCTION(BlueprintCallable, Category = "Scene")
	void RemoveObjectFromScene(AActor* Actor);

	UFUNCTION(BlueprintCallable, Category = "Scene")
	void SelectObject(AActor* Actor);

	UFUNCTION(BlueprintCallable, Category = "Scene")
	void DeselectAll();

	// Getters
	UFUNCTION(BlueprintPure, Category = "Scene")
	AActor* GetSelectedObject() const { return SelectedActor.Get(); }

	UFUNCTION(BlueprintPure, Category = "Scene")
	TArray<AActor*> GetSceneObjects() const;

	UFUNCTION(BlueprintPure, Category = "Scene")
	int32 GetObjectCount() const { return SceneObjects.Num(); }

	// Events
	UPROPERTY(BlueprintAssignable, Category = "Scene Events")
	FOnSceneObjectSelected OnObjectSelected;

	UPROPERTY(BlueprintAssignable, Category = "Scene Events")
	FOnSceneObjectAdded OnObjectAdded;

	UPROPERTY(BlueprintAssignable, Category = "Scene Events")
	FOnSceneObjectRemoved OnObjectRemoved;

protected:
	// Scene state
	UPROPERTY()
	TArray<TWeakObjectPtr<AActor>> SceneObjects;

	UPROPERTY()
	TWeakObjectPtr<AActor> SelectedActor;

	// Helper functions
	void CleanupInvalidObjects();
	void SetupDefaultScene();

private:
	bool bIsInitialized = false;
	FString CurrentScenePath;
};