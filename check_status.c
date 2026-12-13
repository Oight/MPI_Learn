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
    int number_amount;

    // 生产随机种子
    srand(time(NULL));
    // 生产随机数， 强制转型为float 避免结果永远为0，然后乘MAX_NUMBER得到最终的随机数
    number_amount = (rand() / (float)RAND_MAX) * MAX_NUMBER;

    if (world_rank == 0) {
        MPI_Send(numbers, number_amount, MPI_INT, 1, 0, MPI_COMM_WORLD);
        printf("0 send %d numbers to 1 \n", number_amount);
    } else if (world_rank == 1) {
        // 声明status
        MPI_Status status;
        MPI_Recv(numbers, MAX_NUMBER, MPI_INT, 0, 0, MPI_COMM_WORLD, &status);
        // 获取真正发送的数量
        // 这里MPI_Get_count 在 MPI_Recv 后面是因为必须先获取到status
        MPI_Get_count(&status, MPI_INT, &number_amount);
        printf("1 recived %d numbers from 0. Message = %d, tag = %d\n", number_amount, status.MPI_SOURCE, status.MPI_TAG);
    }

    // 用于确保所有进程执行完毕
    MPI_Barrier(MPI_COMM_WORLD);
    MPI_Finalize();
    return 0;
}
