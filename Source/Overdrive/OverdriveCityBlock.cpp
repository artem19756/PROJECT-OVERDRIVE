#include "OverdriveCityBlock.h"
#include "Components/SceneComponent.h"
#include "Components/StaticMeshComponent.h"
#include "UObject/ConstructorHelpers.h"

AOverdriveCityBlock::AOverdriveCityBlock()
{
    PrimaryActorTick.bCanEverTick = false;
    SceneRoot = CreateDefaultSubobject<USceneComponent>(TEXT("SceneRoot"));
    SetRootComponent(SceneRoot);

    static ConstructorHelpers::FObjectFinder<UStaticMesh> CubeAsset(TEXT("/Engine/BasicShapes/Cube.Cube"));
    if (CubeAsset.Succeeded()) CubeMesh = CubeAsset.Object;
}

void AOverdriveCityBlock::ClearGenerated()
{
    TArray<UActorComponent*> Components;
    GetComponents(UStaticMeshComponent::StaticClass(), Components);
    for (UActorComponent* Component : Components)
    {
        if (Component && Component != SceneRoot)
        {
            Component->DestroyComponent();
        }
    }
}

void AOverdriveCityBlock::AddCube(const FVector& Location, const FVector& Scale, const FRotator& Rotation, FName ComponentName)
{
    if (!CubeMesh) return;
    UStaticMeshComponent* MeshComponent = NewObject<UStaticMeshComponent>(this, ComponentName);
    if (!MeshComponent) return;

    MeshComponent->SetStaticMesh(CubeMesh);
    MeshComponent->SetRelativeLocation(Location);
    MeshComponent->SetRelativeRotation(Rotation);
    MeshComponent->SetRelativeScale3D(Scale);
    MeshComponent->SetMobility(EComponentMobility::Static);
    MeshComponent->SetCollisionProfileName(TEXT("BlockAll"));
    AddInstanceComponent(MeshComponent);
    MeshComponent->SetupAttachment(SceneRoot);
    MeshComponent->RegisterComponent();
}

void AOverdriveCityBlock::OnConstruction(const FTransform& Transform)
{
    Super::OnConstruction(Transform);
    ClearGenerated();
    if (!CubeMesh) return;

    const int32 Radius = FMath::Clamp(BlockRadius, 1, 8);
    const float Spacing = FMath::Max(900.0f, BlockSpacing);
    const float RoadWidth = 240.0f;
    const float HalfRoad = RoadWidth * 0.5f;
    const int32 Count = Radius * 2 + 1;

    // A flat ground slab and a simple street grid.
    AddCube(FVector(0, 0, -55), FVector(Count * Spacing / 100.0f, Count * Spacing / 100.0f, 0.1f), FRotator::ZeroRotator, TEXT("CityGround"));
    for (int32 I = -Radius; I <= Radius; ++I)
    {
        const float Offset = I * Spacing;
        AddCube(FVector(0, Offset, -35), FVector(Count * Spacing / 100.0f, RoadWidth / 100.0f, 0.12f), FRotator::ZeroRotator, FName(*FString::Printf(TEXT("RoadX_%d"), I)));
        AddCube(FVector(Offset, 0, -34), FVector(RoadWidth / 100.0f, Count * Spacing / 100.0f, 0.12f), FRotator::ZeroRotator, FName(*FString::Printf(TEXT("RoadY_%d"), I)));
    }

    FRandomStream Random(Seed);
    for (int32 X = -Radius; X <= Radius; ++X)
    {
        for (int32 Y = -Radius; Y <= Radius; ++Y)
        {
            const float CenterX = X * Spacing + (Random.FRandRange(-0.12f, 0.12f) * Spacing);
            const float CenterY = Y * Spacing + (Random.FRandRange(-0.12f, 0.12f) * Spacing);
            const float FootprintX = Random.FRandRange(3.2f, 6.0f);
            const float FootprintY = Random.FRandRange(3.2f, 6.0f);
            const float Height = Random.FRandRange(7.0f, 34.0f);
            const float Z = Height * 50.0f - 50.0f;
            AddCube(FVector(CenterX, CenterY, Z),
                FVector(FootprintX, FootprintY, Height),
                FRotator(0, Random.FRandRange(-3.0f, 3.0f), 0),
                FName(*FString::Printf(TEXT("Building_%d_%d"), X, Y)));
        }
    }

    // Central open plaza.
    AddCube(FVector(0, 0, -20), FVector(4.0f, 4.0f, 0.18f), FRotator::ZeroRotator, TEXT("CentralPlaza"));
}