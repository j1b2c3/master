// Fill out your copyright notice in the Description page of Project Settings.


#include "TimeSubsystem.h"

int32 UTimeSubsystem::GetTime()
{
	UWorld* World = GetWorld();

	if (World)
	{
		float TotalSeconds = World->GetTimeSeconds();
		int32 Hours = FMath::FloorToInt(TotalSeconds / 60.f);

		return Hours % 24;
	}
	return 0;
}
