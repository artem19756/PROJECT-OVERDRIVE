#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "OverdriveCityBlock.generated.h"

class USceneComponent;
class UStaticMesh;
class UHierarchicalInstancedStaticMeshComponent;

UENUM(BlueprintType)
enum class EOverdriveDistrictType : uint8
{
    Auto UMETA(DisplayName="Авто"),
    Downtown UMETA(DisplayName="Деловой центр"),
    Commercial UMETA(DisplayName="Торговый"),
    Residential UMETA(DisplayName="Жилой"),
    Park UMETA(DisplayName="Парк"),
    Industrial UMETA(DisplayName="Промышленный")
};

UCLASS()
class OVERDRIVE_API AOverdriveCityBlock : public AActor
{
    GENERATED_BODY()

public:
    AOverdriveCityBlock();

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="OVERDRIVE|City", meta=(ClampMin="1", ClampMax="8"))
    int32 BlockRadius = 2;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="OVERDRIVE|City", meta=(ClampMin="1200", ClampMax="5000"))
    float BlockSpacing = 1800.0f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="OVERDRIVE|City")
    int32 Seed = 19756;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="OVERDRIVE|City")
    EOverdriveDistrictType DistrictType = EOverdriveDistrictType::Auto;

protected:
    virtual void OnConstruction(const FTransform& Transform) override;

private:
    UPROPERTY()
    TObjectPtr<USceneComponent> SceneRoot;

    UPROPERTY()
    TObjectPtr<UStaticMesh> CubeMesh;

    UPROPERTY(Transient)
    TObjectPtr<UHierarchicalInstancedStaticMeshComponent> DetailInstances;

    void ClearGenerated();
    void AddCube(const FVector& Location, const FVector& Scale, const FRotator& Rotation, FName ComponentName);
    void AddDetail(const FVector& Location, const FVector& Scale, const FRotator& Rotation = FRotator::ZeroRotator);
    void AddTree(const FVector& Location, float Size, FRandomStream& Random);
    void BuildPark(int32 X, int32 Y, float Spacing, FRandomStream& Random);
    void BuildBuilding(int32 X, int32 Y, float Spacing, EOverdriveDistrictType Type, FRandomStream& Random);
};