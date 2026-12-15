#include "AA2CTFBaseSocket.h"

// ctor 0x145429ca0
AA2CTFBaseSocket::AA2CTFBaseSocket()
{
	bReplicates = false;                    // +0x67 &= 0xF7
	PrimaryActorTick.bCanEverTick = false;  // +0x3A &= 0xFD
	PlantRadius = 500.0;                    // +0x2A0 = 0x407F400000000000
}

