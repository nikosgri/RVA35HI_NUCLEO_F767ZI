/**
 * @file    lfs_port.c
 * @brief   LittleFS block device on the external W25Q64 QSPI flash.
 *
 * One LittleFS block maps to one 4 KB erase sector and programming is done
 * in 256-byte pages. The flash is accessed in indirect mode, so reads do not
 * go through the memory-mapped region and the D-cache is not involved.
 *
 * @author  ngrig
 * @date    Dec 2, 2026
 */

#include "lfs_port.h"
#include "w25q_mem.h"

#define LFS_PORT_READ_SIZE      16U
#define LFS_PORT_PROG_SIZE      MEM_PAGE_SIZE
#define LFS_PORT_BLOCK_SIZE     (MEM_SECTOR_SIZE * 1024U)
#define LFS_PORT_BLOCK_COUNT    SECTOR_COUNT
#define LFS_PORT_CACHE_SIZE     MEM_PAGE_SIZE
#define LFS_PORT_LOOKAHEAD_SIZE 32U
#define LFS_PORT_BLOCK_CYCLES   500

lfs_t lfs;

static uint8_t lfs_read_buf[LFS_PORT_CACHE_SIZE];
static uint8_t lfs_prog_buf[LFS_PORT_CACHE_SIZE];
static uint8_t lfs_lookahead_buf[LFS_PORT_LOOKAHEAD_SIZE] __attribute__((aligned(4)));

static uint8_t lfs_mounted = 0U;

static int lfs_port_read(const struct lfs_config *c, lfs_block_t block,
                         lfs_off_t off, void *buffer, lfs_size_t size)
{
    uint8_t *dst = (uint8_t *)buffer;
    uint32_t addr = (block * c->block_size) + off;

    while (size > 0U)
    {
        uint16_t chunk = (size > MEM_PAGE_SIZE) ? (uint16_t)MEM_PAGE_SIZE : (uint16_t)size;

        if (W25Q_ReadRaw(dst, chunk, addr) != W25Q_OK)
        {
            return LFS_ERR_IO;
        }
        dst  += chunk;
        addr += chunk;
        size -= chunk;
    }

    return LFS_ERR_OK;
}

static int lfs_port_prog(const struct lfs_config *c, lfs_block_t block,
                         lfs_off_t off, const void *buffer, lfs_size_t size)
{
    /* off and size are multiples of prog_size, so every chunk is one full page */
    uint8_t *src = (uint8_t *)buffer;
    uint32_t addr = (block * c->block_size) + off;

    while (size > 0U)
    {
        if (W25Q_ProgramRaw(src, (uint16_t)MEM_PAGE_SIZE, addr) != W25Q_OK)
        {
            return LFS_ERR_IO;
        }
        src  += MEM_PAGE_SIZE;
        addr += MEM_PAGE_SIZE;
        size -= MEM_PAGE_SIZE;
    }

    return LFS_ERR_OK;
}

static int lfs_port_erase(const struct lfs_config *c, lfs_block_t block)
{
    (void)c;

    if (W25Q_EraseSector(block) != W25Q_OK)
    {
        return LFS_ERR_IO;
    }

    return LFS_ERR_OK;
}

static int lfs_port_sync(const struct lfs_config *c)
{
    (void)c;
    return LFS_ERR_OK;
}

static const struct lfs_config lfs_cfg =
{
    .read  = lfs_port_read,
    .prog  = lfs_port_prog,
    .erase = lfs_port_erase,
    .sync  = lfs_port_sync,

    .read_size      = LFS_PORT_READ_SIZE,
    .prog_size      = LFS_PORT_PROG_SIZE,
    .block_size     = LFS_PORT_BLOCK_SIZE,
    .block_count    = LFS_PORT_BLOCK_COUNT,
    .block_cycles   = LFS_PORT_BLOCK_CYCLES,
    .cache_size     = LFS_PORT_CACHE_SIZE,
    .lookahead_size = LFS_PORT_LOOKAHEAD_SIZE,

    .read_buffer      = lfs_read_buf,
    .prog_buffer      = lfs_prog_buf,
    .lookahead_buffer = lfs_lookahead_buf,
};

int LFS_Port_InitAndMount(void)
{
    int err;

    if (lfs_mounted)
    {
        return LFS_ERR_OK;
    }

    if (W25Q_Init() != W25Q_OK)
    {
        return LFS_ERR_IO;
    }

    err = lfs_mount(&lfs, &lfs_cfg);
    if (err != LFS_ERR_OK)
    {
        /* Blank or corrupted flash: format once, then mount again */
        err = lfs_format(&lfs, &lfs_cfg);
        if (err != LFS_ERR_OK)
        {
            return err;
        }

        err = lfs_mount(&lfs, &lfs_cfg);
        if (err != LFS_ERR_OK)
        {
            return err;
        }
    }

    lfs_mounted = 1U;
    return LFS_ERR_OK;
}
