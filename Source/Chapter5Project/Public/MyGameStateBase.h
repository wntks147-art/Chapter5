#pragma once



#include "CoreMinimal.h"

#include "GameFramework/GameStateBase.h"

#include "MyGameStateBase.generated.h"



UCLASS()

class CHAPTER5PROJECT_API AMyGameStateBase : public AGameStateBase

{

	GENERATED_BODY()



public:


	AMyGameStateBase();

	

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "WaveSystem")

	float CurrentHP = 100.0f;



	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "WaveSystem")

	float MaxHP = 100.0f;



	

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "WaveSystem")

	int32 CurrentLevel = 1;


	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "WaveSystem")

	int32 CurrentWave = 1;



	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "WaveSystem")

	int32 CoinCount = 0;



	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "WaveSystem")

	float RemainingTime = 0.0f;

};