#include "MyObjectPoolSubsystem.h"
#include "PooledObject.h"

UMyObjectPoolSubsystem::UMyObjectPoolSubsystem()
{
}

void UMyObjectPoolSubsystem::Initialize(FSubsystemCollectionBase& Collection)
{
	Super::Initialize(Collection);
}

void UMyObjectPoolSubsystem::Deinitialize()
{
	Super::Deinitialize();
}

void UMyObjectPoolSubsystem::OnWorldBeginPlay(UWorld& InWorld)
{
	Super::OnWorldBeginPlay(InWorld);
	
	InitializePools();
}

void UMyObjectPoolSubsystem::SetupPools(const TArray<FPooledObjectData>& InPoolData)
{
	PooledObjectData = InPoolData;
	
	if (GetWorld() && GetWorld()->IsPlayInEditor())
	{
		InitializePools();
	}
}

void UMyObjectPoolSubsystem::InitializePools()
{
	if (PooledObjectData.Num() == 0) return;

	Pools.Empty();

	FActorSpawnParameters SpawnParams;
	for (int32 PoolIndex = 0; PoolIndex < PooledObjectData.Num(); PoolIndex++)
	{
		FSingleObjectPoolSubsystem CurrentPool;

		SpawnParams.Name = FName(FString::Printf(TEXT("%s_%d"), *PooledObjectData[PoolIndex].ActorName, PoolIndex));
		SpawnParams.NameMode = FActorSpawnParameters::ESpawnActorNameMode::Requested;
		SpawnParams.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AlwaysSpawn;

		for (int32 ObjectIndex = 0; ObjectIndex < PooledObjectData[PoolIndex].PoolSize; ObjectIndex++)
		{
			AActor* SpawnedActor = GetWorld()->SpawnActor(PooledObjectData[PoolIndex].ActorTemplate,
			                                              &FVector::ZeroVector, &FRotator::ZeroRotator, SpawnParams);

			if (SpawnedActor)
			{
				SpawnedActor->SetActorLabel(SpawnedActor->GetName());

				UPooledObject* PoolComp = NewObject<UPooledObject>(SpawnedActor);
				PoolComp->RegisterComponent();
				SpawnedActor->AddInstanceComponent(PoolComp);

				PoolComp->Init();
				CurrentPool.PooledObjects.Add(PoolComp);

				SpawnedActor->SetActorHiddenInGame(true);
				SpawnedActor->SetActorEnableCollision(false);
				SpawnedActor->SetActorTickEnabled(false);
			}
		}
		Pools.Add(CurrentPool);
	}
}

AActor* UMyObjectPoolSubsystem::GetPooledActor(FString Name)
{
	int32 CurrentPoolIndex = -1;
	for (int32 i = 0; i < PooledObjectData.Num(); i++)
	{
		if (PooledObjectData[i].ActorName == Name)
		{
			CurrentPoolIndex = i;
			break;
		}
	}

	if (CurrentPoolIndex == -1 || Pools.Num() <= CurrentPoolIndex) return nullptr;

	int32 PooledObjectCount = Pools[CurrentPoolIndex].PooledObjects.Num();
	int32 FirstAvailableIndex = -1;

	for (int32 i = 0; i < PooledObjectCount; i++)
	{
		if (Pools[CurrentPoolIndex].PooledObjects[i] != nullptr)
		{
			if (!Pools[CurrentPoolIndex].PooledObjects[i]->bIsPoolActive)
			{
				FirstAvailableIndex = i;
				break;
			}
		}
		else
		{
			RegenItem(CurrentPoolIndex, i);
			FirstAvailableIndex = i;
			break;
		}
	}

	if (FirstAvailableIndex >= 0)
	{
		UPooledObject* PooledObject = Pools[CurrentPoolIndex].PooledObjects[FirstAvailableIndex];
		PooledObject->bIsPoolActive = true;

		OnPoolerCleanup.AddUniqueDynamic(PooledObject, &UPooledObject::RecycleSelf);
		
		AActor* Actor = PooledObject->GetOwner();
		Actor->SetActorHiddenInGame(false);
		Actor->SetActorEnableCollision(true);
		Actor->SetActorTickEnabled(true);

		return Actor;
	}

	if (!PooledObjectData[CurrentPoolIndex].bCanGrow) return nullptr;

	FActorSpawnParameters SpawnParams;
	SpawnParams.Name = FName(FString::Printf(TEXT("%s_Grow"), *PooledObjectData[CurrentPoolIndex].ActorName));
	SpawnParams.NameMode = FActorSpawnParameters::ESpawnActorNameMode::Requested;
	SpawnParams.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AlwaysSpawn;

	AActor* SpawnedActor = GetWorld()->SpawnActor(PooledObjectData[CurrentPoolIndex].ActorTemplate,
	                                              &FVector::ZeroVector, &FRotator::ZeroRotator, SpawnParams);

	if (SpawnedActor)
	{
		SpawnedActor->SetActorLabel(SpawnedActor->GetName());
		UPooledObject* PoolComp = NewObject<UPooledObject>(SpawnedActor);
		PoolComp->RegisterComponent();
		SpawnedActor->AddInstanceComponent(PoolComp);

		PoolComp->Init();
		Pools[CurrentPoolIndex].PooledObjects.Add(PoolComp);
		PoolComp->bIsPoolActive = true;

		OnPoolerCleanup.AddUniqueDynamic(PoolComp, &UPooledObject::RecycleSelf);

		return SpawnedActor;
	}

	return nullptr;
}

void UMyObjectPoolSubsystem::RecycleActor(AActor* PooledActor)
{
	if (!PooledActor) return;
	if (UPooledObject* PoolCompRef = Cast<UPooledObject>(PooledActor->GetComponentByClass(UPooledObject::StaticClass())))
	{
		RecyclePooledObject(PoolCompRef);
	}
}

void UMyObjectPoolSubsystem::RecyclePooledObject(class UPooledObject* PoolCompRef)
{
	if (!PoolCompRef) return;
	
	OnPoolerCleanup.RemoveDynamic(PoolCompRef, &UPooledObject::RecycleSelf);
	PoolCompRef->bIsPoolActive = false;

	AActor* Actor = PoolCompRef->GetOwner();
	if (Actor)
	{
		Actor->SetActorHiddenInGame(true);
		Actor->SetActorEnableCollision(false);
		Actor->SetActorTickEnabled(false);
	}
}

void UMyObjectPoolSubsystem::Broadcast_PoolerCleanup()
{
	OnPoolerCleanup.Broadcast();
}

void UMyObjectPoolSubsystem::RegenItem(int32 PoolIndex, int32 PositionIndex)
{
	FActorSpawnParameters SpawnParams;
	SpawnParams.Name = FName(FString::Printf(TEXT("%s_Regen"), *PooledObjectData[PoolIndex].ActorName));
	SpawnParams.NameMode = FActorSpawnParameters::ESpawnActorNameMode::Requested;
	SpawnParams.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AlwaysSpawn;

	AActor* SpawnedActor = GetWorld()->SpawnActor(PooledObjectData[PoolIndex].ActorTemplate,
	                                              &FVector::ZeroVector, &FRotator::ZeroRotator, SpawnParams);

	if (SpawnedActor)
	{
		SpawnedActor->SetActorLabel(SpawnedActor->GetName());
		UPooledObject* PoolComp = NewObject<UPooledObject>(SpawnedActor);
		PoolComp->RegisterComponent();
		SpawnedActor->AddInstanceComponent(PoolComp);

		PoolComp->Init();
		Pools[PoolIndex].PooledObjects.Insert(PoolComp, PositionIndex);

		SpawnedActor->SetActorHiddenInGame(true);
		SpawnedActor->SetActorEnableCollision(false);
		SpawnedActor->SetActorTickEnabled(false);
	}
}
