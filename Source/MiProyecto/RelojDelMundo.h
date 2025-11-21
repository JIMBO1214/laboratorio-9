#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
// ¡YA NO NECESITAMOS TIMERMANAGER!
#include "ObservadorDelReloj.h" 
#include "RelojDelMundo.generated.h"

class UDirectionalLightComponent;

UCLASS()
class MIPROYECTO_API ARelojDelMundo : public AActor
{
	GENERATED_BODY()

public:
	ARelojDelMundo();

	UPROPERTY(VisibleAnywhere)
	UDirectionalLightComponent* LuzDelSol;
	UPROPERTY(VisibleAnywhere)
	UDirectionalLightComponent* LuzDeLuna;

	// ¡AHORA NECESITAMOS TICK!
	virtual void Tick(float DeltaTime) override;

protected:
	virtual void BeginPlay() override;

private:
	EEstadoDelTiempo EstadoActual;

	// Esta es la velocidad a la que rotara el sol
	UPROPERTY(EditAnywhere, Category = "Reloj")
	float VelocidadDelCiclo = 5.0f; // Grados por segundo

	// ¡YA NO NECESITAMOS LOS TIMERS!
	// FTimerHandle TimerHandle_CicloDiaNoche;
	// float DuracionDelDia_Segundos;
	// float DuracionDeLaNoche_Segundos;

	UPROPERTY()
	TArray<UObject*> Subscriptores;

	// ¡YA NO NECESITAMOS TickDelReloj ni CambiarAEtado!

	void NotificarSubscriptores();

public:
	void Subscribirse(UObject* Subscriptor);
	void Desubscribirse(UObject* Subscriptor);
};