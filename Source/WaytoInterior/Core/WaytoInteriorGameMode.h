#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameModeBase.h"
#include "WaytoInteriorGameMode.generated.h"

UCLASS()
class WAYTOINTERIOR_API AWaytoInteriorGameMode : public AGameModeBase
{
	GENERATED_BODY()

public:
	AWaytoInteriorGameMode();

protected:
	virtual void BeginPlay() override;
	virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override;

	// Game mode overrides
	virtual void InitGame(const FString& MapName, const FString& Options, FString& ErrorMessage) override;
	virtual void RestartPlayer(AController* NewPlayer) override;

private:
	void SetupDefaultClasses();
};