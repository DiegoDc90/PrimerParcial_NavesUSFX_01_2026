#include "Enemigo.h"
#include "UObject/ConstructorHelpers.h"

AEnemigo::AEnemigo()
{
	PrimaryActorTick.bCanEverTick = true;

	MallaEnemigo = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("MallaEnemigo"));
	RootComponent = MallaEnemigo;

	// Le ponemos el Donut del Inge por defecto
	static ConstructorHelpers::FObjectFinder<UStaticMesh> MallaAsset(TEXT("StaticMesh'/Game/TwinStick/Meshes/TwinStickUFO.TwinStickUFO'"));
	if (MallaAsset.Succeeded())
	{
		MallaEnemigo->SetStaticMesh(MallaAsset.Object);
	}

	// Velocidad base por defecto
	VelocidadMovimiento = 200.0f;
}

void AEnemigo::BeginPlay()
{
	Super::BeginPlay();
}

void AEnemigo::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	// Llamamos a la función virtual cada frame
	Mover(DeltaTime);
}

void AEnemigo::Mover(float DeltaTime)
{
	// MOVIMIENTO BASE: Avanzar en línea recta en el eje X.
	// El 'true' al final es VITAL: significa "bSweep", evita que atraviesen los muros.
	FVector Desplazamiento = FVector(VelocidadMovimiento * DeltaTime, 0.0f, 0.0f);
	// 1. Creamos una variable para guardar los datos del choque
	FHitResult Hit;

	// 2. Le pasamos el &Hit al final de la función
	AddActorLocalOffset(Desplazamiento, true, &Hit);

	// 3. LA MAGIA DEL REBOTE
	if (Hit.bBlockingHit) // Si chocó contra algo sólido (muro u otra nave)
	{
		// Invertimos la velocidad (si iba a 250, ahora va a -250)
		VelocidadMovimiento *= -1.0f;
	}
}