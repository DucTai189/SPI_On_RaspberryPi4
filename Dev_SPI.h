#ifndef _DEVSPI_H
#define _DEVSPI_H
#include <linux/spi/spidev.h>
#include <sys/ioctl.h>
#include <fcntl.h>
#include <stdio.h>
#include <unistd.h>
#include <stdint.h>

#define E_OK 0u
#define E_NOT_OK 1u

typedef struct Dev_SPI
{
    uint32_t SPI_mode;
    uint8_t  SPI_data_lenght;
    uint32_t SPI_speed;
}Dev_SPI_st;

int spi_init(Dev_SPI_st *SPI_int_st);
uint8_t spi_transfer_fct(int *spi_fd, struct spi_ioc_transfer *SPI_transfer);
void spi_close(int spi_fd);

#endif