#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "InventoryWidget.generated.h"

USTRUCT(BlueprintType)
struct FItemData
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FString Description;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FString RequiredTitle;
};

UCLASS()
class MASTER_API UInventoryWidget : public UUserWidget
{
	GENERATED_BODY()

protected:
	// 가방:
	UPROPERTY(VisibleAnywhere, Category = "Inventory")
	TArray<FString> Inventory;

	// 아이템 db
	UPROPERTY(EditAnywhere, Category = "Inventory")
	TMap<FString, FItemData> ItemDatabase;

	// 칭호
	UPROPERTY(VisibleAnywhere, Category = "Inventory")
	TSet<FString> AcquiredTitles;

	// UI 
	UPROPERTY(meta = (BindWidget))
	class UTextBlock* InfoTextBlock;

	UPROPERTY(meta = (BindWidget))
	class UTextBlock* TitleListBlock;

public:
	// 아이템 클릭
	UFUNCTION(BlueprintCallable, Category = "Inventory")
	void SelectItem(FString ItemName);

	// 아이템 사용
	UFUNCTION(BlueprintCallable, Category = "Inventory")
	void UseItem(FString ItemName);

	// 칭호 획득
	UFUNCTION(BlueprintCallable, Category = "Inventory")
	void AddNewTitle(FString NewTitle);

	// UI 갱신
	virtual void NativeConstruct() override;
	void RefreshTitleDisplay();
};
