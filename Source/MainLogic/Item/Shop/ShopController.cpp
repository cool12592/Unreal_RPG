#include "ShopController.h"
#include "Runtime/UMG/Public/Blueprint/UserWidget.h"
#include "PlayerCharacter.h"
#include "MyPlayerController.h"
#include "ShopWidget.h"

UShopController::UShopController()
{
	PrimaryComponentTick.bCanEverTick = false;
}

void UShopController::BeginPlay()
{
	Super::BeginPlay();
}

void UShopController::ShowShop()
{
	if (bIsShowShop)
		return;

	if (!UiShopWidget)
	{
		if (!UiShopBPClass)
			return;

		if (UShopWidget* ShopWidget = CreateWidget<UShopWidget>(GetWorld(), UiShopBPClass))
		{
			ShopWidget->OnGetShopItemIDDelegate.BindUObject(this, &UShopController::GetShopItemID);
			ShopWidget->OnTryPurchaseItemDelegate.BindUObject(this, &UShopController::TryPurchaseItem);

			UiShopWidget = ShopWidget;
		}
	}


	if (UiShopWidget && UiShopWidget->IsInViewport() == false)
		UiShopWidget->AddToViewport();

	if (MyOwner)
	{
		MyOwner->bShowMouseCursor = true;
		MyOwner->SetInputMode(FInputModeGameAndUI());
	}

	bIsShowShop = true;

	OnOpenShop.ExecuteIfBound();
}

void UShopController::CloseShop()
{
	if (MyOwner)
	{
		MyOwner->bShowMouseCursor = false;
		MyOwner->SetInputMode(FInputModeGameOnly());
	}

	if (UiShopWidget)
	{
		UiShopWidget->RemoveFromParent();
		UiShopWidget->Destruct();
		UiShopWidget = nullptr;
	}

	bIsShowShop = false;
	OnCloseShop.ExecuteIfBound();
}

bool UShopController::TryPurchaseItem(int BuyCount, const FItem_Info& ItemInfo)
{
	if (!MyOwner)
		return false;

	bool bPurchaseResult = false;
	int cost = ItemInfo.ItemGold * BuyCount;
	if (cost <= MyOwner->GetMyGold())
	{
		if (MyOwner->InventoryController)
		{
			MyOwner->InventoryController->AddToInventory(ItemInfo.ItemType, BuyCount);
			MyOwner->InventoryController->ChangeMyGold(-cost);
			bPurchaseResult = true;
		}
	}

	return bPurchaseResult;
}

int32 UShopController::GetShopItemID(int32 Index)
{
	return ShopItemArray.IsValidIndex(Index) ? ShopItemArray[Index] : 0;
}
