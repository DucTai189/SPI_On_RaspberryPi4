#include "Dev_SPI.h"

#define SPI_DEV   "/dev/spidev0.0"



int spi_init(Dev_SPI_st *SPI_int_st)
{
    int spi_fd = -1;
    
    spi_fd = open(SPI_DEV, O_RDWR);
    if (spi_fd < 0) 
    {
        perror("Failed to open SPI device");
    }
    else
    {
        // Set SPI mode
        if (ioctl(spi_fd, SPI_IOC_WR_MODE32, &SPI_int_st->SPI_mode) < 0) {
            perror("Failed to set SPI mode");
            close(spi_fd);
            return -1;
        }
        
        // Set bits per word
        if (ioctl(spi_fd, SPI_IOC_WR_BITS_PER_WORD, &SPI_int_st->SPI_data_lenght) < 0) {
            perror("Failed to set bits per word");
            close(spi_fd);
            return -1;
        }
        
        // Set max speed
        if (ioctl(spi_fd, SPI_IOC_WR_MAX_SPEED_HZ, &SPI_int_st->SPI_speed) < 0) {
            perror("Failed to set SPI speed");
            close(spi_fd);
            return -1;
        }
    }

    
    return spi_fd;
}

uint8_t spi_transfer_fct(int *spi_fd, struct spi_ioc_transfer *SPI_transfer)
{
    uint8_t return_value = E_OK;
    if (ioctl(*spi_fd, SPI_IOC_MESSAGE(1), SPI_transfer) < 0) {
        perror("SPI transfer failed");
        return_value = E_NOT_OK;
    }

    return return_value;
}

void spi_close(int spi_fd)
{
    if (spi_fd >= 0) {
        close(spi_fd);
        spi_fd = -1;
        printf("SPI closed\n");
    }
}