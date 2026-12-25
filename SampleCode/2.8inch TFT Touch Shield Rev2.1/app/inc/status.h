/*
 * Copyright (c) 2026 Yoon-Ki Hong
 *
 * This file is subject to the terms and conditions of the MIT License.
 * See the file "LICENSE" in the main directory of this archive for more details.
 */

/**
 * @file status.h
 * @brief Runtime system status flags shared across application modules.
 * @details Declares the global `status_t` structure used to track initialization
 *          and connection states of on-board peripherals such as the SPI SD card.
 * @author Yoon-Ki Hong
 * @date 2026-12-20
 */

#ifndef STATUS__H_
#define STATUS__H_

/**
 * @brief Holds runtime peripheral status flags for the application.
 */
struct status_t
{
	volatile bool sdcardFlag;	///< True if the SPI SD card is successfully connected and mounted.
};

/**
 * @brief Global runtime status instance shared across application modules.
 */
extern status_t status;

#endif

