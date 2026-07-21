///*
// * ecdsa.h
// *
// *  Created on: 1 Jul 2026
// *      Author: bala.v
// */
//
//#ifndef INC_ECDSA_H_
//#define INC_ECDSA_H_
//
//#include <stdint.h>
//#include <stdbool.h>
//
//bool Crypto_VerifyECDSA(
//        const uint8_t hash[32],
//        const uint8_t signature[64]);
//
//bool ECDSA_Verify(void);
//
//#endif /* INC_ECDSA_H_ */



/*
 * ecdsa.h
 *
 *  Created on: 1 Jul 2026
 *      Author: bala.v
 */

#ifndef INC_ECDSA_H_
#define INC_ECDSA_H_

#include "metadata.h"

#include <stdint.h>
#include <stdbool.h>

bool Crypto_VerifyECDSA(
        const uint8_t hash[32],
        const uint8_t signature[64]);

/* Verifies the ECDSA signature over SHA256(firmware at baseAddr) against
 * meta->signature. Use this to check a candidate BEFORE it's copied
 * into the live app region. */
bool ECDSA_VerifyAt(uint32_t baseAddr, const FirmwareMetadata *meta);

/* Convenience wrapper: checks the live app region using its own
 * (already-copied) trailer metadata. */
//bool ECDSA_Verify(void);

#endif /* INC_ECDSA_H_ */


