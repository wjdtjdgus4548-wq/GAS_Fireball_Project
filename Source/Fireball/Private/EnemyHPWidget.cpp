#include "EnemyHPWidget.h"

#include "Components/ProgressBar.h"
#include "AbilitySystemComponent.h"
#include "EnemyAttributeSet.h"

void UEnemyHPWidget::NativeConstruct()
{
	Super::NativeConstruct();

	if (HPBar)
	{
		HPBar->SetPercent(1.f);
	}
}

void UEnemyHPWidget::BindASC(UAbilitySystemComponent* InASC)
{
	if (!InASC) return;

	const UEnemyAttributeSet* Attr = InASC->GetSet<UEnemyAttributeSet>();
	if (Attr)
	{
		MaxHealthCached = Attr->GetMaxHealth();
		if (HPBar)
		{
			HPBar->SetPercent(Attr->GetHealth() / MaxHealthCached);
		}
	}

	InASC->GetGameplayAttributeValueChangeDelegate(
		UEnemyAttributeSet::GetHealthAttribute()
	).AddUObject(this, &UEnemyHPWidget::OnHealthChanged);
}

void UEnemyHPWidget::OnHealthChanged(const FOnAttributeChangeData& Data)
{
	const float Cur = Data.NewValue;
	const float Percent = (MaxHealthCached > 0.f) ? (Cur / MaxHealthCached) : 0.f;

	if (HPBar)
	{
		HPBar->SetPercent(Percent);
	}
}