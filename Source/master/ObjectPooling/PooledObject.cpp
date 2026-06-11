#include "PooledObject.h"
#include "MyObjectPoolSubsystem.h"

UPooledObject::UPooledObject()
{
	PrimaryComponentTick.bCanEverTick = true;
}


void UPooledObject::Init()
{
	bIsPoolActive = false;
}

void UPooledObject::RecycleSelf()
{
	if (UWorld* World = GetWorld())
	{
		if (UMyObjectPoolSubsystem* PoolSubsystem = World->GetSubsystem<UMyObjectPoolSubsystem>())
		{
			PoolSubsystem->RecyclePooledObject(this);
		}
	}
}

void UPooledObject::OnComponentDestroyed(bool bDestroyingHierarchy)
{
	if (UWorld* World = GetWorld())
	{
		if (UMyObjectPoolSubsystem* PoolSubsystem = World->GetSubsystem<UMyObjectPoolSubsystem>())
		{
			PoolSubsystem->OnPoolerCleanup.RemoveDynamic(this, &UPooledObject::RecycleSelf);
		}
	}
	Super::OnComponentDestroyed(bDestroyingHierarchy);
}
