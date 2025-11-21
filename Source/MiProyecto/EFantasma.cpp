// Archivo: EFantasma.cpp
#include "EFantasma.h"
#include "Components/CapsuleComponent.h"
#include "Components/SkeletalMeshComponent.h"
#include "Animation/AnimSequence.h" // <-- ¡IMPORTANTE incluir AnimSequence!

AEFantasma::AEFantasma()
{
    PrimaryActorTick.bCanEverTick = false;

    // --- 1. Buscamos el Skeletal Mesh (Tu ruta) ---
    static ConstructorHelpers::FObjectFinder<USkeletalMesh> SkeletalMeshFinder(TEXT("SkeletalMesh'/Game/Stylized_Death/Meshes/SK_Stylized_Death.SK_Stylized_Death'"));
    if (SkeletalMeshFinder.Succeeded())
    {
        SkeletalMeshAsset = SkeletalMeshFinder.Object;
    }
    else
    {
        UE_LOG(LogTemp, Error, TEXT("AEFantasma: No se pudo encontrar el Skeletal Mesh."));
    }

    // --- 2. Buscamos la Animacion (Tu ruta) ---
    // (Fijate que usamos FObjectFinder para UAnimSequence)
    static ConstructorHelpers::FObjectFinder<UAnimSequence> AnimFinder(TEXT("AnimSequence'/Game/Stylized_Death/Meshes/Animation/Anim_Stylized_Death_Attack_C.Anim_Stylized_Death_Attack_C'"));
    if (AnimFinder.Succeeded())
    {
        // Guardamos la animacion en nuestra variable
        AnimacionDelFantasma = AnimFinder.Object;
    }
    else
    {
        UE_LOG(LogTemp, Error, TEXT("AEFantasma: No se pudo encontrar la AnimSequence."));
    }

    // --- 3. Asignamos el Mesh al Componente ---
    // (ACharacter ya tiene un 'Mesh', solo tenemos que configurarlo)
    if (GetMesh())
    {
        GetMesh()->SetSkeletalMesh(SkeletalMeshAsset);

        // (Ajustes de posicion/rotacion)
        GetMesh()->SetRelativeLocation(FVector(0.0f, 0.0f, -90.0f));
        GetMesh()->SetRelativeRotation(FRotator(0.0f, -90.0f, 0.0f));
    }
}

void AEFantasma::BeginPlay()
{
    Super::BeginPlay();

    // --- 4. ¡AQUI ESTA EL CAMBIO! ---
    // En lugar de SetAnimClass, usamos PlayAnimation
    if (AnimacionDelFantasma)
    {
        // Le decimos al mesh que reproduzca esta animacion
        // 'true' significa que se repetira en bucle (loop)
        GetMesh()->PlayAnimation(AnimacionDelFantasma, true);
    }

    // (Tu timer para desaparecer sigue igual)
    GetWorld()->GetTimerManager().SetTimer(
        TimerHandle_Desaparecer,
        this,
        &AEFantasma::Desaparecer,
        10.0f,
        false
    );
}

void AEFantasma::Desaparecer()
{
    UE_LOG(LogTemp, Log, TEXT("Fantasma desapareciendo..."));
    Destroy();
}

void AEFantasma::Tick(float DeltaTime)
{
    Super::Tick(DeltaTime);
}