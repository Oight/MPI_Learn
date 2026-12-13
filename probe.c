#include <mpi.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main(int argc, char** argv) {

    MPI_Init(NULL, NULL);

    int world_rank;
    MPI_Comm_rank(MPI_COMM_WORLD, &world_rank);

    int world_size;
    MPI_Comm_size(MPI_COMM_WORLD, &world_size);

    const int MAX_NUMBER = 100;
    int numbers[MAX_NUMBER];
    srand(time(NULL));
    int number_amount = (rand() / (float)RAND_MAX) * MAX_NUMBER;

    if (world_rank == 0) {
        MPI_Send(numbers, number_amount, MPI_INT, 1, 0, MPI_COMM_WORLD);
        printf("0 send %d number to 1 \n", number_amount);
    } else if (world_rank == 1) {
        MPI_Status status;

        // 提前获取发送的具体数量
        MPI_Probe(0, 0, MPI_COMM_WORLD, &status);

        MPI_Get_count(&status, MPI_INT, &number_amount);
        //开辟刚好足够的空间用来存放发送过来的数据
        int* number_buf = (int*) malloc(sizeof(int) * number_amount);

        MPI_Recv(number_buf, number_amount, MPI_INT, 0, 0, MPI_COMM_WORLD, MPI_STATUS_IGNORE);
        printf("1 recieved %d numbers from 0.\n", number_amount);
        // 释放内存
        free(number_buf);
    }

    MPI_Barrier(MPI_COMM_WORLD);
    MPI_Finalize();
    return 0;
}
