// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "EFantasma.generated.h"

// Declaramos el componente
class UStaticMeshComponent;

UCLASS()
class MIPROYECTO_API AEFantasma : public ACharacter
{
	GENERATED_BODY()

public:
	AEFantasma();

	// --- ¡NUEVAS PROPIEDADES! ---
		// La ruta de tu Skeletal Mesh (editable en Blueprints)
	UPROPERTY(EditAnywhere, Category = "Fantasma")
	USkeletalMesh* SkeletalMeshAsset;

	// 2. La Animacion a reproducir
	// (Ya no es AnimBlueprintClass)
	UPROPERTY(VisibleAnywhere, Category = "Fantasma")
	UAnimSequence* AnimacionDelFantasma;

protected:
	virtual void BeginPlay() override;

	FTimerHandle TimerHandle_Desaparecer;
	void Desaparecer();

public:
	virtual void Tick(float DeltaTime) override;
};
