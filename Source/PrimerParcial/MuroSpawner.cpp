// Fill out your copyright notice in the Description page of Project Settings.


#include "MuroSpawner.h"
// Incluimos las 3 hijas para que el Spawner sepa que existen
#include "MuroGigante.h"
#include "MuroRotatorio.h"
#include "MuroMovil.h"
// Librería necesaria para el Random
#include "Math/UnrealMathUtility.h"

// Sets default values
AMuroSpawner::AMuroSpawner()
{
	// El Spawner no necesita moverse, así que desactivamos el Tick para ahorrar recursos
	PrimaryActorTick.bCanEverTick = false;

	// Valores por defecto
	CantidadMuros = 60;
	RadioSpawn = 1800.0f;
}

void AMuroSpawner::BeginPlay()
{
	Super::BeginPlay();

	// DISPARO AUTOMÁTICO: Apenas inicia el juego, creamos los muros
	GenerarMuros();
}

void AMuroSpawner::GenerarMuros()
{
	for (int32 i = 0; i < CantidadMuros; i++)
	{
		// 1. CALCULAR POSICIÓN ALEATORIA
		// Generamos X e Y al azar dentro del radio establecido
		
		FRotator Rotacion = FRotator::ZeroRotator;
		
		FVector Ubicacion;
		bool bPosicionValida = false;
		int32 Intentos = 0; // Para evitar bucles infinitos
		// 1. BUSCAR UNA POSICIÓN LIBRE
		// Intentará buscar una posición hasta 15 veces por cada muro
		while (!bPosicionValida && Intentos < 15)
		{
			float RandX = FMath::RandRange(-RadioSpawn, RadioSpawn);
			float RandY = FMath::RandRange(-RadioSpawn, RadioSpawn);
			Ubicacion = GetActorLocation() + FVector(RandX, RandY, 250.0f);

			bPosicionValida = true; // Asumimos que es buena hasta probar lo contrario

			// Comprobamos la distancia con los muros que YA guardamos en el TArray
			for (AMuro* MuroExistente : MurosSpawneados)
			{
				// FVector::Dist calcula la distancia entre dos vectores en el espacio 3D
				// 300.0f es la distancia mínima (puedes subirlo si siguen chocando)
				if (MuroExistente && FVector::Dist(Ubicacion, MuroExistente->GetActorLocation()) < 300.0f)
				{
					bPosicionValida = false; // Está muy cerca de otro muro, la posición no sirve
					break; // Rompemos este 'for' para calcular otro RandX y RandY
				}
			}
			Intentos++;
		}
		
		// 2. DECIDIR QUÉ TIPO DE MURO SPAWNEAR
		int32 Selector = FMath::RandRange(1, 3); // 0 a 3 para incluir al padre y las 3 hijas

		AMuro* NuevoMuro = nullptr;
		UWorld* World = GetWorld();

		if (World)
		{
			if (Selector == 0)
				NuevoMuro = World->SpawnActor<AMuro>(AMuro::StaticClass(), Ubicacion, Rotacion);
			else if (Selector == 1)
				NuevoMuro = World->SpawnActor<AMuroGigante>(AMuroGigante::StaticClass(), Ubicacion, Rotacion);
			else if (Selector == 2)
				NuevoMuro = World->SpawnActor<AMuroRotatorio>(AMuroRotatorio::StaticClass(), Ubicacion, Rotacion);
			else if (Selector == 3)
				NuevoMuro = World->SpawnActor<AMuroMovil>(AMuroMovil::StaticClass(), Ubicacion, Rotacion);

			// 3. GUARDAR EN EL TARRAY
			if (NuevoMuro)
			{
				MurosSpawneados.Add(NuevoMuro);
			}
		}
	}
}

void AMuroSpawner::DestruirTodosLosMuros()
{
	// Recorremos el arreglo de atrás hacia adelante (Seguridad en C++)
	for (int32 i = MurosSpawneados.Num() - 1; i >= 0; i--)
	{
		if (MurosSpawneados[i])
		{
			MurosSpawneados[i]->Destroy();
		}
	}
	// Limpiamos el arreglo después de destruir los actores del mundo
	MurosSpawneados.Empty();
}
// Called every frame
void AMuroSpawner::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

