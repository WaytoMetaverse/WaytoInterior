#pragma once

#include "CoreMinimal.h"
#include "GameFramework/PlayerController.h"
#include "InputActionValue.h"
#include "WaytoInteriorPlayerController.generated.h"

UCLASS()
class WAYTOINTERIOR_API AWaytoInteriorPlayerController : public APlayerController
{
	GENERATED_BODY()

public:
	AWaytoInteriorPlayerController();

protected:
	virtual void BeginPlay() override;
	virtual void SetupInputComponent() override;

	// Input Actions
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Input")
	class UInputMappingContext* DefaultMappingContext;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Input")
	class UInputAction* MoveAction;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Input")
	class UInputAction* LookAction;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Input")
	class UInputAction* SelectAction;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Input")
	class UInputAction* ZoomAction;

	// Input handlers
	void Move(const FInputActionValue& Value);
	void Look(const FInputActionValue& Value);
	void Select(const FInputActionValue& Value);
	void Zoom(const FInputActionValue& Value);

	// Mouse and keyboard handling
	virtual void SetupInputComponent() override;
	virtual bool InputKey(const FInputKeyParams& Params) override;

	// UI management
	UFUNCTION(BlueprintCallable, Category = "UI")
	void ShowMainUI();

	UFUNCTION(BlueprintCallable, Category = "UI")
	void HideMainUI();

private:
	void SetupDefaultInputMapping();
	void HandleObjectSelection(FVector2D ScreenPosition);

	UPROPERTY()
	TObjectPtr<class UViewportWidget> MainViewportWidget;

	bool bShowMouseCursor = true;
};