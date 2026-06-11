#pragma once

#include "CoreMinimal.h"
#include "GameFramework/PlayerController.h"
#include "MyPlayerController.generated.h"


UCLASS()
class MASTER_API AMyPlayerController : public APlayerController
{
	GENERATED_BODY()

public:
	AMyPlayerController();

	virtual void BeginPlay() override;


	// UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "UI")
	// TSubclassOf<UUserWidget> WidgetClass;
	// UPROPERTY(EditAnywhere, BlueprintReadWrite)
	// UUserWidget* WidgetClassInstance;
};
