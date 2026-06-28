#include "MyGameStateBase.h"

AMyGameStateBase::AMyGameStateBase()
{
	
	CurrentLevel = 1;
	CurrentWave = 1;
	CoinCount = 0;
	RemainingTime = 30.0f;
	
	CurrentHP = 100.0f;
	MaxHP = 100.0f;
}