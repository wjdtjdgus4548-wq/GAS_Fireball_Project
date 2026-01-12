#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "EnemyHPWidget.generated.h"

class UProgressBar;
class UAbilitySystemComponent;
struct FOnAttributeChangeData;

UCLASS()
class FIREBALL_API UEnemyHPWidget : public UUserWidget
{
	GENERATED_BODY()

public:
	virtual void NativeConstruct() override;

	void BindASC(UAbilitySystemComponent* InASC);

protected:
	UPROPERTY(meta = (BindWidget))
	UProgressBar* HPBar;

	float MaxHealthCached = 100.f;

	void OnHealthChanged(const FOnAttributeChangeData& Data);
};
