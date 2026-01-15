

#include <stdio.h>
#include <sys/ipc.h>
#include <sys/sem.h>
#include <sys/shm.h>
#include <sys/stat.h>
#include <sys/types.h>

/* TODO 1: Obtain a binary semaphore id, allocating if necessary */
int binary_semaphore_allocate(key_t key, int sem_flags)
{
    int semid;
    semid = semget(key, 1, sem_flags | IPC_CREAT);
    return semid;
}

/* TODO 2: Deallocate a binary semaphore */
int binary_semaphore_deallocate(int semid)
{
    return semctl(semid, 0, IPC_RMID);
}

/* TODO 3: Obtain a pre-existing binary semaphore */
int binary_semaphore_get(key_t key, int sem_flags)
{
    return semget(key, 1, sem_flags);
}

/* TODO 4: Initialize a binary semaphore with a value of 1 */
int binary_semaphore_set(int semid)
{
    union semun
    {
        int val;
    } argument;

    argument.val = 1;
    return semctl(semid, 0, SETVAL, argument);
}

/* TODO 5: Wait for the binary semaphore (lock) */
int binary_semaphore_wait(int semid)
{
    struct sembuf operations[1];

    operations[0].sem_num = 0;
    operations[0].sem_op  = -1;
    operations[0].sem_flg = SEM_UNDO;

    return semop(semid, operations, 1);
}

/* TODO 6: Post to a binary semaphore (unlock) */
int binary_semaphore_post(int semid)
{
    struct sembuf operations[1];

    operations[0].sem_num = 0;
    operations[0].sem_op  = 1;
    operations[0].sem_flg = SEM_UNDO;

    return semop(semid, operations, 1);

}
