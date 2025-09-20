#pragma once

#include "CoreMinimal.h"
#include "UObject/NoExportTypes.h"
#include "InputActionValue.h"
#include "InputManager.generated.h"

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnViewportClick, FVector2D, ScreenPosition);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnViewportDrag, FVector2D, DragDelta);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnCameraZoom, float, ZoomDelta);

UCLASS(BlueprintType)
class WAYTOINTERIOR_API UInputManager : public UObject
{
	GENERATED_BODY()

public:
	UInputManager();

	// Lifecycle
	UFUNCTION(BlueprintCallable, Category = "Input")
	void Initialize();

	UFUNCTION(BlueprintCallable, Category = "Input")
	void Shutdown();

	// Input state
	UFUNCTION(BlueprintPure, Category = "Input")
	bool IsMouseButtonPressed(int32 MouseButton) const;

	UFUNCTION(BlueprintPure, Category = "Input")
	FVector2D GetMousePosition() const;

	UFUNCTION(BlueprintPure, Category = "Input")
	FVector2D GetMouseDelta() const;

	// Input modes
	UFUNCTION(BlueprintCallable, Category = "Input")
	void SetInputMode(const FString& ModeName);

	UFUNCTION(BlueprintPure, Category = "Input")
	FString GetCurrentInputMode() const { return CurrentInputMode; }

	// Input events
	UPROPERTY(BlueprintAssignable, Category = "Input Events")
	FOnViewportClick OnViewportClick;

	UPROPERTY(BlueprintAssignable, Category = "Input Events")
	FOnViewportDrag OnViewportDrag;

	UPROPERTY(BlueprintAssignable, Category = "Input Events")
	FOnCameraZoom OnCameraZoom;

	// Input processing
	UFUNCTION(BlueprintCallable, Category = "Input")
	void ProcessMouseClick(FVector2D ScreenPosition, int32 MouseButton);

	UFUNCTION(BlueprintCallable, Category = "Input")
	void ProcessMouseDrag(FVector2D DragDelta);

	UFUNCTION(BlueprintCallable, Category = "Input")
	void ProcessMouseWheel(float WheelDelta);

	// Keyboard shortcuts
	UFUNCTION(BlueprintCallable, Category = "Input")
	void RegisterShortcut(const FString& ShortcutName, const FString& KeyCombination);

	UFUNCTION(BlueprintCallable, Category = "Input")
	bool IsShortcutPressed(const FString& ShortcutName) const;

protected:
	// Input state tracking
	FVector2D LastMousePosition;
	FVector2D CurrentMousePosition;
	TMap<int32, bool> MouseButtonStates;

	// Input modes for different tools
	FString CurrentInputMode = TEXT("Default");
	TMap<FString, bool> InputModes;

	// Keyboard shortcuts
	TMap<FString, FString> RegisteredShortcuts;

private:
	bool bIsInitialized = false;

	void SetupDefaultInputModes();
	void SetupDefaultShortcuts();
};