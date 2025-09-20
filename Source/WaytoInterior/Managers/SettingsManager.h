#pragma once

#include "CoreMinimal.h"
#include "UObject/NoExportTypes.h"
#include "Engine/DataAsset.h"
#include "SettingsManager.generated.h"

USTRUCT(BlueprintType)
struct FApplicationSettings
{
	GENERATED_BODY()

	// Application settings
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Application")
	bool bAutoSave = true;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Application")
	float AutoSaveInterval = 300.0f; // 5 minutes

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Application")
	FString DefaultProjectPath = TEXT("C:/WaytoInterior/Projects");

	// Viewport settings
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Viewport")
	float CameraMovementSpeed = 600.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Viewport")
	float CameraRotationSpeed = 45.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Viewport")
	float MouseSensitivity = 1.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Viewport")
	bool bInvertMouseY = false;

	// UI settings
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "UI")
	float UIScale = 1.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "UI")
	FString UITheme = TEXT("Dark");

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "UI")
	bool bShowGridByDefault = true;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "UI")
	bool bShowStatusBar = true;

	// Performance settings
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Performance")
	int32 TargetFPS = 60;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Performance")
	bool bVSync = true;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Performance")
	int32 MaxObjectsInScene = 10000;
};

UCLASS(BlueprintType)
class WAYTOINTERIOR_API USettingsManager : public UObject
{
	GENERATED_BODY()

public:
	USettingsManager();

	// Lifecycle
	UFUNCTION(BlueprintCallable, Category = "Settings")
	void Initialize();

	UFUNCTION(BlueprintCallable, Category = "Settings")
	void Shutdown();

	// Settings management
	UFUNCTION(BlueprintCallable, Category = "Settings")
	void LoadDefaultSettings();

	UFUNCTION(BlueprintCallable, Category = "Settings")
	bool LoadSettings(const FString& FilePath = TEXT(""));

	UFUNCTION(BlueprintCallable, Category = "Settings")
	bool SaveSettings(const FString& FilePath = TEXT(""));

	UFUNCTION(BlueprintCallable, Category = "Settings")
	void ResetToDefaults();

	// Settings access
	UFUNCTION(BlueprintPure, Category = "Settings")
	const FApplicationSettings& GetApplicationSettings() const { return ApplicationSettings; }

	UFUNCTION(BlueprintCallable, Category = "Settings")
	void SetApplicationSettings(const FApplicationSettings& NewSettings);

	// Individual setting getters/setters
	UFUNCTION(BlueprintPure, Category = "Settings")
	float GetCameraMovementSpeed() const { return ApplicationSettings.CameraMovementSpeed; }

	UFUNCTION(BlueprintCallable, Category = "Settings")
	void SetCameraMovementSpeed(float Speed);

	UFUNCTION(BlueprintPure, Category = "Settings")
	float GetMouseSensitivity() const { return ApplicationSettings.MouseSensitivity; }

	UFUNCTION(BlueprintCallable, Category = "Settings")
	void SetMouseSensitivity(float Sensitivity);

	UFUNCTION(BlueprintPure, Category = "Settings")
	FString GetUITheme() const { return ApplicationSettings.UITheme; }

	UFUNCTION(BlueprintCallable, Category = "Settings")
	void SetUITheme(const FString& Theme);

	// Settings validation
	UFUNCTION(BlueprintCallable, Category = "Settings")
	bool ValidateSettings() const;

protected:
	UPROPERTY(BlueprintReadOnly, Category = "Settings")
	FApplicationSettings ApplicationSettings;

	FString GetDefaultSettingsPath() const;
	void ApplySettings();

private:
	bool bIsInitialized = false;
	FString CurrentSettingsPath;

	void SetupDefaultValues();
};