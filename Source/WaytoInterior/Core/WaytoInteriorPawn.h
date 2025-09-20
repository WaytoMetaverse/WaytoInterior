#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Pawn.h"
#include "Camera/CameraComponent.h"
#include "GameFramework/SpringArmComponent.h"
#include "WaytoInteriorPawn.generated.h"

UCLASS()
class WAYTOINTERIOR_API AWaytoInteriorPawn : public APawn
{
	GENERATED_BODY()

public:
	AWaytoInteriorPawn();

	// Camera and movement functions
	void HandleZoom(float ZoomValue);

	UFUNCTION(BlueprintCallable, Category = "Camera")
	void SetCameraDistance(float Distance);

	UFUNCTION(BlueprintCallable, Category = "Camera")
	void SetCameraRotation(FRotator Rotation);

	UFUNCTION(BlueprintPure, Category = "Camera")
	float GetCameraDistance() const;

protected:
	virtual void BeginPlay() override;
	virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;

	// Camera components
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Camera")
	TObjectPtr<USpringArmComponent> SpringArmComponent;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Camera")
	TObjectPtr<UCameraComponent> CameraComponent;

	// Movement settings
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Movement")
	float MovementSpeed = 600.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Movement")
	float RotationSpeed = 45.0f;

	// Camera settings
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Camera")
	float MinZoomDistance = 200.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Camera")
	float MaxZoomDistance = 5000.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Camera")
	float ZoomSpeed = 100.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Camera")
	float DefaultCameraDistance = 1000.0f;

private:
	void InitializeComponents();
	void SetupCameraDefaults();

	// Current camera state
	float CurrentCameraDistance;
};