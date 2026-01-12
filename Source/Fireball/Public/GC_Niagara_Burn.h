#pragma once

#include "CoreMinimal.h"
#include "GameplayCueNotify_Static.h"
#include "GC_Niagara_Burn.generated.h"

class UNiagaraSystem;

UCLASS()
class FIREBALL_API UGC_Niagara_Burn : public UGameplayCueNotify_Static
{
    GENERATED_BODY()

public:
    UGC_Niagara_Burn();

    UPROPERTY(EditDefaultsOnly, Category = "VFX")
    UNiagaraSystem* BurnNiagara;

    // 에디터에서 불꽃이 올라올 높이를 조절할 수 있게 변수 추가
    UPROPERTY(EditDefaultsOnly, Category = "VFX")
    FVector DefaultOffset = FVector(0.f, 0.f, 50.f);

    virtual bool OnActive_Implementation(AActor* Target, const FGameplayCueParameters& Parameters) const override;
    virtual bool OnExecute_Implementation(AActor* Target, const FGameplayCueParameters& Parameters) const override;
};