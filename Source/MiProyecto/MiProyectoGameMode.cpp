// Archivo: MiProyectoGameMode.cpp

#include "MiProyectoGameMode.h"
#include "MiProyectoCharacter.h"
#include "UObject/ConstructorHelpers.h"
#include "RelojDelMundo.h"
#include "SpawnerFantasma.h"

AMiProyectoGameMode::AMiProyectoGameMode()
{
	// (Tu codigo de 'static ConstructorHelpers' esta bien)
	static ConstructorHelpers::FClassFinder<APawn> PlayerPawnBPClass(TEXT("/Game/ThirdPersonCPP/Blueprints/ThirdPersonCharacter"));
	if (PlayerPawnBPClass.Class != NULL)
	{
		DefaultPawnClass = PlayerPawnBPClass.Class;
	}
}

void AMiProyectoGameMode::BeginPlay()
{
	Super::BeginPlay();

	UWorld* Mundo = GetWorld();
	if (Mundo)
	{
		// 1. Creamos el Reloj (Sujeto) y GUARDAMOS el puntero
		ARelojDelMundo* ElReloj = Mundo->SpawnActor<ARelojDelMundo>(ARelojDelMundo::StaticClass(), FVector(0, 0, 500), FRotator::ZeroRotator);

		// 2. Creamos el Spawner (Observador) y GUARDAMOS el puntero
		ASpawnerFantasma* ElSpawner = Mundo->SpawnActor<ASpawnerFantasma>(ASpawnerFantasma::StaticClass(), FVector(0, 500, 100), FRotator::ZeroRotator);

		// --- 3. ¡LA PRESENTACION! ---
		if (ElReloj && ElSpawner)
		{
			// Le decimos al Spawner cual es el Reloj
			ElSpawner->SetRelojDelMundo(ElReloj);
		}
	}
}