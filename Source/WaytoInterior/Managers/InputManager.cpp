#include "Managers/InputManager.h"
#include "Engine/World.h"
#include "Framework/Application/SlateApplication.h"
#include "WaytoInterior.h"

UInputManager::UInputManager()
{
}

void UInputManager::Initialize()
{
	if (bIsInitialized)
	{
		UE_LOG(LogWaytoInterior, Warning, TEXT("InputManager already initialized"));
		return;
	}

	UE_LOG(LogWaytoInterior, Log, TEXT("Initializing InputManager"));

	// Initialize input state
	LastMousePosition = FVector2D::ZeroVector;
	CurrentMousePosition = FVector2D::ZeroVector;
	MouseButtonStates.Empty();

	SetupDefaultInputModes();
	SetupDefaultShortcuts();

	bIsInitialized = true;
}

void UInputManager::Shutdown()
{
	if (!bIsInitialized)
	{
		return;
	}

	UE_LOG(LogWaytoInterior, Log, TEXT("Shutting down InputManager"));

	MouseButtonStates.Empty();
	InputModes.Empty();
	RegisteredShortcuts.Empty();

	bIsInitialized = false;
}

bool UInputManager::IsMouseButtonPressed(int32 MouseButton) const
{
	if (const bool* ButtonState = MouseButtonStates.Find(MouseButton))
	{
		return *ButtonState;
	}
	return false;
}

FVector2D UInputManager::GetMousePosition() const
{
	return CurrentMousePosition;
}

FVector2D UInputManager::GetMouseDelta() const
{
	return CurrentMousePosition - LastMousePosition;
}

void UInputManager::SetInputMode(const FString& ModeName)
{
	if (InputModes.Contains(ModeName))
	{
		CurrentInputMode = ModeName;
		UE_LOG(LogWaytoInterior, Log, TEXT("Input mode changed to: %s"), *ModeName);
	}
	else
	{
		UE_LOG(LogWaytoInterior, Warning, TEXT("Unknown input mode: %s"), *ModeName);
	}
}

void UInputManager::ProcessMouseClick(FVector2D ScreenPosition, int32 MouseButton)
{
	// Update mouse position
	LastMousePosition = CurrentMousePosition;
	CurrentMousePosition = ScreenPosition;

	// Update button state
	MouseButtonStates.FindOrAdd(MouseButton) = true;

	// Broadcast click event
	OnViewportClick.Broadcast(ScreenPosition);

	UE_LOG(LogWaytoInterior, VeryVerbose, TEXT("Mouse click: Button %d at (%.0f, %.0f)"),
		MouseButton, ScreenPosition.X, ScreenPosition.Y);
}

void UInputManager::ProcessMouseDrag(FVector2D DragDelta)
{
	// Broadcast drag event
	OnViewportDrag.Broadcast(DragDelta);

	UE_LOG(LogWaytoInterior, VeryVerbose, TEXT("Mouse drag: Delta (%.0f, %.0f)"),
		DragDelta.X, DragDelta.Y);
}

void UInputManager::ProcessMouseWheel(float WheelDelta)
{
	// Broadcast zoom event
	OnCameraZoom.Broadcast(WheelDelta);

	UE_LOG(LogWaytoInterior, VeryVerbose, TEXT("Mouse wheel: Delta %.2f"), WheelDelta);
}

void UInputManager::RegisterShortcut(const FString& ShortcutName, const FString& KeyCombination)
{
	RegisteredShortcuts.FindOrAdd(ShortcutName) = KeyCombination;

	UE_LOG(LogWaytoInterior, Log, TEXT("Registered shortcut: %s = %s"), *ShortcutName, *KeyCombination);
}

bool UInputManager::IsShortcutPressed(const FString& ShortcutName) const
{
	// TODO: Implement shortcut detection based on current key states
	// This would need to parse the key combination and check against current input state

	return false;
}

void UInputManager::SetupDefaultInputModes()
{
	InputModes.Add(TEXT("Default"), true);
	InputModes.Add(TEXT("Selection"), true);
	InputModes.Add(TEXT("Navigation"), true);
	InputModes.Add(TEXT("Transform"), true);
	InputModes.Add(TEXT("Measurement"), true);

	CurrentInputMode = TEXT("Default");
}

void UInputManager::SetupDefaultShortcuts()
{
	// File operations
	RegisterShortcut(TEXT("NewScene"), TEXT("Ctrl+N"));
	RegisterShortcut(TEXT("SaveScene"), TEXT("Ctrl+S"));
	RegisterShortcut(TEXT("LoadScene"), TEXT("Ctrl+O"));

	// Edit operations
	RegisterShortcut(TEXT("Undo"), TEXT("Ctrl+Z"));
	RegisterShortcut(TEXT("Redo"), TEXT("Ctrl+Y"));
	RegisterShortcut(TEXT("Copy"), TEXT("Ctrl+C"));
	RegisterShortcut(TEXT("Paste"), TEXT("Ctrl+V"));
	RegisterShortcut(TEXT("Delete"), TEXT("Delete"));

	// Selection operations
	RegisterShortcut(TEXT("SelectAll"), TEXT("Ctrl+A"));
	RegisterShortcut(TEXT("DeselectAll"), TEXT("Ctrl+D"));

	// View operations
	RegisterShortcut(TEXT("FitToView"), TEXT("F"));
	RegisterShortcut(TEXT("TopView"), TEXT("Numpad7"));
	RegisterShortcut(TEXT("FrontView"), TEXT("Numpad1"));
	RegisterShortcut(TEXT("SideView"), TEXT("Numpad3"));
}