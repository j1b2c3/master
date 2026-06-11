// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Subsystems/WorldSubsystem.h"
#include "TimeSubsystem.generated.h"

UCLASS()
class MASTER_API UTimeSubsystem : public UWorldSubsystem
{
	GENERATED_BODY()

public:
	int32 GetTime();
};
