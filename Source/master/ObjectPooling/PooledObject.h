// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "PooledObject.generated.h"


UCLASS(ClassGroup=(Custom), meta=(BlueprintSpawnableComponent))
class MASTER_API UPooledObject : public UActorComponent
{
	GENERATED_BODY()

public:
	UPooledObject();
	void Init();

	UFUNCTION(BlueprintCallable)
	void RecycleSelf();

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly)
	bool bIsPoolActive;

private:
	virtual void OnComponentDestroyed(bool bDestroyingHierarchy) override;
};
