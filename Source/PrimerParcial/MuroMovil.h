// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Muro.h"
#include "MuroMovil.generated.h"

/**
 * 
 */
UCLASS()
class PRIMERPARCIAL_API AMuroMovil : public AMuro
{
	GENERATED_BODY()
public:	
	// Sets default values for this actor's properties
	AMuroMovil();
protected:
	// Necesitamos el BeginPlay para capturar dónde fue spawneado
	virtual void BeginPlay() override;
public:
	virtual void Tick(float DeltaTime) override;

	// --- VARIABLES DE CONTROL PARA EL EXAMEN ---

	// Qué tan rápido sube y baja
	UPROPERTY(VisibleAnywhere, Category = "Movimiento")
	float VelocidadMovimiento;

	// Cuántos centímetros sube y baja desde su centro
	UPROPERTY(VisibleAnywhere, Category = "Movimiento")
	float AmplitudMovimiento;

	// Guardará la altura original donde el Spawner lo colocó
	float PosicionInicialY;
};
