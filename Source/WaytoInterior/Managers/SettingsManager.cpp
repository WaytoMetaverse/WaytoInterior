#include "Managers/SettingsManager.h"
#include "Engine/Engine.h"
#include "HAL/PlatformFilemanager.h"
#include "Misc/FileHelper.h"
#include "Misc/Paths.h"
#include "WaytoInterior.h"

USettingsManager::USettingsManager()
{
}

void USettingsManager::Initialize()
{
	if (bIsInitialized)
	{
		UE_LOG(LogWaytoInterior, Warning, TEXT("SettingsManager already initialized"));
		return;
	}

	UE_LOG(LogWaytoInterior, Log, TEXT("Initializing SettingsManager"));

	SetupDefaultValues();
	LoadSettings(); // Try to load existing settings

	bIsInitialized = true;
}

void USettingsManager::Shutdown()
{
	if (!bIsInitialized)
	{
		return;
	}

	UE_LOG(LogWaytoInterior, Log, TEXT("Shutting down SettingsManager"));

	// Auto-save settings on shutdown
	SaveSettings();

	bIsInitialized = false;
}

void USettingsManager::LoadDefaultSettings()
{
	UE_LOG(LogWaytoInterior, Log, TEXT("Loading default settings"));

	SetupDefaultValues();
	ApplySettings();
}

bool USettingsManager::LoadSettings(const FString& FilePath)
{
	FString SettingsPath = FilePath.IsEmpty() ? GetDefaultSettingsPath() : FilePath;

	UE_LOG(LogWaytoInterior, Log, TEXT("Loading settings from: %s"), *SettingsPath);

	if (!FPlatformFileManager::Get().GetPlatformFile().FileExists(*SettingsPath))
	{
		UE_LOG(LogWaytoInterior, Warning, TEXT("Settings file not found, using defaults"));
		LoadDefaultSettings();
		return false;
	}

	// TODO: Implement JSON/INI file loading
	// For now, use default settings
	LoadDefaultSettings();
	CurrentSettingsPath = SettingsPath;

	return true;
}

bool USettingsManager::SaveSettings(const FString& FilePath)
{
	FString SettingsPath = FilePath.IsEmpty() ? GetDefaultSettingsPath() : FilePath;

	UE_LOG(LogWaytoInterior, Log, TEXT("Saving settings to: %s"), *SettingsPath);

	// TODO: Implement JSON/INI file saving
	// For now, just log that we would save
	CurrentSettingsPath = SettingsPath;

	return true;
}

void USettingsManager::ResetToDefaults()
{
	UE_LOG(LogWaytoInterior, Log, TEXT("Resetting settings to defaults"));

	SetupDefaultValues();
	ApplySettings();
}

void USettingsManager::SetApplicationSettings(const FApplicationSettings& NewSettings)
{
	ApplicationSettings = NewSettings;
	ApplySettings();

	UE_LOG(LogWaytoInterior, Log, TEXT("Application settings updated"));
}

void USettingsManager::SetCameraMovementSpeed(float Speed)
{
	ApplicationSettings.CameraMovementSpeed = FMath::Clamp(Speed, 100.0f, 2000.0f);
	ApplySettings();
}

void USettingsManager::SetMouseSensitivity(float Sensitivity)
{
	ApplicationSettings.MouseSensitivity = FMath::Clamp(Sensitivity, 0.1f, 5.0f);
	ApplySettings();
}

void USettingsManager::SetUITheme(const FString& Theme)
{
	if (Theme == TEXT("Dark") || Theme == TEXT("Light") || Theme == TEXT("Auto"))
	{
		ApplicationSettings.UITheme = Theme;
		ApplySettings();
	}
	else
	{
		UE_LOG(LogWaytoInterior, Warning, TEXT("Invalid UI theme: %s"), *Theme);
	}
}

bool USettingsManager::ValidateSettings() const
{
	bool bValid = true;

	// Validate camera settings
	if (ApplicationSettings.CameraMovementSpeed <= 0.0f || ApplicationSettings.CameraMovementSpeed > 5000.0f)
	{
		UE_LOG(LogWaytoInterior, Warning, TEXT("Invalid camera movement speed: %f"), ApplicationSettings.CameraMovementSpeed);
		bValid = false;
	}

	// Validate UI settings
	if (ApplicationSettings.UIScale <= 0.0f || ApplicationSettings.UIScale > 3.0f)
	{
		UE_LOG(LogWaytoInterior, Warning, TEXT("Invalid UI scale: %f"), ApplicationSettings.UIScale);
		bValid = false;
	}

	// Validate performance settings
	if (ApplicationSettings.TargetFPS <= 0 || ApplicationSettings.TargetFPS > 240)
	{
		UE_LOG(LogWaytoInterior, Warning, TEXT("Invalid target FPS: %d"), ApplicationSettings.TargetFPS);
		bValid = false;
	}

	return bValid;
}

FString USettingsManager::GetDefaultSettingsPath() const
{
	return FPaths::Combine(FPaths::ProjectSavedDir(), TEXT("Config"), TEXT("WaytoInteriorSettings.ini"));
}

void USettingsManager::ApplySettings()
{
	if (!ValidateSettings())
	{
		UE_LOG(LogWaytoInterior, Warning, TEXT("Settings validation failed, some settings may not be applied"));
	}

	// Apply performance settings
	if (GEngine && GEngine->GameViewport)
	{
		// Set target FPS
		if (ApplicationSettings.TargetFPS > 0)
		{
			GEngine->SetMaxFPS(ApplicationSettings.TargetFPS);
		}

		// Set VSync
		// TODO: Apply VSync setting
	}

	// Apply UI settings
	// TODO: Apply UI theme and scale

	UE_LOG(LogWaytoInterior, Log, TEXT("Settings applied successfully"));
}

void USettingsManager::SetupDefaultValues()
{
	// Reset to default values
	ApplicationSettings = FApplicationSettings();

	// Override specific defaults if needed
	ApplicationSettings.DefaultProjectPath = FPaths::Combine(FPaths::ProjectDir(), TEXT("Projects"));
}