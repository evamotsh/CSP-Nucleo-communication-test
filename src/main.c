#include <zephyr/kernel.h>
#include <zephyr/devicetree.h>
#include <zephyr/sys/printk.h>

#include <csp/csp.h>
#include <csp/drivers/usart.h>
#include <string.h>

/* Router thread configuration */
#define ROUTER_STACK_SIZE 1024
#define ROUTER_PRIORITY 0

/*
 * CSP router thread.
 * This continuously processes incoming and outgoing CSP packets.
 */
static void router_thread(void *p1, void *p2, void *p3)
{
    ARG_UNUSED(p1);
    ARG_UNUSED(p2);
    ARG_UNUSED(p3);

    while (1) {
        csp_route_work();
    }
}

K_THREAD_DEFINE(
    router_tid,
    ROUTER_STACK_SIZE,
    router_thread,
    NULL, NULL, NULL,
    ROUTER_PRIORITY,
    0,
    SYS_FOREVER_MS
);

int main(void)
{
    int result;

    printk("Starting CSP on %s\n", CONFIG_DEVICE_ID);

    /* 1. Initialize CSP */
    csp_init();



    /* 3. Configure USART2 */
    csp_usart_conf_t uart_conf = {
        .device = DEVICE_DT_NAME(DT_NODELABEL(usart2)),
        .baudrate = 38400,
        .databits = 8,
        .stopbits = 1,
        .paritysetting = 0,
    };

    /* 4. Register USART2 as a CSP KISS interface */
    csp_iface_t *csp_iface = NULL;

    result = csp_usart_open_and_add_kiss_interface(
        &uart_conf,
        NULL,
        CONFIG_APP_CSP_ADDRESS,
        &csp_iface
    );

    if (result != CSP_ERR_NONE) {
        printk("Failed to initialize CSP UART: %d\n", result);
        return 0;
    } else {
        printk("CSP interface added successfully! \n");
    }

    /* 5. Make USART2 the default CSP interface */
    csp_iface->is_default = 1;

    /* 2. Start the CSP router */
    k_thread_start(router_tid);

    printk("CSP initialized successfully!\n");
    printk("Device: %s\n", CONFIG_DEVICE_ID);
    printk("CSP address: %d\n", CONFIG_APP_CSP_ADDRESS);
    printk("UART device: %s\n", uart_conf.device);
    printk("Setup done, now starting communication.\n--------------------------------\n");


    // 6. Start the appropriate application
    /*
    The preprocessor decides whether to include the code before the compiler compiles the program.
    Without the # beofre the if, the compiler would include the code, and the condition would be evaluated when the program runs.
    Both would work, but the second option would compile code for both boards into their firmware that wouldnever be used.
    */

    #if CONFIG_APP_CSP_ADDRESS == 1

        printk("Starting CSP sender on F7...\n");

        while (1) {
            csp_conn_t *conn = csp_connect(
                CSP_PRIO_NORM,
                2,              // Destination address: L4
                10,             // Destination port
                1000,
                CSP_O_NONE
            );

            if (conn == NULL) {
                printk("CSP connection failed!\n");
                k_sleep(K_SECONDS(3));
                continue;
            }

            csp_packet_t *packet = csp_buffer_get(0);

            if (packet == NULL) {
                printk("Failed to allocate CSP packet!\n");
                csp_close(conn);
                k_sleep(K_SECONDS(3));
                continue;
            }

            const char message[] = "Hello from F7!";

            memcpy(packet->data, message, sizeof(message));
            packet->length = sizeof(message);

            csp_send(conn, packet);
            printk("CSP packet passed to csp_send()!\n");

            csp_close(conn);

            k_sleep(K_SECONDS(3));
        }

    #elif CONFIG_APP_CSP_ADDRESS == 2

        printk("Starting CSP receiver on L4...\n");

        csp_socket_t socket = {0};

        int err = csp_bind(&socket, 10);
        if (err != CSP_ERR_NONE) {
            printk("CSP bind failed: %d\n", err);
            return 0;
        }

        err = csp_listen(&socket, 5);
        if (err != CSP_ERR_NONE) {
            printk("CSP listen failed: %d\n", err);
            return 0;
        }

        printk("Listening for CSP messages on port 10...\n");

        while (1) {
            csp_conn_t *conn = csp_accept(&socket, 1000);

            if (conn == NULL) {
                continue;
            }

            printk("Incoming CSP connection!\n");

            csp_packet_t *packet = csp_read(conn, CSP_MAX_TIMEOUT);

            if (packet != NULL) {
                printk("Received CSP message: %s\n", (char *)packet->data);
                csp_buffer_free(packet);
            }

            csp_close(conn);
        }

    #endif
    
    return 0;
}