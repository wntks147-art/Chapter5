#include "MyMonster.h"
#include "Components/SphereComponent.h"
#include "Components/StaticMeshComponent.h"
#include "MyGameStateBase.h"          
#include "MyGameModeBase.h"           
#include "GameFramework/Character.h" 

AMyMonster::AMyMonster()
{
	PrimaryActorTick.bCanEverTick = false; 

	CollisionComp = CreateDefaultSubobject<USphereComponent>(TEXT("CollisionComp"));
	CollisionComp->InitSphereRadius(60.0f); 
	CollisionComp->SetCollisionProfileName(TEXT("OverlapAllDynamic"));
	RootComponent = CollisionComp;

	MeshComp = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("MeshComp"));
	MeshComp->SetupAttachment(RootComponent);
	MeshComp->SetCollisionEnabled(ECollisionEnabled::NoCollision);
}

void AMyMonster::BeginPlay()
{
	Super::BeginPlay();
	CollisionComp->OnComponentBeginOverlap.AddDynamic(this, &AMyMonster::OnOverlapBegin);
}

void AMyMonster::OnOverlapBegin(UPrimitiveComponent* OverlappedComp, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
	if (OtherActor && (OtherActor != this) && OtherActor->IsA(ACharacter::StaticClass()))
	{
		AMyGameStateBase* GS = GetWorld()->GetGameState<AMyGameStateBase>();
		if (GS)
		{
			// 플레이어 체력 20 감소
			GS->CurrentHP -= 20.0f; 

			// 🎯 [신규] 피 깎인 직후 0 이하인지 즉시 검사!
			if (GS->CurrentHP <= 0.0f)
			{
				// 현재 게임모드를 가져와서 블루프린트 UI 팝업용 이벤트 호출
				if (AMyGameModeBase* GM = Cast<AMyGameModeBase>(GetWorld()->GetAuthGameMode()))
				{
					GM->OnGameOverVisual();
				}
			}
		}

		// 몬스터 자신은 소멸
		Destroy();
	}
}