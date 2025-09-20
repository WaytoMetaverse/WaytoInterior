#include "Core/WaytoInteriorApp.h"
#include "Managers/SceneManager.h"
#include "Managers/InputManager.h"
#include "Managers/SettingsManager.h"
#include "WaytoInterior.h"

void UWaytoInteriorApp::Initialize(FSubsystemCollectionBase& Collection)
{
	Super::Initialize(Collection);

	UE_LOG(LogWaytoInterior, Log, TEXT("Initializing WaytoInterior Application"));

	InitializeApplication();
}

void UWaytoInteriorApp::Deinitialize()
{
	ShutdownApplication();

	Super::Deinitialize();
}

bool UWaytoInteriorApp::InitializeApplication()
{
	if (bIsInitialized)
	{
		UE_LOG(LogWaytoInterior, Warning, TEXT("Application already initialized"));
		return true;
	}

	UE_LOG(LogWaytoInterior, Log, TEXT("Starting application initialization"));

	// Initialize core managers
	InitializeManagers();

	// Load default settings
	LoadDefaultSettings();

	bIsInitialized = true;

	UE_LOG(LogWaytoInterior, Log, TEXT("Application initialization completed successfully"));
	return true;
}

void UWaytoInteriorApp::ShutdownApplication()
{
	if (!bIsInitialized)
	{
		return;
	}

	UE_LOG(LogWaytoInterior, Log, TEXT("Shutting down WaytoInterior Application"));

	// Cleanup managers
	if (SceneManager)
	{
		SceneManager->Shutdown();
		SceneManager = nullptr;
	}

	if (InputManager)
	{
		InputManager->Shutdown();
		InputManager = nullptr;
	}

	if (SettingsManager)
	{
		SettingsManager->SaveSettings();
		SettingsManager = nullptr;
	}

	bIsInitialized = false;
}

void UWaytoInteriorApp::InitializeManagers()
{
	// Create and initialize scene manager
	SceneManager = NewObject<USceneManager>(this);
	if (SceneManager)
	{
		SceneManager->Initialize();
	}

	// Create and initialize input manager
	InputManager = NewObject<UInputManager>(this);
	if (InputManager)
	{
		InputManager->Initialize();
	}

	// Create and initialize settings manager
	SettingsManager = NewObject<USettingsManager>(this);
	if (SettingsManager)
	{
		SettingsManager->Initialize();
	}
}

void UWaytoInteriorApp::LoadDefaultSettings()
{
	if (SettingsManager)
	{
		SettingsManager->LoadDefaultSettings();
	}
}