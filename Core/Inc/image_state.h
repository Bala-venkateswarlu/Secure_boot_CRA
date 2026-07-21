/*
 * image_state.h
 *
 *  Created on: 10 Jul 2026
 *      Author: bala.v
 */

#ifndef INC_IMAGE_STATE_H_
#define INC_IMAGE_STATE_H_



typedef enum
{
    IMAGE_EMPTY,
    IMAGE_DOWNLOADING,
    IMAGE_PENDING,
    IMAGE_TESTING,
    IMAGE_CONFIRMED,
    IMAGE_INVALID

} ImageState;

#endif /* INC_IMAGE_STATE_H_ */
