#pragma once

#include "CoreMinimal.h"
#include "Subsystems/GameInstanceSubsystem.h"
#include "WaytoInteriorApp.generated.h"

UCLASS()
class WAYTOINTERIOR_API UWaytoInteriorApp : public UGameInstanceSubsystem
{
	GENERATED_BODY()

public:
	// USubsystem interface
	virtual void Initialize(FSubsystemCollectionBase& Collection) override;
	virtual void Deinitialize() override;

	// Application lifecycle
	UFUNCTION(BlueprintCallable, Category = "WaytoInterior")
	bool InitializeApplication();

	UFUNCTION(BlueprintCallable, Category = "WaytoInterior")
	void ShutdownApplication();

	// Getters for core managers
	UFUNCTION(BlueprintPure, Category = "WaytoInterior")
	class USceneManager* GetSceneManager() const { return SceneManager; }

	UFUNCTION(BlueprintPure, Category = "WaytoInterior")
	class UInputManager* GetInputManager() const { return InputManager; }

	UFUNCTION(BlueprintPure, Category = "WaytoInterior")
	class USettingsManager* GetSettingsManager() const { return SettingsManager; }

protected:
	UPROPERTY()
	TObjectPtr<class USceneManager> SceneManager;

	UPROPERTY()
	TObjectPtr<class UInputManager> InputManager;

	UPROPERTY()
	TObjectPtr<class USettingsManager> SettingsManager;

private:
	bool bIsInitialized = false;

	void InitializeManagers();
	void LoadDefaultSettings();
};