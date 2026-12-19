#include "OverdriveCityBlock.h"
#include "Components/SceneComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Components/HierarchicalInstancedStaticMesh.h"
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
    DetailInstances = nullptr;\n    for (UActorComponent* Component : Components)
    {
        if (Component && Component != SceneRoot)
        {
            Component->DestroyComponent();
        }
    }
}

void AOverdriveCityBlock::AddDetail(const FVector& Location, const FVector& Scale, const FRotator& Rotation)
{
    if (!CubeMesh) return;
    if (!DetailInstances)
    {
        DetailInstances = NewObject<UHierarchicalInstancedStaticMeshComponent>(this, TEXT("CitySmallDetails"));
        DetailInstances->SetStaticMesh(CubeMesh);
        DetailInstances->SetMobility(EComponentMobility::Static);
        DetailInstances->SetCollisionEnabled(ECollisionEnabled::NoCollision);
        AddInstanceComponent(DetailInstances);
        DetailInstances->SetupAttachment(SceneRoot);
        DetailInstances->RegisterComponent();
    }
    DetailInstances->AddInstance(FTransform(Rotation, Location, Scale));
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

            // Street furniture around each block.
            const float MidX = (X + 0.5f) * Spacing;
            const float MidY = (Y + 0.5f) * Spacing;

            // Raised sidewalk strips run along all four sides of the block.
            AddDetail(FVector(MidX, Y * Spacing + 190, -27), FVector(Spacing / 200.0f, 0.75f, 0.07f));
            AddDetail(FVector(MidX, (Y + 1) * Spacing - 190, -27), FVector(Spacing / 200.0f, 0.75f, 0.07f));
            AddDetail(FVector(X * Spacing + 190, MidY, -27), FVector(0.75f, Spacing / 200.0f, 0.07f));
            AddDetail(FVector((X + 1) * Spacing - 190, MidY, -27), FVector(0.75f, Spacing / 200.0f, 0.07f));
            const FVector LampPoints[] = {
                FVector(X * Spacing + 300, Y * Spacing + 300, 0),
                FVector((X + 1) * Spacing - 300, Y * Spacing + 300, 0),
                FVector(X * Spacing + 300, (Y + 1) * Spacing - 300, 0),
                FVector((X + 1) * Spacing - 300, (Y + 1) * Spacing - 300, 0)
            };
            for (const FVector& P : LampPoints)
            {
                AddDetail(P + FVector(0, 0, 155), FVector(0.10f, 0.10f, 3.1f));
                AddDetail(P + FVector(38, 0, 315), FVector(0.48f, 0.12f, 0.08f));
            }

            // Public rubbish bins with lids.
            AddDetail(FVector(X * Spacing + 330, MidY - 260, 42), FVector(0.25f, 0.25f, 0.42f));
            AddDetail(FVector(X * Spacing + 330, MidY - 260, 86), FVector(0.27f, 0.27f, 0.035f));
            AddDetail(FVector(MidX + 260, Y * Spacing + 330, 42), FVector(0.25f, 0.25f, 0.42f));
            AddDetail(FVector(MidX + 260, Y * Spacing + 330, 86), FVector(0.27f, 0.27f, 0.035f));
            // Tied rubbish bags beside the public bins.
            AddDetail(FVector(X * Spacing + 520, MidY - 250, 22), FVector(0.22f, 0.20f, 0.22f),
                FRotator(0, Random.FRandRange(0.0f, 180.0f), 0));
            AddDetail(FVector(X * Spacing + 590, MidY - 180, 18), FVector(0.17f, 0.16f, 0.18f),
                FRotator(0, Random.FRandRange(0.0f, 180.0f), 0));

            // Small street bollards near pedestrian corners.
            AddDetail(FVector(X * Spacing + 190, Y * Spacing + 190, 38), FVector(0.07f, 0.07f, 0.38f));
            AddDetail(FVector((X + 1) * Spacing - 190, (Y + 1) * Spacing - 190, 38), FVector(0.07f, 0.07f, 0.38f));

            // Bench: seat and two supports.
            const FVector Bench = FVector(MidX - 260, MidY + 330, 0);
            AddDetail(Bench + FVector(0, 0, 42), FVector(0.85f, 0.22f, 0.07f));
            AddDetail(Bench + FVector(-65, 0, 20), FVector(0.07f, 0.20f, 0.20f));
            AddDetail(Bench + FVector(65, 0, 20), FVector(0.07f, 0.20f, 0.20f));

            // Roadside utility details: manhole cover and storm drain grate.
            AddDetail(FVector(MidX, Y * Spacing + 65, -26), FVector(0.34f, 0.34f, 0.025f));
            AddDetail(FVector(X * Spacing + 65, MidY, -26), FVector(0.08f, 0.42f, 0.025f));

            // Small litter instances: paper, wrappers, cans, packaging and inert cigarette butts.
            for (int32 LitterIndex = 0; LitterIndex < 24; ++LitterIndex)
            {
                const float Along = Random.FRandRange(360.0f, Spacing - 360.0f);
                const int32 SideChoice = Random.RandRange(0, 3);
                const float LX = (SideChoice < 2)
                    ? X * Spacing + Along
                    : ((SideChoice == 2) ? X * Spacing + 255.0f : (X + 1) * Spacing - 255.0f);
                const float LY = (SideChoice >= 2)
                    ? Y * Spacing + Along
                    : ((SideChoice == 0) ? Y * Spacing + 255.0f : (Y + 1) * Spacing - 255.0f);
                const float Kind = Random.FRandRange(0.0f, 1.0f);
                if (Kind < 0.42f)
                {
                    AddDetail(FVector(LX, LY, -18), FVector(Random.FRandRange(0.08f, 0.18f), Random.FRandRange(0.05f, 0.12f), 0.012f),
                        FRotator(0, Random.FRandRange(0.0f, 180.0f), 0));
                }
                else if (Kind < 0.68f)
                {
                    AddDetail(FVector(LX, LY, -12), FVector(0.045f, 0.045f, 0.10f),
                        FRotator(Random.FRandRange(-12.0f, 12.0f), Random.FRandRange(0.0f, 180.0f), 0));
                }
                else if (Kind < 0.84f)
                {
                    AddDetail(FVector(LX, LY, -18), FVector(0.045f, 0.012f, 0.008f),
                        FRotator(0, Random.FRandRange(0.0f, 180.0f), 0));
                }
                else
                {
                    AddDetail(FVector(LX, LY, -17), FVector(0.13f, 0.09f, 0.025f),
                        FRotator(0, Random.FRandRange(0.0f, 180.0f), 0));
                }
            }
        }
    }

    // Central open plaza.
    AddCube(FVector(0, 0, -20), FVector(4.0f, 4.0f, 0.18f), FRotator::ZeroRotator, TEXT("CentralPlaza"));
}