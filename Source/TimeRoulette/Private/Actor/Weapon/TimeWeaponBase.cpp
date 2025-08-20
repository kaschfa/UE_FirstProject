// Fill out your copyright notice in the Description page of Project Settings.


#include "Actor/Weapon/TimeWeaponBase.h"
#include "Characters/TimeCharacterBase.h"
#include "Components/CapsuleComponent.h"

// Sets default values
ATimeWeaponBase::ATimeWeaponBase()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = false;
	Mesh = CreateDefaultSubobject<USkeletalMeshComponent>(TEXT("Mesh"));
	Mesh->SetCollisionResponseToAllChannels(ECR_Ignore);
	Mesh->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	SetRootComponent(Mesh);
	Capsule = CreateDefaultSubobject<UCapsuleComponent>(TEXT("Capsule"));
	Capsule->SetupAttachment(GetRootComponent());
	Capsule->SetCollisionEnabled(ECollisionEnabled::NoCollision);
}

// Called when the game starts or when spawned
void ATimeWeaponBase::BeginPlay()
{
	Super::BeginPlay();
	
}





