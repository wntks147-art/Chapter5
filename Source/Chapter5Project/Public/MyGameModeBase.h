#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameModeBase.h"
#include "MyGameModeBase.generated.h"

UCLASS()
class CHAPTER5PROJECT_API AMyGameModeBase : public AGameModeBase
{
	GENERATED_BODY()

public:
	UFUNCTION(BlueprintCallable, Category = "GameRules")
	void AddCoin();
	
	UFUNCTION(BlueprintImplementableEvent, Category = "GameRules")
	void OnGameOverVisual();
	
	UFUNCTION(BlueprintImplementableEvent, Category = "GameRules")
	void OnWaveStartedVisual(int32 NewWave);
	
	UFUNCTION(BlueprintImplementableEvent, Category = "GameRules")
	void OnGameClearedVisual();

protected:
	virtual void BeginPlay() override;

	FTimerHandle WaveTimerHandle;
	FTimerHandle CountdownTimerHandle;

	void StartWave();
	void UpdateCountdown();
	void EndWave();
	void NextLevel();
};