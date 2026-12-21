#include <zephyr/kernel.h>
#include <zephyr/device.h>
#include <zephyr/drivers/uart.h>
#include <zephyr/devicetree.h>
#include <zephyr/sys/printk.h>
#include <stdio.h>

/* Select USART2 from the Device Tree */
#define UART_NODE DT_NODELABEL(usart2)

/* Get the UART device */
static const struct device *uart_dev = DEVICE_DT_GET(UART_NODE);

int main(void)
{
    unsigned char received_char;

    char message[64];
    snprintf(message, sizeof(message), "Hello from %s!\r\n", CONFIG_DEVICE_ID);
    int tx_index = 0;

    int64_t next_tx_time = 0;

    if (!device_is_ready(uart_dev)) {
        printk("USART2 is not ready!\n");
        return 0;
    }

    printk("USART2 loopback test started\n");

    while (1) {

        /* Check for received characters */
        if (uart_poll_in(uart_dev, &received_char) == 0) {
            printk("%c", received_char);
        }

        /* Transmit one character at a time */
        if (k_uptime_get() >= next_tx_time) {

            uart_poll_out(uart_dev, message[tx_index]);

            tx_index++;

            if (message[tx_index] == '\0') {
                tx_index = 0;
                next_tx_time = k_uptime_get() + 2000;
            } else {
                next_tx_time = k_uptime_get() + 10;
            }
        }

        k_msleep(1);
    }

    return 0;
}