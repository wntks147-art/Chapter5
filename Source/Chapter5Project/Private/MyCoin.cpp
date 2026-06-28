#include "MyCoin.h"
#include "Components/SphereComponent.h"
#include "Components/StaticMeshComponent.h"
#include "MyGameModeBase.h"         
#include "GameFramework/Character.h" 

AMyCoin::AMyCoin()
{
	PrimaryActorTick.bCanEverTick = false; 

	
	CollisionComp = CreateDefaultSubobject<USphereComponent>(TEXT("CollisionComp"));
	CollisionComp->InitSphereRadius(50.0f); 
	CollisionComp->SetCollisionProfileName(TEXT("OverlapAllDynamic")); 
	RootComponent = CollisionComp;

	
	MeshComp = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("MeshComp"));
	MeshComp->SetupAttachment(RootComponent);
	MeshComp->SetCollisionEnabled(ECollisionEnabled::NoCollision); 
}

void AMyCoin::BeginPlay()
{
	Super::BeginPlay();
    
	
	CollisionComp->OnComponentBeginOverlap.AddDynamic(this, &AMyCoin::OnOverlapBegin);
}


void AMyCoin::OnOverlapBegin(UPrimitiveComponent* OverlappedComp, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
	
	if (OtherActor && (OtherActor != this) && OtherActor->IsA(ACharacter::StaticClass()))
	{
		
		AMyGameModeBase* GM = Cast<AMyGameModeBase>(GetWorld()->GetAuthGameMode());
		if (GM)
		{
			GM->AddCoin(); 
		}

		
		Destroy();
	}
}