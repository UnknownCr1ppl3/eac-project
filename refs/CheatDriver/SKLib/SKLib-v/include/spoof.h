#pragma once

// Interposition master gate (Sol audit I01-I04 + GLM/Sol disagreement on the
// hijacked-slot completion mechanics: two expert audits traced different
// verdicts on the same code - irreducible uncertainty in an architecture
// that fights the WDM contract. The scene evidence also marks IRP
// interposition as the detected/banned class while data-level writes are
// the surviving class. OFF = identity comes from data-level writes only.
#define SPOOF_ENABLE_IRP_INTERCEPTION 0

#pragma once

#include "cpp.h"
#include "diskspoof.h"
#include "volumespoof.h"
#include "nicspoof.h"
#include "smbiosspoof.h"
#include "gpuspoof.h"
#include "efispoof.h"
#include "wmispoof.h"
#include "usbspoof.h"
#include "tpmhide.h"

namespace spoofer {
	NTSTATUS SpoofAll(DWORD64 seed = TEST_SEED);
	// SEH-armored entry: swallows AVs from drifted-structure pointers so
	// the caller never bugchecks (load-time and runtime re-spoof paths)
	NTSTATUS SafeSpoofAll(DWORD64 seed);

	extern DWORD64 seed;
}
