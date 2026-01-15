#include <stdio.h>
#include <string.h>
#include <unistd.h>

#include "sock.h"
#include "em_registers.h"

#define PORT_NUM 2000

int main(int argc, char *argv[])
{
    int sock_fd;
    struct em_registers reg;

    if (argc != 2)
    {
        printf("Usage: %s <server-ip>\n", argv[0]);
        return 1;
    }

    /* Connect to server */
    sock_fd = open_socket(argv[1], PORT_NUM);
    printf("Connected to server %s:%d\n", argv[1], PORT_NUM);

    while (1)
    {
        if (read_eth(sock_fd, &reg, sizeof(struct em_registers)) > 0)
        {
            printf("\nReceived Registers\n");
            printf("Va = %u, Vb = %u, Vc = %u\n",
                   reg.va, reg.vb, reg.vc);
            printf("Va_max = %u, Vb_max = %u, Vc_max = %u\n",
                   reg.va_max, reg.vb_max, reg.vc_max);
        }

        sleep(5);
    }

    return 0;
}

