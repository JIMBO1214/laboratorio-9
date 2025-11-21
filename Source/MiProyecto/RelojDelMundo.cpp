#include "RelojDelMundo.h"
#include "Components/DirectionalLightComponent.h"
#include "Engine/World.h"
#include "ObservadorDelReloj.h" // ¡Importante incluir este!

ARelojDelMundo::ARelojDelMundo()
{
	// ¡ACTIVAMOS EL TICK!
	PrimaryActorTick.bCanEverTick = true;

	LuzDelSol = CreateDefaultSubobject<UDirectionalLightComponent>(TEXT("LuzDelSol"));
	RootComponent = LuzDelSol;
	LuzDeLuna = CreateDefaultSubobject<UDirectionalLightComponent>(TEXT("LuzDeLuna"));
	LuzDeLuna->SetupAttachment(RootComponent);

	// Empezamos con el sol justo en el amanecer (en el horizonte)
	LuzDelSol->SetWorldRotation(FRotator(0.0f, -30.0f, 0.0f));
	LuzDelSol->SetIntensity(10.0f);
	LuzDelSol->SetLightColor(FColor::White);

	// La luna empieza opuesta al sol
	LuzDeLuna->SetRelativeRotation(FRotator(180.0f, 0.0f, 0.0f));
	LuzDeLuna->SetIntensity(0.0f); // Apagada de dia
	LuzDeLuna->SetLightColor(FColor::Blue);
}

void ARelojDelMundo::BeginPlay()
{
	Super::BeginPlay();
	UE_LOG(LogTemp, Warning, TEXT("Reloj del Mundo iniciado."));
	EstadoActual = EEstadoDelTiempo::EDT_Dia; // Empezamos de dia
}

// ¡AQUI ESTA LA NUEVA LOGICA!
void ARelojDelMundo::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	// 1. Rotamos el sol (y la luna, que esta adjunta)
	// (Rotamos en el eje Pitch (arriba/abajo))
	AddActorLocalRotation(FRotator(VelocidadDelCiclo * DeltaTime, 0.0f, 0.0f));

	// 2. Comprobamos la posicion del sol
	float PitchSol = LuzDelSol->GetComponentRotation().Pitch;

	// Determinamos si deberia ser de dia o de noche
	// (Pitch > 0 significa que el sol esta BAJO el horizonte)
	EEstadoDelTiempo EstadoCalculado = (PitchSol > 0.0f) ? EEstadoDelTiempo::EDT_Noche : EEstadoDelTiempo::EDT_Dia;

	// 3. Comprobamos si el estado HA CAMBIADO
	if (EstadoCalculado != EstadoActual)
	{
		// ¡El estado cambio!
		EstadoActual = EstadoCalculado;

		// 4. Actualizamos las luces
		if (EstadoActual == EEstadoDelTiempo::EDT_Noche)
		{
			UE_LOG(LogTemp, Warning, TEXT("RELOJ: ¡Ha caido la noche!"));
			LuzDeLuna->SetIntensity(0.5f);
		}
		else
		{
			UE_LOG(LogTemp, Warning, TEXT("RELOJ: ¡Ha salido el sol!"));
			LuzDeLuna->SetIntensity(0.0f);
		}

		// 5. ¡Notificamos a los subscriptores!
		NotificarSubscriptores();
	}
}

// --- El resto de las funciones (Notificar, Subscribirse, etc.) ---
// ... (Estas funciones son IGUALES que en mi respuesta anterior) ...

void ARelojDelMundo::NotificarSubscriptores()
{
	for (UObject* SubObjeto : Subscriptores)
	{
		if (SubObjeto && SubObjeto->Implements<UObservadorDelReloj>())
		{
			IObservadorDelReloj* Subscriptor = Cast<IObservadorDelReloj>(SubObjeto);
			if (Subscriptor)
			{
				Subscriptor->OnEstadoDelTiempoCambiado(EstadoActual);
			}
		}
	}
}

void ARelojDelMundo::Subscribirse(UObject* Subscriptor)
{
	if (Subscriptor && Subscriptor->Implements<UObservadorDelReloj>())
	{
		Subscriptores.AddUnique(Subscriptor);
		UE_LOG(LogTemp, Log, TEXT("Un observador se ha subscrito al reloj."));
	}
}

void ARelojDelMundo::Desubscribirse(UObject* Subscriptor)
{
	if (Subscriptor)
	{
		Subscriptores.Remove(Subscriptor);
		UE_LOG(LogTemp, Log, TEXT("Un observador se ha desubscrito del reloj."));
	}
}