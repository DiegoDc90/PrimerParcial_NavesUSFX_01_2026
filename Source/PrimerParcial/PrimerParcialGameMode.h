// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameModeBase.h"
#include "Muro.h"
#include "Enemigo.h" // Necesario para que el GameMode conozca a la clase padre
#include "PrimerParcialGameMode.generated.h"

UCLASS(MinimalAPI)
class APrimerParcialGameMode : public AGameModeBase
{
	GENERATED_BODY()

public:
	APrimerParcialGameMode();

protected:
	virtual void BeginPlay() override;

public:
	
	//  SPWANING
	
	UPROPERTY(VisibleAnywhere, Category = "Configuracion Muros")
	int32 CantidadMuros;

	UPROPERTY(VisibleAnywhere, Category = "Configuracion Enemigos")
	int32 CantidadEnemigos;

	UPROPERTY(VisibleAnywhere, Category = "Configuracion Spawner")
	float RadioSpawn;

	UPROPERTY(VisibleAnywhere, Category = "Configuracion Spawner")
	float OffsetZ;

	// CONTENEDORES 
	UPROPERTY(VisibleAnywhere, Category = "Spawning")
	TArray<AMuro*> MurosSpawneados;

	UPROPERTY(VisibleAnywhere, Category = "Spawning")
	TArray<AEnemigo*> EnemigosSpawneados;


	// FUNCIONES 
	
	void GenerarMuros();
	void GenerarNaves();
	void DestruirTodosLosMuros();
};