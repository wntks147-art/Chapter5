#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "MyMonster.generated.h"

class USphereComponent;
class UStaticMeshComponent;

UCLASS()
class CHAPTER5PROJECT_API AMyMonster : public AActor
{
	GENERATED_BODY()
    
public:	
	AMyMonster();

protected:
	virtual void BeginPlay() override;

	
	UPROPERTY(VisibleAnywhere, Category = "Components")
	USphereComponent* CollisionComp;

	
	UPROPERTY(VisibleAnywhere, Category = "Components")
	UStaticMeshComponent* MeshComp;

	
	UFUNCTION()
	void OnOverlapBegin(
		UPrimitiveComponent* OverlappedComp, 
		AActor* OtherActor, 
		UPrimitiveComponent* OtherComp, 
		int32 OtherBodyIndex, 
		bool bFromSweep, 
		const FHitResult& SweepResult
	);
};
