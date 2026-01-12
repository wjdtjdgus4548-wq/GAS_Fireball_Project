#include "GC_Niagara_Burn.h"
#include "NiagaraFunctionLibrary.h"
#include "NiagaraSystem.h"
#include "GameFramework/Character.h"
#include "Components/SceneComponent.h"

UGC_Niagara_Burn::UGC_Niagara_Burn()
{
}

bool UGC_Niagara_Burn::OnActive_Implementation(AActor* Target, const FGameplayCueParameters& Parameters) const
{
    if (!BurnNiagara || !Target) return false;

    // 소켓이 없는 큐브라면 메시 대신 RootComponent에 붙이는 것이 가장 안전합니다.
    USceneComponent* AttachComp = Target->GetRootComponent();

    // 만약 메시 컴포넌트를 찾을 수 있다면 메시를 우선하되 소켓 이름은 비워둡니다(NAME_None).
    if (ACharacter* Char = Cast<ACharacter>(Target))
    {
        AttachComp = Char->GetMesh();
    }

    if (!AttachComp) return false;

    /**
     * NAME_None: 특정 본/소켓을 찾지 않고 컴포넌트의 중심(Pivot)에 붙입니다.
     * DefaultOffset: 큐브 발바닥이 아닌 중심에서 불꽃이 나오도록 위로 조금 올립니다.
     */
    UNiagaraFunctionLibrary::SpawnSystemAttached(
        BurnNiagara,
        AttachComp,
        NAME_None,               // 소켓 이름 (없으므로 빈 값)
        DefaultOffset,           // 위치 보정 (예: 큐브 중심 높이만큼 Z값 추가)
        FRotator::ZeroRotator,
        EAttachLocation::KeepRelativeOffset, // 오프셋 유지하며 부착
        true
    );

    return true;
}

bool UGC_Niagara_Burn::OnExecute_Implementation(AActor* Target, const FGameplayCueParameters& Parameters) const
{
    return OnActive_Implementation(Target, Parameters);
}