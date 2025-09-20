#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "Components/Widget.h"
#include "ViewportWidget.generated.h"

class UCanvasPanel;
class UTextBlock;
class UButton;
class UProgressBar;
class UBorder;

UCLASS()
class WAYTOINTERIOR_API UViewportWidget : public UUserWidget
{
	GENERATED_BODY()

public:
	UViewportWidget(const FObjectInitializer& ObjectInitializer);

protected:
	virtual void NativeConstruct() override;
	virtual void NativeDestruct() override;
	virtual void NativeTick(const FGeometry& MyGeometry, float InDeltaTime) override;

	// Main layout components
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UCanvasPanel> MainCanvas;

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UBorder> ViewportBorder;

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UCanvasPanel> UIOverlay;

	// Top toolbar
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UCanvasPanel> TopToolbar;

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UButton> NewSceneButton;

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UButton> SaveSceneButton;

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UButton> LoadSceneButton;

	// Side panels
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UBorder> LeftPanel;

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UBorder> RightPanel;

	// Status bar
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UCanvasPanel> StatusBar;

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UTextBlock> StatusText;

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UTextBlock> CameraInfoText;

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UTextBlock> ObjectCountText;

	// Viewport information display
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UTextBlock> ViewportInfoText;

	// Button click handlers
	UFUNCTION()
	void OnNewSceneClicked();

	UFUNCTION()
	void OnSaveSceneClicked();

	UFUNCTION()
	void OnLoadSceneClicked();

	// UI update functions
	UFUNCTION(BlueprintCallable, Category = "Viewport")
	void UpdateStatusText(const FString& Text);

	UFUNCTION(BlueprintCallable, Category = "Viewport")
	void UpdateCameraInfo(FVector Location, FRotator Rotation, float Distance);

	UFUNCTION(BlueprintCallable, Category = "Viewport")
	void UpdateObjectCount(int32 Count);

	UFUNCTION(BlueprintCallable, Category = "Viewport")
	void ShowPanel(const FString& PanelName, bool bShow = true);

private:
	void SetupToolbarButtons();
	void SetupPanels();
	void UpdateViewportInfo();

	FTimerHandle UpdateTimerHandle;
};