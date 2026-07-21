///*
// * sha.h
// *
// *  Created on: 30 Jun 2026
// *      Author: bala.v
// */
//
//#ifndef INC_SHA_H_
//#define INC_SHA_H_
//
//#include "mbedtls/sha256.h"
//
//#include <stdint.h>
//#include <stdbool.h>
//
//bool SHA_Verify(void);
//
//#endif /* INC_SHA_H_ */









/*
 * sha.h
 *
 *  Created on: 30 Jun 2026
 *      Author: bala.v
 */

#ifndef INC_SHA_H_
#define INC_SHA_H_

#include "mbedtls/sha256.h"
#include "metadata.h"

#include <stdint.h>
#include <stdbool.h>

/* Verifies SHA256(firmware at baseAddr, meta->firmwareSize bytes)
 * against meta->sha256. Use this to check a candidate BEFORE it's
 * copied into the live app region. */
bool SHA_VerifyAt(uint32_t baseAddr, const FirmwareMetadata *meta);

/* Convenience wrapper: checks the live app region using its own
 * (already-copied) trailer metadata. Kept for any code that still
 * wants "verify what's live right now". */
//bool SHA_Verify(void);

#endif /* INC_SHA_H_ */
