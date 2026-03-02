#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "ItemBase.h"
#include "InventoryController.generated.h"


UCLASS( ClassGroup=(Custom), meta=(BlueprintSpawnableComponent), Blueprintable)
class NOTEBOOK_API UInventoryController : public UActorComponent
{
	GENERATED_BODY()
		
public:		
	UInventoryController();
	
	UFUNCTION(BlueprintCallable)
	void CopyInventory(const UInventoryController* other);
	void InitInventoryWidget();

	UFUNCTION(BlueprintCallable, Category = "MyUI")
	void ShowInventory();
	UFUNCTION(BlueprintCallable, Category = "MyUI")
	void CloseInventory();

	UFUNCTION(BlueprintCallable)
	void AddToInventory(ItemType itemType, int count);

	UFUNCTION(Server, Reliable, BlueprintCallable, Category = "MyUI")
	void UseItem(ItemType itemType);

	UFUNCTION(NetMulticast, Reliable)
	void UseItem_Multicast(ItemType itemType);

	UFUNCTION(BlueprintCallable)
	void ChangeMyGold(int addGold);

	void HandleOpenShop();
	void HandleCloseShop();

	int32 GetGold() { return MyGold; }

	UPROPERTY(BlueprintReadWrite)
	class UInventoryWidget* InventoryWidget;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	bool bIsShowInventory;

	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite)
	int32 MyGold;

	UPROPERTY(BlueprintReadWrite)
	class AMyPlayerController* MyOwner;
	
	UPROPERTY(BlueprintReadWrite)
	ItemType WearingWeapon;
	
	UPROPERTY(BlueprintReadWrite)
	class UInventorySlot* CurQuickSlotCandidate;

protected:
	virtual void BeginPlay() override;

	UPROPERTY(EditAnywhere)
	TSubclassOf<class UUserWidget> UiInventoryBPClass;

	UPROPERTY(EditAnywhere)
	UDataTable* ItemDataTable;
private:
	int32 GetItemIDFromType(ItemType ItemType);
	void RefreshInventorySlots();

	UPROPERTY(EditAnywhere)
	TMap<ItemType, int32>  InvenItemMap;
};
