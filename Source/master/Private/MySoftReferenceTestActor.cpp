// Fill out your copyright notice in the Description page of Project Settings.


#include "MySoftReferenceTestActor.h"

// Sets default values
AMySoftReferenceTestActor::AMySoftReferenceTestActor()
{
	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;
}

// Called when the game starts or when spawned
void AMySoftReferenceTestActor::BeginPlay()
{
	Super::BeginPlay();
}

// Called every frame
void AMySoftReferenceTestActor::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
}

void AMySoftReferenceTestActor::LoadWithSoftPtr()
{
	if (MySoftMesh.IsNull())
	{
		return;
	}
	UStaticMesh* FinalMesh = nullptr;

	if (MySoftMesh.IsValid())
	{
		FinalMesh = MySoftMesh.Get();
		GEngine->AddOnScreenDebugMessage(-1, 5.f, FColor::Red,
										 FString::Printf(TEXT("SoftPtr: %s"), *FinalMesh->GetName()));
	}
	else
	{
		FinalMesh = MySoftMesh.LoadSynchronous();
		GEngine->AddOnScreenDebugMessage(-1, 5.f, FColor::Blue,
										 FString::Printf(TEXT("Not in Memory, SoftPtr : %s"), *FinalMesh->GetName()));
	}
	
	if (FinalMesh)
	{
		GEngine->AddOnScreenDebugMessage(-1, 5.f, FColor::Green, FString::Printf(TEXT("Mesh Name: %s"), *FinalMesh->GetName()));
	}
}
