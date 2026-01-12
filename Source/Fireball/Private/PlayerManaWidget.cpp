#include "PlayerManaWidget.h"

#include "Components/ProgressBar.h"
#include "AbilitySystemComponent.h"
#include "PlayerAttributeSet.h"

void UPlayerManaWidget::NativeConstruct()
{
	Super::NativeConstruct();

	if (ManaBar)
	{
		ManaBar->SetPercent(1.f);
	}
}

void UPlayerManaWidget::BindASC(UAbilitySystemComponent* InASC)
{
	if (!InASC) return;

	MaxManaCached = 100.f;

	const UPlayerAttributeSet* Attr = InASC->GetSet<UPlayerAttributeSet>();
	if (Attr && ManaBar)
	{
		ManaBar->SetPercent(Attr->GetMana() / MaxManaCached);
	}

	InASC->GetGameplayAttributeValueChangeDelegate(
		UPlayerAttributeSet::GetManaAttribute()
	).AddUObject(this, &UPlayerManaWidget::OnManaChanged);
}

void UPlayerManaWidget::OnManaChanged(const FOnAttributeChangeData& Data)
{
	const float Cur = Data.NewValue;
	const float Percent = (MaxManaCached > 0.f) ? (Cur / MaxManaCached) : 0.f;

	if (ManaBar)
	{
		ManaBar->SetPercent(Percent);
	}
}
