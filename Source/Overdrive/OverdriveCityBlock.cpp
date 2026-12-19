#include "OverdriveCityBlock.h"
#include "Components/SceneComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Components/HierarchicalInstancedStaticMesh.h"
#include "Materials/MaterialInterface.h"
#include "UObject/ConstructorHelpers.h"

AOverdriveCityBlock::AOverdriveCityBlock()
{
    PrimaryActorTick.bCanEverTick = false;
    SceneRoot = CreateDefaultSubobject<USceneComponent>(TEXT("SceneRoot"));
    SetRootComponent(SceneRoot);

    static ConstructorHelpers::FObjectFinder<UStaticMesh> CubeAsset(TEXT("/Engine/BasicShapes/Cube.Cube"));
    if (CubeAsset.Succeeded()) CubeMesh = CubeAsset.Object;
}

UMaterialInterface* AOverdriveCityBlock::GetDistrictMaterial(EOverdriveDistrictType Type) const
{
    switch (Type)
    {
        case EOverdriveDistrictType::Downtown: return DowntownMaterial;
        case EOverdriveDistrictType::Commercial: return CommercialMaterial;
        case EOverdriveDistrictType::Residential: return ResidentialMaterial;
        case EOverdriveDistrictType::Park: return ParkMaterial;
        case EOverdriveDistrictType::Industrial: return IndustrialMaterial;
        default: return ResidentialMaterial;
    }
}

void AOverdriveCityBlock::ClearGenerated()
{
    TArray<UActorComponent*> Components;
    GetComponents(UStaticMeshComponent::StaticClass(), Components);
    DetailInstances = nullptr;
    for (UActorComponent* Component : Components)
    {
        if (Component && Component != SceneRoot) Component->DestroyComponent();
    }
}

void AOverdriveCityBlock::AddDetail(const FVector& Location, const FVector& Scale, const FRotator& Rotation)
{
    if (!CubeMesh) return;
    if (!DetailInstances)
    {
        DetailInstances = NewObject<UHierarchicalInstancedStaticMeshComponent>(this, TEXT("CitySmallDetails"));
        DetailInstances->SetStaticMesh(CubeMesh);
        if (DetailMaterial) DetailInstances->SetMaterial(0, DetailMaterial);
        DetailInstances->SetMobility(EComponentMobility::Static);
        DetailInstances->SetCollisionEnabled(ECollisionEnabled::NoCollision);
        AddInstanceComponent(DetailInstances);
        DetailInstances->SetupAttachment(SceneRoot);
        DetailInstances->RegisterComponent();
    }
    DetailInstances->AddInstance(FTransform(Rotation, Location, Scale));
}

void AOverdriveCityBlock::AddCube(const FVector& Location, const FVector& Scale, const FRotator& Rotation, FName ComponentName, UMaterialInterface* Material)
{
    if (!CubeMesh) return;
    UStaticMeshComponent* MeshComponent = NewObject<UStaticMeshComponent>(this, ComponentName);
    if (!MeshComponent) return;
    MeshComponent->SetStaticMesh(CubeMesh);
    if (Material) MeshComponent->SetMaterial(0, Material);
    MeshComponent->SetRelativeLocation(Location);
    MeshComponent->SetRelativeRotation(Rotation);
    MeshComponent->SetRelativeScale3D(Scale);
    MeshComponent->SetMobility(EComponentMobility::Static);
    MeshComponent->SetCollisionProfileName(TEXT("BlockAll"));
    AddInstanceComponent(MeshComponent);
    MeshComponent->SetupAttachment(SceneRoot);
    MeshComponent->RegisterComponent();
}

void AOverdriveCityBlock::AddTree(const FVector& Location, float Size, FRandomStream& Random)
{
    const float Trunk = Size * 0.11f;
    AddDetail(Location + FVector(0, 0, Size * 0.72f), FVector(Trunk, Trunk, Size * 0.72f));
    // Layered canopy gives the greybox a readable tree silhouette.
    AddDetail(Location + FVector(0, 0, Size * 1.55f), FVector(Size * 0.48f, Size * 0.48f, Size * 0.48f),
        FRotator(0, Random.FRandRange(0, 45), 0));
    AddDetail(Location + FVector(Size * 0.20f, -Size * 0.12f, Size * 1.82f),
        FVector(Size * 0.30f, Size * 0.31f, Size * 0.30f));
}

void AOverdriveCityBlock::BuildPark(int32 X, int32 Y, float Spacing, FRandomStream& Random)
{
    const float CX = (X + 0.5f) * Spacing;
    const float CY = (Y + 0.5f) * Spacing;
    const float Inner = Spacing * 0.31f;
    AddCube(FVector(CX, CY, -18), FVector(Inner / 50.0f, Inner / 50.0f, 0.08f), FRotator::ZeroRotator,
        FName(*FString::Printf(TEXT("ParkGreen_%d_%d"), X, Y)), ParkMaterial);

    // Crossing paths and a small central paved feature.
    AddDetail(FVector(CX, CY, -7), FVector(Inner * 1.7f / 50.0f, 0.55f, 0.035f));
    AddDetail(FVector(CX, CY, -6), FVector(0.55f, Inner * 1.7f / 50.0f, 0.035f));
    AddDetail(FVector(CX, CY, 8), FVector(1.25f, 1.25f, 0.12f));

    for (int32 I = 0; I < 12; ++I)
    {
        const float Angle = I * 30.0f;
        const float Radius = Random.FRandRange(Inner * 0.55f, Inner * 0.88f);
        const FVector P(CX + FMath::Cos(FMath::DegreesToRadians(Angle)) * Radius,
                        CY + FMath::Sin(FMath::DegreesToRadians(Angle)) * Radius, 0);
        AddTree(P, Random.FRandRange(3.2f, 4.4f), Random);
    }

    // Benches, bins and low perimeter bollards.
    for (int32 I = -1; I <= 1; ++I)
    {
        const float Offset = I * Inner * 0.55f;
        AddDetail(FVector(CX + Offset, CY + Inner * 0.25f, 42), FVector(0.85f, 0.20f, 0.07f));
        AddDetail(FVector(CX + Offset, CY + Inner * 0.25f, 20), FVector(0.07f, 0.18f, 0.20f));
        AddDetail(FVector(CX + Offset, CY + Inner * 0.25f + 30, 20), FVector(0.07f, 0.18f, 0.20f));
    }
    AddDetail(FVector(CX - Inner * 0.72f, CY - Inner * 0.65f, 42), FVector(0.24f, 0.24f, 0.42f));
    AddDetail(FVector(CX - Inner * 0.72f, CY - Inner * 0.65f, 86), FVector(0.26f, 0.26f, 0.035f));
}

void AOverdriveCityBlock::BuildBuilding(int32 X, int32 Y, float Spacing, EOverdriveDistrictType Type, FRandomStream& Random)
{
    const float CX = (X + 0.5f) * Spacing + Random.FRandRange(-Spacing * 0.055f, Spacing * 0.055f);
    const float CY = (Y + 0.5f) * Spacing + Random.FRandRange(-Spacing * 0.055f, Spacing * 0.055f);
    // Cube scale is a multiplier (100 units per scale step), not a size in centimetres.
    // Keep building footprints in a realistic range so they fit inside a city block.
    const float FootX = Random.FRandRange(9.0f, 16.0f);
    const float FootY = Random.FRandRange(8.0f, 14.0f);

    float Floors = 3.0f;
    switch (Type)
    {
        case EOverdriveDistrictType::Downtown: Floors = Random.FRandRange(20.0f, 42.0f); break;
        case EOverdriveDistrictType::Commercial: Floors = Random.FRandRange(2.0f, 7.0f); break;
        case EOverdriveDistrictType::Industrial: Floors = Random.FRandRange(1.0f, 3.0f); break;
        default: Floors = Random.FRandRange(3.0f, 12.0f); break;
    }
    const float Height = Floors * 145.0f;
    const FRotator Facing(0, Random.FRandRange(-4.0f, 4.0f), 0);

    // Podium + main volume + rooftop equipment make silhouettes less repetitive.
    AddCube(FVector(CX, CY, 8), FVector(FootX * 1.10f, FootY * 1.10f, 0.18f), Facing,
        FName(*FString::Printf(TEXT("Podium_%d_%d"), X, Y)), GetDistrictMaterial(Type));
    AddCube(FVector(CX, CY, Height * 0.5f), FVector(FootX, FootY, Height / 100.0f), Facing,
        FName(*FString::Printf(TEXT("Building_%d_%d"), X, Y)), GetDistrictMaterial(Type));

    const float FrontY = CY - FootY * 50.0f - 18.0f;

    // Repeated recessed-looking window panels break up the large facade surfaces.
    // Limit rows on very tall towers to keep editor construction and mobile rendering reasonable.
    const int32 WindowRows = FMath::Clamp(FMath::FloorToInt(Floors), 2, 30);
    for (int32 Row = 0; Row < WindowRows; ++Row)
    {
        for (int32 Column = -2; Column <= 2; ++Column)
        {
            const float WindowX = CX + Column * FootX * 17.0f;
            const float WindowZ = 92.0f + Row * 145.0f;
            AddDetail(FVector(WindowX, FrontY - 5.0f, WindowZ),
                FVector(0.52f, 0.045f, 0.40f), Facing);
        }
    }

    if (Type == EOverdriveDistrictType::Commercial)
    {
        // Deep shopfront band, awnings and repeated display windows.
        AddDetail(FVector(CX, FrontY, 165), FVector(FootX * 0.92f, 0.10f, 0.34f), Facing);
        for (int32 W = -2; W <= 2; ++W)
        {
            AddDetail(FVector(CX + W * FootX * 17.0f, FrontY - 12, 95),
                FVector(0.22f, 0.035f, 0.40f), Facing);
        }
        AddDetail(FVector(CX, FrontY - 22, 225), FVector(FootX * 0.95f, 0.28f, 0.045f), Facing);

        // Individual shop signboards, door frames and narrow display-window mullions.
        // The shared detail material can be replaced with a dedicated accent material in the editor.
        for (int32 Shop = -2; Shop <= 2; ++Shop)
        {
            const float ShopX = CX + Shop * FootX * 17.0f;
            AddDetail(FVector(ShopX, FrontY - 20, 265), FVector(0.30f, 0.055f, 0.16f), Facing);
            AddDetail(FVector(ShopX - FootX * 7.0f, FrontY - 16, 105),
                FVector(0.035f, 0.055f, 0.52f), Facing);
            AddDetail(FVector(ShopX + FootX * 7.0f, FrontY - 16, 105),
                FVector(0.035f, 0.055f, 0.52f), Facing);
        }
        // A projecting corner sign and canopy supports make the street frontage readable.
        AddDetail(FVector(CX + FootX * 48.0f, FrontY - 30, 250),
            FVector(0.06f, 0.34f, 0.34f), Facing);
        AddDetail(FVector(CX - FootX * 48.0f, FrontY - 30, 250),
            FVector(0.06f, 0.34f, 0.34f), Facing);
    }
    else if (Type == EOverdriveDistrictType::Downtown)
    {
        // Vertical corner fins and a crown accent.
        for (int32 Side = -1; Side <= 1; Side += 2)
        {
            AddDetail(FVector(CX + Side * FootX * 46.0f, FrontY, Height * 0.50f),
                FVector(0.10f, 0.12f, Height / 205.0f), Facing);
        }
        AddDetail(FVector(CX, CY, Height + 28), FVector(FootX * 0.55f, FootY * 0.55f, 0.28f), Facing);
    }
    else if (Type == EOverdriveDistrictType::Industrial)
    {
        // Warehouse roof vents and loading-bay frames.
        for (int32 V = -1; V <= 1; ++V)
            AddDetail(FVector(CX + V * 115.0f, CY, Height + 24), FVector(0.42f, 0.35f, 0.22f));
        AddDetail(FVector(CX, FrontY, 105), FVector(0.62f, 0.08f, 0.48f), Facing);
    }
    else
    {
        // Residential balconies and a modest rooftop stairwell.
        for (int32 Floor = 1; Floor < FMath::Min(8, (int32)Floors); ++Floor)
        {
            AddDetail(FVector(CX, FrontY - 18, Floor * 145.0f + 65), FVector(FootX * 0.78f, 0.18f, 0.045f), Facing);
        }
        AddDetail(FVector(CX, CY, Height + 22), FVector(FootX * 0.25f, FootY * 0.25f, 0.20f));

        // Rooftop service core, water tanks and parapet accents.
        AddDetail(FVector(CX, CY, Height + 62), FVector(FootX * 0.16f, FootY * 0.16f, 0.18f));
        for (int32 Tank = -1; Tank <= 1; ++Tank)
        {
            AddDetail(FVector(CX + Tank * FootX * 18.0f, CY + FootY * 18.0f, Height + 58),
                FVector(0.34f, 0.34f, 0.52f));
            AddDetail(FVector(CX + Tank * FootX * 18.0f, CY + FootY * 18.0f, Height + 112),
                FVector(0.38f, 0.38f, 0.055f));
        }
        // Short balcony dividers create a less uniform residential rhythm.
        for (int32 Floor = 1; Floor < FMath::Min(7, (int32)Floors); ++Floor)
        {
            for (int32 Bay = -1; Bay <= 1; ++Bay)
            {
                AddDetail(FVector(CX + Bay * FootX * 29.0f, FrontY - 30, Floor * 145.0f + 92),
                    FVector(0.035f, 0.045f, 0.24f), Facing);
            }
        }
    }

    // A few street trees around non-industrial blocks.
    if (Type != EOverdriveDistrictType::Industrial)
    {
        AddTree(FVector(X * Spacing + 330, Y * Spacing + 390, 0), 3.2f, Random);
        AddTree(FVector((X + 1) * Spacing - 330, (Y + 1) * Spacing - 390, 0), 3.0f, Random);
    }
}

void AOverdriveCityBlock::OnConstruction(const FTransform& Transform)
{
    Super::OnConstruction(Transform);
    ClearGenerated();
    if (!CubeMesh) return;

    const int32 Radius = FMath::Clamp(BlockRadius, 1, 8);
    const float Spacing = FMath::Clamp(BlockSpacing, 1200.0f, 5000.0f);
    const float RoadWidth = 280.0f;
    const int32 Count = Radius * 2 + 1;
    const float CityExtent = Count * Spacing;

    AddCube(FVector(0, 0, -58), FVector(CityExtent / 100.0f, CityExtent / 100.0f, 0.10f),
        FRotator::ZeroRotator, TEXT("CityGround"), GroundMaterial);

    // Broad roads, sidewalks and simple dashed lane markings.
    for (int32 I = -Radius; I <= Radius; ++I)
    {
        const float Offset = I * Spacing;
        AddCube(FVector(0, Offset, -35), FVector(CityExtent / 100.0f, RoadWidth / 100.0f, 0.12f),
            FRotator::ZeroRotator, FName(*FString::Printf(TEXT("RoadX_%d"), I)), RoadMaterial);
        AddCube(FVector(Offset, 0, -34), FVector(RoadWidth / 100.0f, CityExtent / 100.0f, 0.12f),
            FRotator::ZeroRotator, FName(*FString::Printf(TEXT("RoadY_%d"), I)), RoadMaterial);

        for (float D = -CityExtent * 0.5f + 300.0f; D < CityExtent * 0.5f; D += 520.0f)
        {
            AddDetail(FVector(D, Offset, -27), FVector(1.35f, 0.045f, 0.012f));
            AddDetail(FVector(Offset, D, -26), FVector(0.045f, 1.35f, 0.012f));
        }
    }

    // Four zebra crossings and compact traffic signals at every road junction.
    // Repeated props are stored in the shared HISM component to keep component count low.
    for (int32 IX = -Radius; IX <= Radius; ++IX)
    {
        for (int32 IY = -Radius; IY <= Radius; ++IY)
        {
            const float CrossX = IX * Spacing;
            const float CrossY = IY * Spacing;
            for (int32 Side = -1; Side <= 1; Side += 2)
            {
                const float AlongX = CrossX + Side * 205.0f;
                const float AlongY = CrossY + Side * 205.0f;
                for (int32 Stripe = -3; Stripe <= 3; ++Stripe)
                {
                    const float Across = Stripe * 36.0f;
                    // Crossings across the east/west road.
                    AddDetail(FVector(AlongX + Across, CrossY, -19.5f), FVector(0.12f, 1.15f, 0.018f));
                    // Crossings across the north/south road.
                    AddDetail(FVector(CrossX, AlongY + Across, -19.5f), FVector(1.15f, 0.12f, 0.018f));
                }

                // Signal poles sit just outside the carriageway at each corner.
                for (int32 Corner = -1; Corner <= 1; Corner += 2)
                {
                    const FVector PoleBase(CrossX + Side * 235.0f, CrossY + Corner * 235.0f, 0.0f);
                    AddDetail(PoleBase + FVector(0, 0, 155), FVector(0.075f, 0.075f, 3.1f));
                    AddDetail(PoleBase + FVector(0, 0, 315), FVector(0.18f, 0.14f, 0.38f));
                    AddDetail(PoleBase + FVector(0, 0, 360), FVector(0.12f, 0.12f, 0.08f));
                    // Two slim street-name blades mounted below the signal head.
                    AddDetail(PoleBase + FVector(0, -42, 255), FVector(0.06f, 0.48f, 0.12f));
                    AddDetail(PoleBase + FVector(42, 0, 235), FVector(0.48f, 0.06f, 0.12f));
                }
            }
        }
    }

    FRandomStream Random(Seed);
    for (int32 X = -Radius; X <= Radius; ++X)
    {
        for (int32 Y = -Radius; Y <= Radius; ++Y)
        {
            FRandomStream CellRandom(Seed + (X + 31) * 73856093 + (Y + 47) * 19349663);
            EOverdriveDistrictType Type = DistrictType;
            if (Type == EOverdriveDistrictType::Auto)
            {
                if (X == 0 && Y == 0) Type = EOverdriveDistrictType::Downtown;
                else if (CellRandom.FRand() < 0.14f) Type = EOverdriveDistrictType::Park;
                else if (FMath::Abs(X) + FMath::Abs(Y) <= 2 && CellRandom.FRand() < 0.58f)
                    Type = EOverdriveDistrictType::Commercial;
                else if (CellRandom.FRand() < 0.12f) Type = EOverdriveDistrictType::Industrial;
                else Type = EOverdriveDistrictType::Residential;
            }

            const float MidX = (X + 0.5f) * Spacing;
            const float MidY = (Y + 0.5f) * Spacing;

            // Continuous sidewalks around every block.
            AddDetail(FVector(MidX, Y * Spacing + 190, -27), FVector(Spacing / 200.0f, 0.78f, 0.07f));
            AddDetail(FVector(MidX, (Y + 1) * Spacing - 190, -27), FVector(Spacing / 200.0f, 0.78f, 0.07f));
            AddDetail(FVector(X * Spacing + 190, MidY, -27), FVector(0.78f, Spacing / 200.0f, 0.07f));
            AddDetail(FVector((X + 1) * Spacing - 190, MidY, -27), FVector(0.78f, Spacing / 200.0f, 0.07f));

            const FVector Lamps[] = {
                FVector(X * Spacing + 300, Y * Spacing + 300, 0),
                FVector((X + 1) * Spacing - 300, Y * Spacing + 300, 0),
                FVector(X * Spacing + 300, (Y + 1) * Spacing - 300, 0),
                FVector((X + 1) * Spacing - 300, (Y + 1) * Spacing - 300, 0)
            };
            for (const FVector& P : Lamps)
            {
                AddDetail(P + FVector(0, 0, 155), FVector(0.10f, 0.10f, 3.1f));
                AddDetail(P + FVector(38, 0, 315), FVector(0.48f, 0.12f, 0.08f));
            }

            // Compact bus shelters along selected block edges.
            if (Type != EOverdriveDistrictType::Park && CellRandom.FRand() < 0.38f)
            {
                const FVector Stop(X * Spacing + 285.0f, MidY, 0.0f);
                AddDetail(Stop + FVector(0, 0, 118), FVector(0.055f, 1.65f, 1.18f));
                AddDetail(Stop + FVector(0, 0, 238), FVector(0.10f, 1.78f, 0.08f));
                AddDetail(Stop + FVector(0, 0, 92), FVector(0.07f, 1.60f, 0.07f));
                AddDetail(Stop + FVector(0, -145, 105), FVector(0.06f, 0.06f, 1.05f));
                AddDetail(Stop + FVector(0, 145, 105), FVector(0.06f, 0.06f, 1.05f));
                AddDetail(Stop + FVector(58, 0, 48), FVector(0.55f, 1.10f, 0.07f));
                AddDetail(Stop + FVector(85, -205, 155), FVector(0.08f, 0.08f, 1.55f));
                AddDetail(Stop + FVector(85, -205, 315), FVector(0.32f, 0.08f, 0.32f));
            }

            // Bins, bags, benches, bollards and utility covers.
            AddDetail(FVector(X * Spacing + 330, MidY - 260, 42), FVector(0.25f, 0.25f, 0.42f));
            AddDetail(FVector(X * Spacing + 330, MidY - 260, 86), FVector(0.27f, 0.27f, 0.035f));
            AddDetail(FVector(X * Spacing + 520, MidY - 250, 22), FVector(0.22f, 0.20f, 0.22f));
            AddDetail(FVector(X * Spacing + 590, MidY - 180, 18), FVector(0.17f, 0.16f, 0.18f));
            const FVector Bench(MidX - 260, MidY + 330, 0);
            AddDetail(Bench + FVector(0, 0, 42), FVector(0.85f, 0.22f, 0.07f));
            AddDetail(Bench + FVector(-65, 0, 20), FVector(0.07f, 0.20f, 0.20f));
            AddDetail(Bench + FVector(65, 0, 20), FVector(0.07f, 0.20f, 0.20f));
            AddDetail(FVector(MidX, Y * Spacing + 65, -26), FVector(0.34f, 0.34f, 0.025f));
            AddDetail(FVector(X * Spacing + 65, MidY, -26), FVector(0.08f, 0.42f, 0.025f));

            // Litter stays close to the pedestrian edge and is deterministic per seed.
            for (int32 L = 0; L < 18; ++L)
            {
                const float Along = CellRandom.FRandRange(360.0f, Spacing - 360.0f);
                const int32 Side = CellRandom.RandRange(0, 3);
                const float LX = Side < 2 ? X * Spacing + Along :
                    (Side == 2 ? X * Spacing + 255.0f : (X + 1) * Spacing - 255.0f);
                const float LY = Side >= 2 ? Y * Spacing + Along :
                    (Side == 0 ? Y * Spacing + 255.0f : (Y + 1) * Spacing - 255.0f);
                AddDetail(FVector(LX, LY, -17), FVector(CellRandom.FRandRange(0.06f, 0.16f),
                    CellRandom.FRandRange(0.035f, 0.10f), 0.012f),
                    FRotator(0, CellRandom.FRandRange(0, 180), 0));
            }

            if (Type == EOverdriveDistrictType::Park) BuildPark(X, Y, Spacing, CellRandom);
            else BuildBuilding(X, Y, Spacing, Type, CellRandom);

            // Commercial blocks receive a compact surface car park and marked bays.
            if (Type == EOverdriveDistrictType::Commercial)
            {
                const float PX = X * Spacing + Spacing * 0.77f;
                const float PY = Y * Spacing + Spacing * 0.72f;
                AddCube(FVector(PX, PY, -18), FVector(Spacing * 0.0013f, Spacing * 0.0012f, 0.05f),
                    FRotator::ZeroRotator, FName(*FString::Printf(TEXT("Parking_%d_%d"), X, Y)), RoadMaterial);
                for (int32 Bay = 0; Bay < 5; ++Bay)
                    AddDetail(FVector(PX - 180 + Bay * 90, PY, -9), FVector(0.012f, 1.15f, 0.012f));

                // A few commercial lots become compact fuel stations instead of ordinary parking.
                if (CellRandom.FRand() < 0.28f)
                {
                    AddDetail(FVector(PX, PY, 335), FVector(5.2f, 3.6f, 0.16f));
                    AddDetail(FVector(PX, PY, 305), FVector(5.0f, 3.4f, 0.08f));
                    for (int32 SupportX = -1; SupportX <= 1; SupportX += 2)
                    {
                        for (int32 SupportY = -1; SupportY <= 1; SupportY += 2)
                        {
                            AddDetail(FVector(PX + SupportX * 420.0f, PY + SupportY * 270.0f, 165),
                                FVector(0.10f, 0.10f, 1.65f));
                        }
                    }
                    for (int32 Pump = -1; Pump <= 1; ++Pump)
                    {
                        const FVector PumpBase(PX + Pump * 250.0f, PY - 35.0f, 0.0f);
                        AddDetail(PumpBase + FVector(0, 0, 22), FVector(0.72f, 0.34f, 0.22f));
                        AddDetail(PumpBase + FVector(0, 0, 92), FVector(0.34f, 0.24f, 0.55f));
                        AddDetail(PumpBase + FVector(0, -18, 152), FVector(0.24f, 0.08f, 0.10f));
                    }
                    AddDetail(FVector(PX + 520.0f, PY - 260.0f, 215), FVector(0.08f, 0.08f, 2.15f));
                    AddDetail(FVector(PX + 520.0f, PY - 260.0f, 430), FVector(0.65f, 0.12f, 0.48f));
                }
            }
        }
    }

    // Landmark plaza at the heart of San Verona.
    AddCube(FVector(0, 0, -18), FVector(4.6f, 4.6f, 0.16f), FRotator::ZeroRotator, TEXT("CentralPlaza"), ParkMaterial);
    // Tiered fountain and seating turn the central landmark into a small civic square.
    AddDetail(FVector(0, 0, 12), FVector(1.35f, 1.35f, 0.22f));
    AddDetail(FVector(0, 0, 38), FVector(2.15f, 2.15f, 0.10f));
    AddDetail(FVector(0, 0, 66), FVector(1.25f, 1.25f, 0.18f));
    AddDetail(FVector(0, 0, 100), FVector(0.48f, 0.48f, 0.28f));
    for (int32 Seat = 0; Seat < 4; ++Seat)
    {
        const float A = Seat * 90.0f;
        const FVector SeatPos(FMath::Cos(FMath::DegreesToRadians(A)) * 650.0f,
                              FMath::Sin(FMath::DegreesToRadians(A)) * 650.0f, 0.0f);
        AddDetail(SeatPos + FVector(0, 0, 42), FVector(1.10f, 0.22f, 0.07f));
        AddDetail(SeatPos + FVector(-72, 0, 20), FVector(0.08f, 0.20f, 0.20f));
        AddDetail(SeatPos + FVector(72, 0, 20), FVector(0.08f, 0.20f, 0.20f));
    }
    for (int32 I = 0; I < 8; ++I)
    {
        const float A = I * 45.0f;
        AddDetail(FVector(FMath::Cos(FMath::DegreesToRadians(A)) * 560.0f,
                          FMath::Sin(FMath::DegreesToRadians(A)) * 560.0f, 40),
                  FVector(0.08f, 0.08f, 0.40f));
    }
}