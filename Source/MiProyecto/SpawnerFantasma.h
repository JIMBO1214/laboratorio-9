#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "ObservadorDelReloj.h"
#include "SpawnerFantasma.generated.h"

class ARelojDelMundo;
class AEFantasma;

UCLASS()
class MIPROYECTO_API ASpawnerFantasma : public AActor, public IObservadorDelReloj
{
	GENERATED_BODY()

public:
	ASpawnerFantasma();

	// ¡YA NO USAMOS BEGINPLAY!
	// protected: virtual void BeginPlay() override;

protected:
	UPROPERTY()
	ARelojDelMundo* Reloj; // Puntero al Sujeto

	UPROPERTY()
	TArray<AEFantasma*> FantasmasActivos;

	void SpawnFantasma();

public:
	// --- ¡NUEVA FUNCION! ---
	// El GameMode llamara a esto para "presentarnos" al reloj
	void SetRelojDelMundo(ARelojDelMundo* NuevoReloj);

	// --- IMPLEMENTACION DEL CONTRATO ---
	virtual void OnEstadoDelTiempoCambiado(EEstadoDelTiempo NuevoEstado) override;
};