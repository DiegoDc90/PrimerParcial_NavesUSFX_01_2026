#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameModeBase.h"
#include "Muro.h"
#include "Enemigo.h" // Necesario para que el GameMode conozca a la clase padre Enemigo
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
	// ==========================================
	// CONFIGURACIÓN DE SPWANING
	// ==========================================
	UPROPERTY(VisibleAnywhere, Category = "Configuracion Muros")
	int32 CantidadMuros;

	UPROPERTY(VisibleAnywhere, Category = "Configuracion Enemigos")
	int32 CantidadEnemigos;

	UPROPERTY(VisibleAnywhere, Category = "Configuracion Spawner")
	float RadioSpawn;

	UPROPERTY(VisibleAnywhere, Category = "Configuracion Spawner")
	float OffsetZ;

	// ==========================================
	// CONTENEDORES (Requisito del Examen)
	// ==========================================
	UPROPERTY(VisibleAnywhere, Category = "Spawning")
	TArray<AMuro*> MurosSpawneados;

	UPROPERTY(VisibleAnywhere, Category = "Spawning")
	TArray<AEnemigo*> EnemigosSpawneados;

	// ==========================================
	// FUNCIONES LÓGICAS
	// ==========================================
	void GenerarMuros();
	void GenerarNaves(); // NUEVA FUNCION
	void DestruirTodosLosMuros();
};