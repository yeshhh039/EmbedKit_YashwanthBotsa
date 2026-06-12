#include <stdio.h>
#include <stdint.h>

#define BUFFER_SIZE 8

typedef struct
{
    uint8_t data[BUFFER_SIZE];
    int head;
    int tail;
    int count;
} RingBuffer;

/* initialize buffer */
void initBuffer(RingBuffer *rb)
{
    rb->head = 0;
    rb->tail = 0;
    rb->count = 0;
}

/* check if buffer is full */
int isFull(RingBuffer *rb)
{
    if (rb->count == BUFFER_SIZE)
        return 1;
    return 0;
}

/* check if buffer is empty */
int isEmpty(RingBuffer *rb)
{
    if (rb->count == 0)
        return 1;
    return 0;
}

/* return current number of elements */
int getCount(RingBuffer *rb)
{
    return rb->count;
}

/* write one byte into buffer */
int writeBuffer(RingBuffer *rb, uint8_t value)
{
    if (isFull(rb))
        return 0;

    rb->data[rb->head] = value;

    /* buffer size is 8, so &7 works same as %8 */
    rb->head = (rb->head + 1) & (BUFFER_SIZE - 1);

    rb->count++;

    return 1;
}

/* read one byte from buffer */
int readBuffer(RingBuffer *rb, uint8_t *value)
{
    if (isEmpty(rb))
        return 0;

    *value = rb->data[rb->tail];

    rb->tail = (rb->tail + 1) & (BUFFER_SIZE - 1);

    rb->count--;

    return 1;
}

int main()
{
    RingBuffer rb;
    uint8_t x;
    int i;

    initBuffer(&rb);

    uint8_t arr[8] = {0x41, 0x42, 0x43, 0x44,
                      0x45, 0x46, 0x47, 0x48};

    /* write first 8 bytes */
    for(i = 0; i < 8; i++)
    {
        if(writeBuffer(&rb, arr[i]))
        {
            printf("[WRITE] 0x%02X -> OK (count=%d)",
                    arr[i], getCount(&rb));

            if(isFull(&rb))
                printf(" FULL");

            printf("\n");
        }
    }

    /* try one more write */
    if(!writeBuffer(&rb, 0x99))
    {
        printf("[WRITE] 0x99 -> FAIL (buffer full)\n");
    }

    /* read 3 bytes */
    for(i = 0; i < 3; i++)
    {
        if(readBuffer(&rb, &x))
        {
            printf("[READ] -> 0x%02X (count=%d)\n",
                    x, getCount(&rb));
        }
    }

    /* write 3 new bytes */
    writeBuffer(&rb, 0x49);
    printf("[WRITE] 0x49 -> OK (count=%d)\n", getCount(&rb));

    writeBuffer(&rb, 0x4A);
    printf("[WRITE] 0x4A -> OK (count=%d)\n", getCount(&rb));

    writeBuffer(&rb, 0x4B);
    printf("[WRITE] 0x4B -> OK (count=%d)\n", getCount(&rb));

    /* read remaining bytes */
    while(!isEmpty(&rb))
    {
        readBuffer(&rb, &x);
        printf("[READ] -> 0x%02X (count=%d)\n",
                x, getCount(&rb));
    }

    /* try reading from empty buffer */
    if(!readBuffer(&rb, &x))
    {
        printf("[READ] (empty) -> FAIL (buffer empty)\n");
    }

    return 0;
}
