#include "MyGameModeBase.h"
#include "MyGameStateBase.h" 
#include "Kismet/GameplayStatics.h"

void AMyGameModeBase::BeginPlay()
{
    Super::BeginPlay();
    
    if (AMyGameStateBase* GS = GetGameState<AMyGameStateBase>())
    {
        FString LevelName = UGameplayStatics::GetCurrentLevelName(GetWorld());
        if (LevelName.Contains(TEXT("Level2"))) GS->CurrentLevel = 2;
        else if (LevelName.Contains(TEXT("Level3"))) GS->CurrentLevel = 3;
        else GS->CurrentLevel = 1;
    }
    
    StartWave();
}

void AMyGameModeBase::StartWave()
{
    AMyGameStateBase* GS = GetGameState<AMyGameStateBase>();
    if (!GS) return;

    
    OnWaveStartedVisual(GS->CurrentWave);

    
    if (GS->CurrentWave == 1) GS->RemainingTime = 30.0f;
    else if (GS->CurrentWave == 2) GS->RemainingTime = 25.0f;
    else if (GS->CurrentWave == 3) GS->RemainingTime = 20.0f;

    GetWorldTimerManager().SetTimer(CountdownTimerHandle, this, &AMyGameModeBase::UpdateCountdown, 1.0f, true);
    GetWorldTimerManager().SetTimer(WaveTimerHandle, this, &AMyGameModeBase::EndWave, GS->RemainingTime, false);
}

void AMyGameModeBase::UpdateCountdown()
{
    AMyGameStateBase* GS = GetGameState<AMyGameStateBase>();
    if (GS && GS->RemainingTime > 0)
    {
        GS->RemainingTime -= 1.0f;
    }
}

void AMyGameModeBase::AddCoin()
{
    AMyGameStateBase* GS = GetGameState<AMyGameStateBase>();
    if (GS)
    {
        GS->CoinCount++;
    }
}

void AMyGameModeBase::EndWave()
{
    GetWorldTimerManager().ClearTimer(CountdownTimerHandle);

    AMyGameStateBase* GS = GetGameState<AMyGameStateBase>();
    if (!GS) return;

    if (GS->CurrentWave < 3)
    {
        GS->CurrentWave++;
        StartWave(); 
    }
    else
    {
        NextLevel(); 
    }
}

void AMyGameModeBase::NextLevel()
{
    AMyGameStateBase* GS = GetGameState<AMyGameStateBase>();
    if (!GS) return;

    if (GS->CurrentLevel < 3)
    {
        int32 NextLvl = GS->CurrentLevel + 1;
        FString LevelName = FString::Printf(TEXT("Map_Level%d"), NextLvl); 
        UGameplayStatics::OpenLevel(GetWorld(), FName(*LevelName));
    }
    else
    {
        OnGameClearedVisual();
    }
}