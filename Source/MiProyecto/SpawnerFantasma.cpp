#include "SpawnerFantasma.h"
#include "Kismet/GameplayStatics.h"
#include "RelojDelMundo.h"
#include "EFantasma.h" 

ASpawnerFantasma::ASpawnerFantasma()
{
	PrimaryActorTick.bCanEverTick = false;
}

// ¡BORRAMOS BEGINPLAY!
// void ASpawnerFantasma::BeginPlay() { ... }

// --- ¡NUEVA FUNCION! ---
void ASpawnerFantasma::SetRelojDelMundo(ARelojDelMundo* NuevoReloj)
{
	if (NuevoReloj)
	{
		Reloj = NuevoReloj;

		// --- ¡¡AQUI NOS SUBSCRIBIMOS!! ---
		// Ahora es seguro subscribirse, porque sabemos que el Reloj existe.
		Reloj->Subscribirse(this);
		UE_LOG(LogTemp, Warning, TEXT("SpawnerFantasma: Subscrito al Reloj!"));
	}
	else
	{
		UE_LOG(LogTemp, Error, TEXT("SpawnerFantasma: El GameMode me paso un Reloj NULO."));
	}
}


// --- ¡LA REACCION! (Esta funcion esta perfecta) ---
void ASpawnerFantasma::OnEstadoDelTiempoCambiado(EEstadoDelTiempo NuevoEstado)
{
	if (NuevoEstado == EEstadoDelTiempo::EDT_Noche)
	{
		UE_LOG(LogTemp, Warning, TEXT("SPAWNER: ¡Es de noche! Spawneando fantasmas..."));
		SpawnFantasma();
		SpawnFantasma();
	}
	else if (NuevoEstado == EEstadoDelTiempo::EDT_Dia)
	{
		UE_LOG(LogTemp, Warning, TEXT("SPAWNER: Es de dia. Destruyendo fantasmas..."));
		for (AEFantasma* Fantasma : FantasmasActivos)
		{
			if (Fantasma)
			{
				Fantasma->Destroy();
			}
		}
		FantasmasActivos.Empty();
	}
}

// --- Hacemos el Spawn mas seguro ---
void ASpawnerFantasma::SpawnFantasma()
{
	// Spawneamos 100 unidades ARRIBA del spawner, para no chocar con el suelo
	FVector SpawnLocation = GetActorLocation() + FVector(0, 0, 100.0f);

	// Parametros para asegurar que spawnee
	FActorSpawnParameters SpawnParams;
	SpawnParams.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AdjustIfPossibleButAlwaysSpawn;

	AEFantasma* NuevoFantasma = GetWorld()->SpawnActor<AEFantasma>(
		AEFantasma::StaticClass(),
		SpawnLocation,
		FRotator::ZeroRotator,
		SpawnParams // <-- Usamos los parametros
	);

	if (NuevoFantasma)
	{
		FantasmasActivos.Add(NuevoFantasma);
	}
	else
	{
		UE_LOG(LogTemp, Error, TEXT("SPAWNER: ¡Fallo el SpawnActor del fantasma!"));
	}
}