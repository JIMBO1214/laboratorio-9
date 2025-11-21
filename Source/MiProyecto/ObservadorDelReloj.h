// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "UObject/Interface.h"
#include "ObservadorDelReloj.generated.h"

// 1. El "Menu" de los estados del tiempo
UENUM(BlueprintType)
enum class EEstadoDelTiempo : uint8
{
	EDT_Dia		UMETA(DisplayName = "Dia"),
	EDT_Noche	UMETA(DisplayName = "Noche")
};

// 2. La Interfaz (El Contrato)
UINTERFACE(MinimalAPI)
class UObservadorDelReloj : public UInterface
{
	GENERATED_BODY()
};

/**
 * El "Contrato" que todo observador DEBE firmar.
 * Obliga a tener la funcion OnEstadoDelTiempoCambiado.
 */
class MIPROYECTO_API IObservadorDelReloj
{
	GENERATED_BODY()

public:
	// --- ESTA ES LA FUNCION CLAVE ---
	// Es PURE_VIRTUAL (= 0), por lo que es obligatorio implementarla.
	// Esta es la funcion que el Reloj (Sujeto) llamara.
	virtual void OnEstadoDelTiempoCambiado(EEstadoDelTiempo NuevoEstado) = 0;
};
