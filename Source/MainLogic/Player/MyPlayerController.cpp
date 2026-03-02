#include "MyPlayerController.h"

AMyPlayerController::AMyPlayerController()
{
  
}

bool AMyPlayerController::GetIsShowShop()
{
    if (!ShopController)
    {
        return false;
    }
    return ShopController->bIsShowShop;
}

void AMyPlayerController::BeginPlay()
{
    Initialize();
    BPInit();
}

void AMyPlayerController::BindeDelegate()
{
    if (InventoryController && ShopController)
    {
        ShopController->OnOpenShop.BindUObject(InventoryController, &UInventoryController::HandleOpenShop);
        ShopController->OnCloseShop.BindUObject(InventoryController, &UInventoryController::HandleCloseShop);
    }
}

int AMyPlayerController::GetMyGold()
{
    if(!InventoryController)
        return 0;
    return InventoryController->MyGold;
}


void AMyPlayerController::Initialize(UInventoryController* OldInventoryController)
{
    if (bIsInit)
        return;

    bIsInit = true;

    if (!InventoryController && InventoryControllerClass)
    {
        InventoryController = NewObject<UInventoryController>(this, InventoryControllerClass);
        InventoryController->RegisterComponent(); 
    }

    if (ShopControllerClass)
    {
        ShopController = NewObject<UShopController>(this, ShopControllerClass);
        ShopController->RegisterComponent(); 
    }

    BindeDelegate();

    if (InventoryController)
    {
        InventoryController->MyOwner = this;
        InventoryController->CopyInventory(OldInventoryController);
    }

    if (ShopController)
    {
        ShopController->MyOwner = this;
        ShopController->ShowShop();
        ShopController->CloseShop();
    }
}
