#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "MyCoin.generated.h"

// 전방 선언으로 컴파일 속도 최적화
class USphereComponent;
class UStaticMeshComponent;

UCLASS()
class CHAPTER5PROJECT_API AMyCoin : public AActor
{
	GENERATED_BODY()
    
public:	
	AMyCoin();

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