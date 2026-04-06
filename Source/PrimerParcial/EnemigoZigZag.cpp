// Fill out your copyright notice in the Description page of Project Settings.

#include "EnemigoZigZag.h"
// Necesario para las funciones matemáticas (PingPong)
#include "Math/UnrealMathUtility.h" 

AEnemigoZigZag::AEnemigoZigZag()
{
	// Como pediste, este es mucho más rápido
	VelocidadMovimiento = 400.0f;
}

void AEnemigoZigZag::Mover(float DeltaTime)
{
	float Tiempo = GetWorld()->GetTimeSeconds();

	// LA FÓRMULA CORREGIDA (Onda Triangular en Unreal)
	// Hace exactamente lo mismo: rebota linealmente de arriba hacia abajo creando picos (/\/\/\)
	float MovimientoY = FMath::Abs(FMath::Fmod(Tiempo * 300.0f, 40.0f) - 20.0f) - 10.0f;

	FVector Desplazamiento = FVector(VelocidadMovimiento * DeltaTime, MovimientoY, 0.0f);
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
/*
void AEnemigoAereo::CargarRuta()
{
    PosicionInicial = GetActorLocation();
    PuntosRuta.Empty();

    // Parámetros del zigzag (ajústalos según el tamaño de tu escenario)
    const float XIzquierda = WorldLimitesMin.X;      // Extremo izquierdo
    const float XDerecha = WorldLimitesMax.X;      // Extremo derecho
    const float YInicio = WorldLimitesMax.Y;      // Parte superior de la pantalla
    const float YFinal = WorldLimitesMin.Y;      // Parte inferior de la pantalla (o media inferior)
    const int32 NumTramos = 10;                     // Cantidad de “dientes” del zigzag

	FVector PuntoActual1(YInicio, XIzquierda,  200.0f);
    PuntosRuta.Add(PuntoActual1);
    FVector PuntoActual2(YInicio, XDerecha, 200.0f);
	PuntosRuta.Add(PuntoActual2);
	FVector PuntoActual3(YInicio - 200.0f, XIzquierda, 200.0f);
	PuntosRuta.Add(PuntoActual3);
	FVector PuntoActual4(YInicio - 400.0f, XDerecha, 200.0f);
	PuntosRuta.Add(PuntoActual4);
	FVector PuntoActual5(YInicio - 600.0f, XIzquierda, 200.0f);
	PuntosRuta.Add(PuntoActual5);
	FVector PuntoActual6(YInicio - 800.0f, XDerecha, 200.0f);
	PuntosRuta.Add(PuntoActual6);
	FVector PuntoActual7(YInicio - 1000.0f, XIzquierda,  200.0f);
	PuntosRuta.Add(PuntoActual7);
	FVector PuntoActual8((YInicio - YFinal) / 2, YInicio - 1200.0f, PosicionInicial.Z);
	PuntosRuta.Add(PuntoActual8);

    /*
    // Opcional: asegurar último punto cerca del centro inferior
    float XCentro = (WorldLimitesMin.X + WorldLimitesMax.X) * 0.5f;
    FVector PuntoCentroInferior(XCentro, YFinal, PosicionInicial.Z);
    PuntosRuta.Add(PuntoCentroInferior);
    // Empezar en el segundo punto de la ruta (el primero es la posición actual)
    IndicePuntoRutaActual = 1;
 
}
  */