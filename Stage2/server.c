/*#include <stdio.h>
#include <sys/stat.h>
#include <sys/types.h>
#include <sys/unistd.h>
#include <fcntl.h>
#include <sys/shm.h>

#include "sig.h"
#include "em_registers.h"
#include "sem.h"
#include "sock.h"

#define FIFO_NAME "myfifo"
#define KEY 0x12345 // Would retrieve the same if not detached
#define PORT_NUM 2000


void sig(int signum)
{
    printf("Received signal %d\n", signum);
}
int get_lib_count()
{
    int libcount;
    // TODO 6: Open the pipe with ls lib*.so and return the lib count
    FILE *fp;
    char buf[128];

    fp = popen("ls lib*.so 2>/dev/null", "r");
    if (fp == NULL)
        return -1;

    libcount = 0;
    while (fgets(buf, sizeof(buf), fp) != NULL)
    {
        libcount++;
    }

    pclose(fp);
    return libcount;
}


void *shm_allocate(key_t key, size_t shm_size,
        int flags, int *shm_id, void *addr)
{
    // TODO 7: Allocate the shared memory
    *shm_id = shmget(key, shm_size, flags);
    printf("The segment id: %d (0x%X)\n", *shm_id, *shm_id);

    // TODO 8: Attach the shared memory
    addr = shmat(*shm_id, NULL, 0);
    return addr;
}

int main(int argc, char *argv[])
{
    int fd, num, libcount;
    struct em_registers reg;
    int shm_id;
    char *shm_addr = NULL;
    const int shm_size = sizeof(struct em_registers);
    int sem_id;
	// TODO 14: Uncomment the below declarations

    int sock_fd;
    char *ip_addr;
    int eth_fd;
    char remote_ip[16];

	// TODO 15: Uncomment the below lines to make sure that the ip address is passed and assign argv[1] to ip_addr

	if (argc != 2)
    {
        printf("Usage: %s <ip addr>\n", argv[0]);
        return 1;
    }

    ip_addr = argv[1];


    memset(&reg, 0, sizeof(struct em_registers));
    reg.va = 440;
    reg.vb = 438;
    reg.vc = 430;
    
    // TODO 1: Register handler sig for SIGINT and SIGPIPE
signal_register(SIGINT, sig, NULL, NULL);
signal_register(SIGPIPE, sig, NULL, NULL);

libcount = get_lib_count();
    // TODO 2: Get the count of lib*.so files using pipe
    if (libcount > 0)
    {
        printf("Library count = %d\n", libcount);
    }

shm_addr = shm_allocate(KEY, shm_size, IPC_CREAT | 0666, &shm_id, NULL);
	// TODO 9: Allocate the shared memory using shm_allocate
    printf("Shared memory attached at address %p\n", shm_addr);

//sem_id = binary_semaphore_allocate(KEY, IPC_CREAT | 0666);
    // TODO 10: Allocate the binary semaphore using binary_semaphore_allocate
    printf("Semaphore created with id: %d\n", sem_id);

    // TODO 11: Initialize the binary semaphore with binary_semaphore_set
//binary_semaphore_set(sem_id);
    
    // TODO 3: Create the FIFO
mkfifo(FIFO_NAME, 0666);

	// TODO 16: Open the socket using open_socket, instead of creating the FIFO
//  sock_fd = open_socket(ip_addr);
    
    printf("Waiting for readers ...\n");
// eth_fd = get_socket(sock_fd, remote_ip);
	// TODO 17: Replace opening FIFO with getting the client socket using get_socket assign it to eth_fd
fd = open(FIFO_NAME, O_WRONLY);
    // TODO 4: Open the FIFO
	printf("Got a reader - Sending registers\n");

//binary_semaphore_get(sem_id);
	// TODO 12: Get the semaphore using binary_semaphore_get
    while (1) 
    {
        // TODO 13: Synchronize the access to shared memory using semaphore and
		// Copy the EM registers from the shared memory
//         binary_semaphore_get(sem_id);
	memcpy(&reg, shm_addr, sizeof(struct em_registers));
//	binary_semaphore_release(sem_id);

		// TODO 18: Write into the socket by suing write_eth instead of writing into the FIFO
	//  write_eth(eth_fd, &reg, sizeof(struct em_registers));

        // TODO 5: Write EM Registers (struct em_registers) to the FIFO
        write(fd, &reg, sizeof(struct em_registers));
 
        printf("Sent shared registers\n");
        sleep(5);
    }
	// TODO 19: Comment the below line
   // close(fd);

    return 0;
} 
*/

//  stage 6 

#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include <sys/shm.h>

#include "sig.h"
#include "em_registers.h"
#include "sem.h"
#include "sock.h"

#define KEY       0x12345
#define PORT_NUM  2000

void sig(int signum)
{
    printf("Received signal %d\n", signum);
}

/* Shared memory helper */
void *shm_allocate(key_t key, size_t shm_size,
                   int flags, int *shm_id)
{
    void *addr;

    *shm_id = shmget(key, shm_size, flags);
    if (*shm_id < 0)
    {
        perror("shmget");
        return NULL;
    }

    addr = shmat(*shm_id, NULL, 0);
    if (addr == (void *)-1)
    {
        perror("shmat");
        return NULL;
    }

    return addr;
}

int main(int argc, char *argv[])
{
    int shm_id, sem_id;
    char *shm_addr;
    struct em_registers reg;

    int sock_fd, eth_fd;
    char remote_ip[16];

    if (argc != 2)
    {
        printf("Usage: %s <server-ip>\n", argv[0]);
        return 1;
    }

    /* Signal handling */
    signal_register(SIGINT, sig, NULL, NULL);
    signal_register(SIGPIPE, sig, NULL, NULL);

    /* Shared memory */
    shm_addr = shm_allocate(KEY,
                            sizeof(struct em_registers),
                            IPC_CREAT | 0666,
                            &shm_id);
    printf("Shared memory attached at %p\n", shm_addr);

    /* Semaphore */
    sem_id = binary_semaphore_allocate(KEY, IPC_CREAT | 0666);
    binary_semaphore_set(sem_id);

    /* Open server socket */
    sock_fd = open_socket(argv[1], PORT_NUM);
    printf("Server listening on %s:%d\n", argv[1], PORT_NUM);

    /* Accept client */
    eth_fd = get_socket(sock_fd, remote_ip);
    printf("Client connected from %s\n", remote_ip);

    /* Main loop */
    while (1)
    {
        binary_semaphore_wait(sem_id);
        memcpy(&reg, shm_addr, sizeof(struct em_registers));
        binary_semaphore_post(sem_id);

        write_eth(eth_fd, &reg, sizeof(struct em_registers));
        printf("Sent: Va=%u Vb=%u Vc=%u\n",
               reg.va, reg.vb, reg.vc);

        sleep(5);
    }

    return 0;
}

