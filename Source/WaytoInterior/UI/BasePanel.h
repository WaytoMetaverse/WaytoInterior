#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "BasePanel.generated.h"

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnPanelClosed, UBasePanel*, Panel);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FOnPanelResized, UBasePanel*, Panel, FVector2D, NewSize);

UENUM(BlueprintType)
enum class EPanelDockPosition : uint8
{
	None,
	Left,
	Right,
	Top,
	Bottom,
	Center
};

UCLASS(BlueprintType, Blueprintable)
class WAYTOINTERIOR_API UBasePanel : public UUserWidget
{
	GENERATED_BODY()

public:
	UBasePanel(const FObjectInitializer& ObjectInitializer);

	// Panel properties
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Panel")
	FText PanelTitle;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Panel")
	FVector2D MinSize = FVector2D(200, 150);

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Panel")
	FVector2D MaxSize = FVector2D(800, 600);

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Panel")
	FVector2D DefaultSize = FVector2D(300, 400);

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Panel")
	EPanelDockPosition DockPosition = EPanelDockPosition::None;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Panel")
	bool bCanResize = true;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Panel")
	bool bCanDock = true;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Panel")
	bool bCanClose = true;

	// Events
	UPROPERTY(BlueprintAssignable, Category = "Panel Events")
	FOnPanelClosed OnPanelClosed;

	UPROPERTY(BlueprintAssignable, Category = "Panel Events")
	FOnPanelResized OnPanelResized;

	// Panel management
	UFUNCTION(BlueprintCallable, Category = "Panel")
	virtual void ShowPanel();

	UFUNCTION(BlueprintCallable, Category = "Panel")
	virtual void HidePanel();

	UFUNCTION(BlueprintCallable, Category = "Panel")
	virtual void ClosePanel();

	UFUNCTION(BlueprintCallable, Category = "Panel")
	virtual void DockToPosition(EPanelDockPosition Position);

	UFUNCTION(BlueprintCallable, Category = "Panel")
	virtual void SetPanelSize(FVector2D NewSize);

	UFUNCTION(BlueprintPure, Category = "Panel")
	FVector2D GetPanelSize() const;

	UFUNCTION(BlueprintPure, Category = "Panel")
	bool IsDocked() const { return DockPosition != EPanelDockPosition::None; }

protected:
	virtual void NativeConstruct() override;
	virtual void NativeDestruct() override;

	// Virtual methods for derived classes
	virtual void OnPanelShown() {}
	virtual void OnPanelHidden() {}
	virtual void OnPanelClosed() {}
	virtual void OnPanelResized(FVector2D NewSize) {}
	virtual void OnPanelDocked(EPanelDockPosition Position) {}

	// UI Components (can be bound from Blueprint)
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<class UBorder> PanelBorder;

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<class UTextBlock> TitleText;

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<class UButton> CloseButton;

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<class UCanvasPanel> ContentArea;

private:
	void SetupPanelComponents();

	UFUNCTION()
	void OnCloseButtonClicked();

	FVector2D CurrentSize;
	bool bIsVisible = false;
};