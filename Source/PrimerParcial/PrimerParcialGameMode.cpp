#include "PrimerParcialGameMode.h"
// Muros
#include "MuroGigante.h"
#include "MuroRotatorio.h"
#include "MuroMovil.h"
// Enemigos
#include "EnemigoAereo.h"
#include "EnemigoZigZag.h"
// Matemáticas
#include "Math/UnrealMathUtility.h"

APrimerParcialGameMode::APrimerParcialGameMode()
{
	CantidadMuros = 20;
	CantidadEnemigos = 15; // Pon los que quieras
	RadioSpawn = 1500.0f;
	OffsetZ = 250.0f;
}

void APrimerParcialGameMode::BeginPlay()
{
	Super::BeginPlay();

	// 1. Primero construimos el laberinto
	GenerarMuros();

	// 2. Luego soltamos a los enemigos
	GenerarNaves();
}

void APrimerParcialGameMode::GenerarMuros()
{
	for (int32 i = 0; i < CantidadMuros; i++)
	{
		FVector Ubicacion;
		bool bPosicionValida = false;
		int32 Intentos = 0;

		while (!bPosicionValida && Intentos < 15)
		{
			float RandX = FMath::RandRange(-RadioSpawn, RadioSpawn);
			float RandY = FMath::RandRange(-RadioSpawn, RadioSpawn);
			Ubicacion = FVector(RandX, RandY, OffsetZ);
			bPosicionValida = true;

			for (AMuro* MuroExistente : MurosSpawneados)
			{
				if (MuroExistente && FVector::Dist(Ubicacion, MuroExistente->GetActorLocation()) < 300.0f)
				{
					bPosicionValida = false;
					break;
				}
			}
			Intentos++;
		}

		int32 Selector = FMath::RandRange(1, 3);
		AMuro* NuevoMuro = nullptr;
		UWorld* World = GetWorld();

		if (World)
		{
			if (Selector == 1)
				NuevoMuro = World->SpawnActor<AMuroGigante>(AMuroGigante::StaticClass(), Ubicacion, FRotator::ZeroRotator);
			else if (Selector == 2)
				NuevoMuro = World->SpawnActor<AMuroRotatorio>(AMuroRotatorio::StaticClass(), Ubicacion, FRotator::ZeroRotator);
			else if (Selector == 3)
				NuevoMuro = World->SpawnActor<AMuroMovil>(AMuroMovil::StaticClass(), Ubicacion, FRotator::ZeroRotator);

			if (NuevoMuro)
			{
				MurosSpawneados.Add(NuevoMuro);
			}
		}
	}
}

void APrimerParcialGameMode::GenerarNaves()
{
	for (int32 i = 0; i < CantidadEnemigos; i++)
	{
		FVector Ubicacion;
		bool bPosicionValida = false;
		int32 Intentos = 0;

		// BUSCAR POSICIÓN LIBRE PARA LA NAVE
		while (!bPosicionValida && Intentos < 15)
		{
			float RandX = FMath::RandRange(-RadioSpawn, RadioSpawn);
			float RandY = FMath::RandRange(-RadioSpawn, RadioSpawn);
			Ubicacion = FVector(RandX, RandY, OffsetZ);
			bPosicionValida = true;

			// 1. Verificamos que no caiga adentro de un muro
			for (AMuro* MuroExistente : MurosSpawneados)
			{
				if (MuroExistente && FVector::Dist(Ubicacion, MuroExistente->GetActorLocation()) < 300.0f)
				{
					bPosicionValida = false;
					break;
				}
			}

			// 2. Verificamos que no caiga encima de otra nave
			if (bPosicionValida)
			{
				for (AEnemigo* EnemigoExistente : EnemigosSpawneados)
				{
					if (EnemigoExistente && FVector::Dist(Ubicacion, EnemigoExistente->GetActorLocation()) < 200.0f)
					{
						bPosicionValida = false;
						break;
					}
				}
			}
			Intentos++;
		}

		// DECIDIR QUÉ TIPO DE NAVE SPAWNEAR (0 = padre ,1 = Aereo, 2 = ZigZag)
		int32 Selector = FMath::RandRange(0, 2);
		AEnemigo* NuevoEnemigo = nullptr;
		UWorld* World = GetWorld();

		if (World)
		{
			if (Selector == 1)
				NuevoEnemigo = World->SpawnActor<AEnemigoAereo>(AEnemigoAereo::StaticClass(), Ubicacion, FRotator::ZeroRotator);
			else if (Selector == 2)
				NuevoEnemigo = World->SpawnActor<AEnemigoZigZag>(AEnemigoZigZag::StaticClass(), Ubicacion, FRotator::ZeroRotator);
			else if (Selector == 0)
				NuevoEnemigo = World->SpawnActor<AEnemigo>(AEnemigo::StaticClass(), Ubicacion, FRotator::ZeroRotator);
			// GUARDAR EN EL TARRAY
			if (NuevoEnemigo)
			{
				EnemigosSpawneados.Add(NuevoEnemigo);
			}
		}
	}
}

void APrimerParcialGameMode::DestruirTodosLosMuros()
{
	for (int32 i = MurosSpawneados.Num() - 1; i >= 0; i--)
	{
		if (MurosSpawneados[i]) MurosSpawneados[i]->Destroy();
	}
	MurosSpawneados.Empty();
}