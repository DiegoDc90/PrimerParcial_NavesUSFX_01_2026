// Fill out your copyright notice in the Description page of Project Settings.


#include "Muro.h"
#include "UObject/ConstructorHelpers.h"

// Sets default values
AMuro::AMuro()
{
	// Activamos el Tick en true. 
	// Aunque este muro base no se mueva, al activarlo aquí, las hijas (como el rotatorio o móvil) 
	// ya tendrán el Tick activado automáticamente por herencia.
	PrimaryActorTick.bCanEverTick = true;

	// 1. Creamos el componente de malla y le damos un nombre interno
	MallaMuro = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("MallaMuro"));

	// 2. Lo definimos como la raíz del Actor (el centro de colisión y transformación)
	RootComponent = MallaMuro;

	// 3. BUSCAMOS EL CUBO BASE DE UNREAL
	// Esta línea busca el asset puro del motor. 
	static ConstructorHelpers::FObjectFinder<UStaticMesh> MallaCubo(TEXT("StaticMesh'/Game/Geometry/Meshes/1M_Cube.1M_Cube'"));

	// 4. VERIFICAMOS Y ASIGNAMOS
	// Siempre hay que verificar que la búsqueda fue exitosa (Succeeded) para evitar que el motor se cierre (Crash)
	if (MallaCubo.Succeeded())
	{
		MallaMuro->SetStaticMesh(MallaCubo.Object);
	}



}

// Called when the game starts or when spawned
void AMuro::BeginPlay()
{

	Super::BeginPlay();
	// Si quieres que pase algo justo cuando aparece el muro base, lo pondrías aquí.
}

// Called every frame
void AMuro::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
	// El muro base no hace nada en el Tick, pero está listo para ser sobrescrito por las hijas.
}


