#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "ShopController.generated.h"

DECLARE_DELEGATE(FOnOpenShop);
DECLARE_DELEGATE(FOnCloseShop);

UCLASS( ClassGroup=(Custom), meta=(BlueprintSpawnableComponent), Blueprintable)
class NOTEBOOK_API UShopController : public UActorComponent
{
	GENERATED_BODY()

public:	
	UShopController();

	UFUNCTION(BlueprintCallable, Category = "MyUI")
	void ShowShop();
	UFUNCTION(BlueprintCallable, Category = "MyUI")
	void CloseShop();

	UFUNCTION(BlueprintCallable)
	bool TryPurchaseItem(int BuyCount, const FItem_Info& ItemInfo);

	int32 GetShopItemID(int32 Index);

	UPROPERTY()
	UUserWidget* UiShopWidget;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	bool bIsShowShop;

	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite)
	class AMyPlayerController* MyOwner;

	FOnOpenShop OnOpenShop;
	FOnCloseShop OnCloseShop;

protected:
	virtual void BeginPlay() override;	

	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category = "MyUI")
	TSubclassOf<class UUserWidget>UiShopBPClass;

private:
	UPROPERTY(EditAnywhere)
	TArray<int32> ShopItemArray;
};
