#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Components/BoxComponent.h"
#include "Components/StaticMeshComponent.h"
#include "TrampaPinchos.generated.h"

// CLASE: Es mi plantilla para crear obstaculos que dañan al jugador.
UCLASS()
class PRIMERAPRUEBA_API ATrampaPinchos : public AActor
{
	GENERATED_BODY()

public:
	// CONSTRUCTOR: Aqui inicializo los valores de mi trampa.
	ATrampaPinchos();

	// PROPIEDADES: Atributos fisicos y de logica de mi objeto.

	UPROPERTY(VisibleAnywhere) // Colisionador tipo caja para detectar el contacto.
		UBoxComponent* CajaColision;

	UPROPERTY(VisibleAnywhere) // Malla 3D para ver los pinchos en el nivel.
		UStaticMeshComponent* MallaPinchos;

	// Cantidad de daño que mi objeto aplica al jugador.
	float PuntosDanio;

	// METODO Y LOGICA: Funcion que se activa al chocar para restar salud.
	UFUNCTION()
	void AlChocarConPincho(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult);
};