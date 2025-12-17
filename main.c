

#include <unistd.h>
#include <string.h>
#include "Dev_SPI.h"
#include "main.h"

void SPI_StandardSPI()
{
    Dev_SPI_st SPI_StandardSPI_st=
    {
        .SPI_data_lenght = 8,
        .SPI_mode = SPI_MODE_0, // Winbond just support for SPI mode 0 and mode 3
        .SPI_speed = 1000000,
    };

    uint8_t tx_jedec[4] = {0x9F, 0x00, 0x00, 0x00};
    uint8_t rx_jedec[4] = {0};
    struct spi_ioc_transfer spi_ioc_transfer_st = 
    {
        .tx_buf = (__u64)tx_jedec,
        .rx_buf = (__u64)rx_jedec,
        .len = 4,
    };
    int return_value = -1;

    return_value = spi_init(&SPI_StandardSPI_st);
    if (return_value > 0)
    {
        spi_transfer_fct(&return_value, &spi_ioc_transfer_st);
    }
    
}

void SPI_DualSPI()
{
    Dev_SPI_st SPI_DualdSPI_st=
    {
        .SPI_data_lenght = 8,
        .SPI_mode = SPI_MODE_0 | SPI_TX_DUAL | SPI_RX_DUAL, // Winbond just support for SPI mode 0 and mode 3
        .SPI_speed = 1000000,
    };

    uint8_t tx_data2[37] = {0xBB, 0x00, 0x00, 0x00, 0x00}; // 0xBB: cmd(1) + addr(3-dual) + mode(1-dual) + data(32-dual)
    uint8_t rx_data2[37] = {0};
    struct spi_ioc_transfer spi_ioc_transfer_st = 
    {
        .tx_buf = (__u64)tx_data2,
        .rx_buf = (__u64)rx_data2,
        .len = 37,
    };
    int return_value = -1;

    return_value = spi_init(&SPI_DualdSPI_st);
    if (return_value > 0)
    {
        spi_transfer_fct(&return_value, &spi_ioc_transfer_st);
    }
}
int main(void)
{

    //SPI_StandardSPI();
    SPI_DualSPI();
  
}