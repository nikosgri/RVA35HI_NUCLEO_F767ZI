/**
 * @file    lfs_port.h
 * @brief   LittleFS block device on the external W25Q64 QSPI flash.
 *
 * @author  ngrig
 * @date    Dec 2, 2026
 */

#ifndef INC_LFS_PORT_H_
#define INC_LFS_PORT_H_

#ifdef __cplusplus
extern "C" {
#endif

#include "lfs.h"

/** Mounted filesystem instance, valid after LFS_Port_InitAndMount() succeeds. */
extern lfs_t lfs;

/**
 * @brief  Initialise the flash and mount the filesystem.
 *
 * The flash is formatted only when no valid filesystem is found. Calling the
 * function again after a successful mount does nothing.
 *
 * @retval LFS_ERR_OK on success, a negative LittleFS error code otherwise.
 */
int LFS_Port_InitAndMount(void);

#ifdef __cplusplus
}
#endif

#endif /* INC_LFS_PORT_H_ */
