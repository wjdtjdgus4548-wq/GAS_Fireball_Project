#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "PlayerManaWidget.generated.h"

class UProgressBar;
class UAbilitySystemComponent;
struct FOnAttributeChangeData;

UCLASS()
class FIREBALL_API UPlayerManaWidget : public UUserWidget
{
	GENERATED_BODY()

public:
	virtual void NativeConstruct() override;

	void BindASC(UAbilitySystemComponent* InASC);

protected:
	UPROPERTY(meta = (BindWidget))
	UProgressBar* ManaBar;

	float MaxManaCached = 100.f;

	void OnManaChanged(const FOnAttributeChangeData& Data);
};
