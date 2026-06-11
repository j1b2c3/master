#include "InventoryWidget.h"
#include "Components/TextBlock.h"

void UInventoryWidget::NativeConstruct()
{
	Super::NativeConstruct();

	// 데이터베이스
	ItemDatabase.Add(TEXT("나무 검"), {TEXT("평범한 검"), TEXT("무기 자격증")});
	ItemDatabase.Add(TEXT("포션"), {TEXT("평범한 포션"), TEXT("포션 자격증")});

	// 아이템 추가
	Inventory.Add(TEXT("나무 검"));
	Inventory.Add(TEXT("포션"));

	RefreshTitleDisplay();
}

void UInventoryWidget::SelectItem(FString ItemName)
{
	FString DisplayText = FString::Printf(TEXT("아이템 정보 \n"));
	UE_LOG(LogTemp, Warning, TEXT("아이템 선택"));
	if (FItemData* FoundData = ItemDatabase.Find(ItemName))
	{
		FString DisplayItemInfo = FString::Printf(TEXT("아이템 이름: %s\n설명: %s\n필요 칭호: %s"),
		                                          *ItemName, *FoundData->Description,
		                                          FoundData->RequiredTitle.IsEmpty()
			                                          ? TEXT("칭호 없음")
			                                          : *FoundData->RequiredTitle);
		DisplayText += DisplayItemInfo;
		InfoTextBlock->SetText(FText::FromString(DisplayText));
	}
}

void UInventoryWidget::UseItem(FString ItemName)
{
	FItemData* Data = ItemDatabase.Find(ItemName);
	if (!Data)
	{
		return;
	}

	if (Data->RequiredTitle.IsEmpty() || AcquiredTitles.Contains(Data->RequiredTitle))
	{
		UE_LOG(LogTemp, Warning, TEXT("아이템 사용"));
		InfoTextBlock->SetText(FText::FromString(FString::Printf(TEXT("아이템을 사용했습니다!"))));
	}
	else
	{
		UE_LOG(LogTemp, Warning, TEXT("칭호 필요"));
		InfoTextBlock->SetText(FText::FromString(FString::Printf(TEXT("오류: [%s] 칭호가 필요합니다!"), *Data->RequiredTitle)));
	}
}

void UInventoryWidget::AddNewTitle(FString NewTitle)
{
	AcquiredTitles.Add(NewTitle);
	RefreshTitleDisplay();
}

void UInventoryWidget::RefreshTitleDisplay()
{
	if (!TitleListBlock)
	{
		return;
	}

	FString TitleList = TEXT("보유 중인 칭호:\n");
	for (const FString& Title : AcquiredTitles)
	{
		TitleList += FString::Printf(TEXT("- %s\n"), *Title);
	}

	TitleListBlock->SetText(FText::FromString(TitleList));
}
