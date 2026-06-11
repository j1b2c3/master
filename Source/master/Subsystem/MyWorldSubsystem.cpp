#include "MyWorldSubsystem.h"
#include "TimeSubSystem.h"

bool UMyWorldSubsystem::ShouldCreateSubsystem(UObject* Outer) const
{
	UWorld* World = Cast<UWorld>(Outer);

	return (World && World->GetName().Contains(TEXT("StarterMap")));
}

void UMyWorldSubsystem::Initialize(FSubsystemCollectionBase& Collection)
{
	Super::Initialize(Collection);

	UTimeSubsystem* TimeSub = Collection.InitializeDependency<UTimeSubsystem>();
	if (TimeSub)
	{
		int32 CurrentTime = TimeSub->GetTime();

		UE_LOG(LogTemp, Warning, TEXT("Current Time: %d"), CurrentTime);
	}

	UE_LOG(LogTemp, Warning, TEXT("MyWorldSubsystem Initialized"));
}

void UMyWorldSubsystem::Deinitialize()
{
	Super::Deinitialize();

	UE_LOG(LogTemp, Warning, TEXT("MyWorldSubsystem Deinitialized"));
}
