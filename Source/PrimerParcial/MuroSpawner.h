// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"

#include "Muro.h" //clase padre necesaria para el TArray

#include "MuroSpawner.generated.h"

UCLASS()
class PRIMERPARCIAL_API AMuroSpawner : public AActor
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	AMuroSpawner();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;

public:
	
	// Cuántos muros queremos crear
	UPROPERTY(VisibleAnywhere, Category = "Configuracion")
	int32 CantidadMuros;

	// Radio o área donde aparecerán
	UPROPERTY(VisibleAnywhere, Category = "Configuracion")
	float RadioSpawn;

	// El TArray que guarda los muros
	UPROPERTY(VisibleAnywhere, Category = "Spawning")
	TArray<AMuro*> MurosSpawneados;


	
	void GenerarMuros();

	
	void DestruirTodosLosMuros();
};

