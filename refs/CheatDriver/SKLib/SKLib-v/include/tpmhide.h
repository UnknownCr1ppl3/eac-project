#pragma once

#include "cpp.h"
#include "EPT.h"
#include "winternlex.h"

namespace tpm {
	// Per-caller TPM hiding: EAC's service must see "no TPM" while the
	// rest of the system keeps the real one (BitLocker, VBS, Windows
	// itself). Implemented as EPT exec hooks on the TPM driver-object
	// dispatch routines: IRPs from anti-cheat processes are failed,
	// everything else passes through untouched.
	bool Spoof();
}
