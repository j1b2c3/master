#pragma once

#include "CoreMinimal.h"
#include "Subsystems/WorldSubsystem.h"
#include "PooledObject.h"
#include "PooledObjectData.h"
#include "MyObjectPoolSubsystem.generated.h"

DECLARE_DYNAMIC_MULTICAST_DELEGATE(FPoolerCleanupSubsystemSignature);

USTRUCT(BlueprintType)
struct FSingleObjectPoolSubsystem
{
	GENERATED_BODY()

	UPROPERTY(VisibleInstanceOnly, BlueprintReadOnly)
	TArray<TObjectPtr<class UPooledObject>> PooledObjects;
};

UCLASS()
class MASTER_API UMyObjectPoolSubsystem : public UWorldSubsystem
{
	GENERATED_BODY()

public:
	UMyObjectPoolSubsystem();

	virtual void Initialize(FSubsystemCollectionBase& Collection) override;
	virtual void Deinitialize() override;
	virtual void OnWorldBeginPlay(UWorld& InWorld) override;

	UPROPERTY(BlueprintAssignable, Category = "Object Pool")
	FPoolerCleanupSubsystemSignature OnPoolerCleanup;

	UFUNCTION(BlueprintCallable, Category = "Object Pool")
	void SetupPools(const TArray<FPooledObjectData>& InPoolData);

	UFUNCTION(BlueprintCallable, Category = "Object Pool")
	AActor* GetPooledActor(FString Name);

	UFUNCTION(BlueprintCallable, Category = "Object Pool")
	void RecycleActor(AActor* PooledActor);

	UFUNCTION(BlueprintCallable, Category = "Object Pool")
	void RecyclePooledObject(class UPooledObject* PoolCompRef);

	UFUNCTION(BlueprintCallable, Category = "Object Pool")
	void Broadcast_PoolerCleanup();

protected:
	UPROPERTY()
	TArray<FPooledObjectData> PooledObjectData;

	UPROPERTY()
	TArray<FSingleObjectPoolSubsystem> Pools;

private:
	void RegenItem(int32 PoolIndex, int32 PositionIndex);
	void InitializePools();
};
