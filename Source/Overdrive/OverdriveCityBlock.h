#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "OverdriveCityBlock.generated.h"

class USceneComponent;
class UStaticMesh;
class UHierarchicalInstancedStaticMeshComponent;

UCLASS()
class OVERDRIVE_API AOverdriveCityBlock : public AActor
{
    GENERATED_BODY()

public:
    AOverdriveCityBlock();

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="OVERDRIVE|City", meta=(ClampMin="1", ClampMax="8"))
    int32 BlockRadius = 2;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="OVERDRIVE|City")
    float BlockSpacing = 1800.0f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="OVERDRIVE|City")
    int32 Seed = 19756;

protected:
    virtual void OnConstruction(const FTransform& Transform) override;

private:
    UPROPERTY()
    TObjectPtr<USceneComponent> SceneRoot;

    UPROPERTY()
    TObjectPtr<UStaticMesh> CubeMesh;

    void ClearGenerated();
    UPROPERTY(Transient)
    TObjectPtr<UHierarchicalInstancedStaticMeshComponent> DetailInstances;

    void AddCube(const FVector& Location, const FVector& Scale, const FRotator& Rotation, FName ComponentName);
    void AddDetail(const FVector& Location, const FVector& Scale, const FRotator& Rotation = FRotator::ZeroRotator);
};