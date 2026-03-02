#pragma once

#include "CoreMinimal.h"
#include "GameFramework/PlayerController.h"
#include "InventoryController.h"
#include "ShopController.h"
#include "MyPlayerController.generated.h"

UCLASS()
class NOTEBOOK_API AMyPlayerController : public APlayerController
{
	GENERATED_BODY()
		AMyPlayerController();

public:
	class APlayerCharacter* Myplayer;

	bool GetIsShowShop();

	UFUNCTION(BlueprintCallable)
	void BindeDelegate();

	UFUNCTION(BlueprintCallable)
	int GetMyGold();

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly)
	class UShopController* ShopController;

	UPROPERTY(VisibleAnywhere, BlueprintReadWrite)
	class UInventoryController* InventoryController;

protected:
	virtual void BeginPlay() override;

	UPROPERTY(EditDefaultsOnly, Category = "Inventory")
	TSubclassOf<class UInventoryController> InventoryControllerClass;

	UPROPERTY(EditDefaultsOnly, Category = "Shop")
	TSubclassOf<class UShopController> ShopControllerClass;

	UFUNCTION(BlueprintCallable)
	void Initialize(UInventoryController* OldInventoryController = nullptr);
	UFUNCTION(BlueprintImplementableEvent)
	void BPInit();
private:
	bool bIsInit = false;
};
