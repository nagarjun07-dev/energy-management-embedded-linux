/*#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>
#include <unistd.h>
#include <sys/shm.h>
#include <sys/types.h>
#include <pthread.h>
#include <semaphore.h>

#include "sem.h"
#include "em_registers.h"

#define KEY 0x12345 // Would retrieve the same if not detached

#define max(a, b) (a > b)? a: b
#define MAX_VOLTAGE 440
#define MIN_VOLTAGE 420
#define MIN_CURRENT 50
#define MAX_CURRENT 70
#define MAX_KW      100
#define MIN_KW      80
#define VOLT_TH     445
#define MAX_FREQ    62
#define MIN_FREQ    45

#define MAX_SIZE    4

static pthread_mutex_t mutex;
static pthread_mutex_t mutex_max;
static pthread_cond_t count_threshold_cv;
static sem_t sem;
static int count = 0, i_avg[MAX_SIZE], v_avg[MAX_SIZE];

void *calc_avg_max(void *arg)
{
    int sumi = 0, sumv = 0, i;
    struct em_registers *reg;

    if (arg == NULL)
    {
        printf("Invalid arg\n");
        return NULL;
    }
    reg = arg;

    while (1)
    {
        // TODO 18: Take the appropriate lock to safely read max registers
        // TODO 19: Wait for the conditional signal for calc_max thread
        for (i = 0; i < MAX_SIZE; i++)
        {
            sumi += i_avg[i];
            sumv += v_avg[i];
        }
        count = 0;

        // TODO 20: Take the appropriate lock to update the avg_max registers
        reg->i_avg_max = sumi / MAX_SIZE;
        reg->vavg_max = sumv / MAX_SIZE;
        printf("I Avg Max = %d, V Avg Max = %d\n", reg->i_avg_max, reg->vavg_max);
        sumi = sumv = 0;
    }
    return NULL;
}
 
void *calc_max(void *arg)
{
    struct em_registers *reg;

    if (arg == NULL)
    {
        printf("Argument is null\n");
        return NULL;
    }
    reg = arg;

    while (1)
    {
        // TODO 15: Wait for the registers to be updated
        // TODO 16: Get the appropriate mutex to safely read the registers
        reg->ia_max = max(reg->ia_max, reg->ia);
        reg->ib_max = max(reg->ib_max, reg->ib);
        reg->ic_max = max(reg->ic_max, reg->ic);
        reg->va_max = max(reg->va_max, reg->va);
        reg->vb_max = max(reg->vb_max, reg->vb);
        reg->vc_max = max(reg->vc_max, reg->vc);
        printf("Max so far is\n");
        printf("Va Max = %u, Vb Max = %u, Vc Max = %u\n", reg->va_max, reg->vb_max, reg->vc_max);
        printf("Ia Max = %u, Ib Max = %u, Ic Max = %u\n", reg->ia_max, reg->ib_max, reg->ic_max);
		if (count < MAX_SIZE)
		{
			i_avg[count] = reg->ia_max;
			v_avg[count] = reg->va_max;
		}
        count++;
		sleep(2);
        // TODO 17: Notify the calc_avg_max thread when count reaches 4
    }
    return NULL;
}

// TODO 9: Update the signature as thread requirement
void update_registers(struct em_registers *regs)
{
    struct em_registers *reg;
    if (regs == NULL)
    {
        printf("Invalid argument\n");
        return;
    }
    reg = regs;
	// TODO 9A: Uncomment the below for thread to run forever
    //while (1)
    {
        srand(time(0));
        // TODO 13: Use appropriate mechanism to synchronize the access to registers
        reg->va = (rand() % (MAX_VOLTAGE - MIN_VOLTAGE + 1)) + MIN_VOLTAGE;
        reg->vb = (rand() % (MAX_VOLTAGE - MIN_VOLTAGE + 1)) + MIN_VOLTAGE;
        reg->vc = (rand() % (MAX_VOLTAGE - MIN_VOLTAGE + 1)) + MIN_VOLTAGE;
        reg->freq = (rand() % (MAX_FREQ - MAX_FREQ + 1)) + MIN_FREQ;
        reg->ia = (rand() % (MAX_CURRENT - MIN_CURRENT + 1)) + MIN_CURRENT;
        reg->ib = (rand() % (MAX_CURRENT - MIN_CURRENT + 1)) + MIN_CURRENT;
        reg->ic = (rand() % (MAX_CURRENT - MIN_CURRENT + 1)) + MIN_CURRENT;
        reg->kw_a = (rand() % (MAX_KW - MIN_KW + 1)) + MIN_KW;
        reg->kw_b = (rand() % (MAX_KW - MIN_KW + 1)) + MIN_KW;
        reg->kw_c = (rand() % (MAX_KW - MIN_KW + 1)) + MIN_KW;
        reg->va_th = VOLT_TH;
        reg->vb_th = VOLT_TH;
        reg->vc_th = VOLT_TH;
        // TODO 14: Notify calc_max thread of this update
        sleep(5);
    }
}

void update_shm(struct em_registers *reg, int sem_id, char *shm_addr)
{
    while (1) 
    {
        // TODO 8: Remove from here and convert into thread
        update_registers(reg);
		// TODO 5A: Acquire the semaphore & update the shared memory
		// TODO 5B: Release the semaphore after updating the shared memory

        printf("Updated...\n");
        sleep(5);
    }
}

void *shm_allocate(key_t key, size_t shm_size,
        int flags, int *shm_id, void *addr)
{
    // TODO 2: Get and attach the shared memory
    printf("The segment id: %d (0x%X)\n", *shm_id, *shm_id);

	// TODO 2A Attach the shared memory segment and return the pointer to it
    return NULL;
}

int main()
{
    int shm_id;
    char *shm_addr = NULL;
    struct em_registers reg = {0};
    const int shm_size = sizeof(struct em_registers);
    int sem_id;
    pthread_t update_thid, calc_max_thid;

    // TODO 1: Allocate the shared memory segment
    printf("Shared memory attached at address %p\n", shm_addr);

    // TODO 3: Allocate the binary semaphore
    printf("Semaphore created with id: %d\n", sem_id);

    // TODO 4: Initialize the binary semaphore

    // TODO 10: Create the threads for update_registers & calc_max

    // TODO 12: Create the thread for calc_avg_max

    update_shm(&reg, sem_id, shm_addr);

    // TODO 11: Join the threads

    // TODO 6: Detach the shared memory segment
    printf("Shared memory detached\n");
    // TODO 7: Deallocate the shared memory segment

    return 0;
} 


#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>
#include <unistd.h>
#include <sys/shm.h>
#include <sys/types.h>
#include <pthread.h>
#include <semaphore.h>

#include "sem.h"
#include "em_registers.h"

#define KEY 0x12345

void update_registers(struct em_registers *regs)
{
    if (regs == NULL)
    {
        printf("Invalid argument\n");
        return;
    }

    srand(time(0));

    regs->va = (rand() % 21) + 420;
    regs->vb = (rand() % 21) + 420;
    regs->vc = (rand() % 21) + 420;
}

void update_shm(struct em_registers *reg, int sem_id, char *shm_addr)
{
    while (1)
    {
        update_registers(reg);

        // TODO 5A: Acquire the semaphore & update the shared memory
        binary_semaphore_wait(sem_id);
        memcpy(shm_addr, reg, sizeof(struct em_registers));
        // TODO 5B: Release the semaphore after updating the shared memory
        binary_semaphore_post(sem_id);

        printf("Updated registers in shared memory\n");
        sleep(5);
    }
}

void *shm_allocate(key_t key, size_t shm_size,
        int flags, int *shm_id, void *addr)
{
    // TODO 2: Get the shared memory
    *shm_id = shmget(key, shm_size, flags);
    printf("The segment id: %d (0x%X)\n", *shm_id, *shm_id);

    // TODO 2A: Attach the shared memory segment
    addr = shmat(*shm_id, NULL, 0);
    return addr;
}

int main()
{
    int shm_id;
    char *shm_addr = NULL;
    struct em_registers reg = {0};
    const int shm_size = sizeof(struct em_registers);
    int sem_id;

    // TODO 1: Allocate the shared memory segment
    shm_addr = shm_allocate(KEY, shm_size, IPC_CREAT | 0666, &shm_id, NULL);
    printf("Shared memory attached at address %p\n", shm_addr);

    // TODO 3: Allocate the binary semaphore
    sem_id = binary_semaphore_allocate(KEY, IPC_CREAT | 0666);
    printf("Semaphore created with id: %d\n", sem_id);

    // TODO 4: Initialize the binary semaphore
    binary_semaphore_set(sem_id);

    update_shm(&reg, sem_id, shm_addr);

    // TODO 6: Detach the shared memory segment
    shmdt(shm_addr);
    printf("Shared memory detached\n");

    // TODO 7: Deallocate the shared memory segment
    shmctl(shm_id, IPC_RMID, NULL);

    return 0;
} */


#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>
#include <unistd.h>
#include <sys/shm.h>
#include <sys/types.h>
#include <pthread.h>

#include "em_registers.h"

#define KEY 0x12345
#define MAX_VOLTAGE 440
#define MIN_VOLTAGE 420
#define MAX_SIZE 4
#define max(a,b) ((a) > (b) ? (a) : (b))

/* ---------- Synchronization objects ---------- */
static pthread_mutex_t reg_mutex = PTHREAD_MUTEX_INITIALIZER;
static pthread_mutex_t avg_mutex = PTHREAD_MUTEX_INITIALIZER;
static pthread_cond_t  cond_update = PTHREAD_COND_INITIALIZER;

static int count = 0;
static int v_avg[MAX_SIZE];

/* ---------- Thread 1: Update Registers ---------- */
void *update_registers(void *arg)
{
    struct em_registers *reg = arg;
    srand(time(NULL));

    while (1)
    {
        pthread_mutex_lock(&reg_mutex);

        reg->va = (rand() % (MAX_VOLTAGE - MIN_VOLTAGE + 1)) + MIN_VOLTAGE;
        reg->vb = (rand() % (MAX_VOLTAGE - MIN_VOLTAGE + 1)) + MIN_VOLTAGE;
        reg->vc = (rand() % (MAX_VOLTAGE - MIN_VOLTAGE + 1)) + MIN_VOLTAGE;

        printf("Updated: Va=%u Vb=%u Vc=%u\n",
               reg->va, reg->vb, reg->vc);

        pthread_cond_signal(&cond_update);
        pthread_mutex_unlock(&reg_mutex);

        sleep(2);
    }
    return NULL;
}

/* ---------- Thread 2: Calculate Max ---------- */
void *calc_max(void *arg)
{
    struct em_registers *reg = arg;

    while (1)
    {
        pthread_mutex_lock(&reg_mutex);
        pthread_cond_wait(&cond_update, &reg_mutex);

        reg->va_max = max(reg->va_max, reg->va);
        reg->vb_max = max(reg->vb_max, reg->vb);
        reg->vc_max = max(reg->vc_max, reg->vc);

        printf("MAX: Va_max=%u Vb_max=%u Vc_max=%u\n",
               reg->va_max, reg->vb_max, reg->vc_max);

        if (count < MAX_SIZE)
            v_avg[count++] = reg->va_max;

        if (count == MAX_SIZE)
            pthread_cond_signal(&cond_update);

        pthread_mutex_unlock(&reg_mutex);
        sleep(2);
    }
    return NULL;
}

/* ---------- Thread 3: Calculate Average of Max ---------- */
void *calc_avg_max(void *arg)
{
    struct em_registers *reg = arg;
    int sum = 0;

    while (1)
    {
        pthread_mutex_lock(&avg_mutex);
        pthread_cond_wait(&cond_update, &avg_mutex);

        for (int i = 0; i < MAX_SIZE; i++)
            sum += v_avg[i];

        reg->vavg_max = sum / MAX_SIZE;
        printf("V Avg Max = %u\n", reg->vavg_max);

        count = 0;
        sum = 0;

        pthread_mutex_unlock(&avg_mutex);
    }
    return NULL;
}

/* ---------- Shared Memory ---------- */
void *shm_allocate(key_t key, size_t size, int flags, int *shm_id)
{
    *shm_id = shmget(key, size, flags);
    return shmat(*shm_id, NULL, 0);
}

int main()
{
    int shm_id;
    char *shm_addr;
    struct em_registers *reg;

    pthread_t th_update, th_max, th_avg;

    shm_addr = shm_allocate(KEY, sizeof(struct em_registers),
                            IPC_CREAT | 0666, &shm_id);

    reg = (struct em_registers *)shm_addr;
    memset(reg, 0, sizeof(struct em_registers));

    pthread_create(&th_update, NULL, update_registers, reg);
    pthread_create(&th_max, NULL, calc_max, reg);
    pthread_create(&th_avg, NULL, calc_avg_max, reg);

    pthread_join(th_update, NULL);
    pthread_join(th_max, NULL);
    pthread_join(th_avg, NULL);

    return 0;
}


