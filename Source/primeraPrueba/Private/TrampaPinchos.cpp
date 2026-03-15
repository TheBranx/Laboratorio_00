#include "TrampaPinchos.h"

// CONSTRUCTOR: Configuro mis componentes para que la trampa funcione.
ATrampaPinchos::ATrampaPinchos()
{
	PrimaryActorTick.bCanEverTick = false; // No necesito que gire, asi que ahorro recursos.

	PuntosDanio = 20.0f; // PROPIEDAD: Defino cuanto daño hara mi objeto.

	// OBJETO Y PROPIEDAD: Creo el sensor de colision.
	CajaColision = CreateDefaultSubobject<UBoxComponent>(TEXT("CajaColision"));
	RootComponent = CajaColision;

	// PROPIEDAD: Asigno la parte visual de los pinchos.
	MallaPinchos = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("MallaPinchos"));
	MallaPinchos->SetupAttachment(RootComponent);

	// METODO: Enlazo el choque con mi logica de daño.
	CajaColision->OnComponentBeginOverlap.AddDynamic(this, &ATrampaPinchos::AlChocarConPincho);
}

// METODO Y LOGICA DEL JUEGO: Aqui decido que pasa cuando el jugador pisa los pinchos.
void ATrampaPinchos::AlChocarConPincho(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
	if (OtherActor && OtherActor != this)
	{
		// Logica: Muestro un mensaje de daño en lugar de destruir el objeto.
		GEngine->AddOnScreenDebugMessage(-1, 5.f, FColor::Red, TEXT("Jugador herido por pinchos"));

		// Aqui podrias llamar a una funcion de salud del jugador usando PuntosDanio.
	}
}