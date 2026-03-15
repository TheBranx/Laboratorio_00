#include "RecogibleMoneda.h"
#include "DrawDebugHelpers.h"

// CONSTRUCTOR: Aqui es donde doy vida a mi objeto. Defino sus valores iniciales 
// y configuro sus componentes principales para que existan en el juego.
ARecogibleMoneda::ARecogibleMoneda()
{
	// Permito que mi objeto ejecute logica en cada fotograma.
	PrimaryActorTick.bCanEverTick = true;

	// PROPIEDADES: Defino los valores iniciales de mi moneda, como el puntaje.
	ValorMoneda = 10;
	VelocidadGiro = 100.0f;

	// PROPIEDAD Y OBJETO: Creo mi componente de colision. Es la parte del objeto 
	// que funciona como sensor para detectar al jugador.
	ColisionadorEsfera = CreateDefaultSubobject<USphereComponent>(TEXT("ColisionadorEsfera"));
	RootComponent = ColisionadorEsfera;
	ColisionadorEsfera->InitSphereRadius(50.0f);
	ColisionadorEsfera->SetCollisionProfileName(TEXT("Trigger"));

	// PROPIEDAD: Creo la malla visual para que mi objeto sea visible en el mundo 3D.
	MallaMoneda = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("MallaMoneda"));
	MallaMoneda->SetupAttachment(RootComponent);
	MallaMoneda->SetCollisionEnabled(ECollisionEnabled::NoCollision);

	// METODO Y LOGICA: Enlazo mi componente de colision con mi funcion personalizada. 
	// Asi, cuando el sensor detecta algo, mi logica de juego se activa.
	ColisionadorEsfera->OnComponentBeginOverlap.AddDynamic(this, &ARecogibleMoneda::AlTocarMoneda);
}

void ARecogibleMoneda::BeginPlay()
{
	Super::BeginPlay();
}

// METODO TICK: Aqui programo la logica de movimiento. Multiplico la velocidad 
// por DeltaTime para que el giro sea fluido sin importar los FPS de la PC.
void ARecogibleMoneda::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	FRotator NuevaRotacion = GetActorRotation();
	NuevaRotacion.Yaw += VelocidadGiro * DeltaTime;
	SetActorRotation(NuevaRotacion);
}

// METODO DE INTERACCION: Esta es la logica central de mi juego. Si el objeto 
// que toca la moneda es el jugador, muestro un mensaje y destruyo la moneda.
void ARecogibleMoneda::AlTocarMoneda(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
	// Verifico que el objeto que entro en contacto no sea la moneda misma.
	if (OtherActor && OtherActor != this)
	{
		// Logica de salida: Muestro en pantalla que el objeto fue recolectado.
		GEngine->AddOnScreenDebugMessage(-1, 5.f, FColor::Green, TEXT("Moneda Recogida"));

		// METODO DE DESTRUCCION: Elimino la instancia del objeto de la memoria.
		Destroy();
	}
}

