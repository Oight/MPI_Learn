#include <mpi.h>
#include <stdio.h>
#include <stdlib.h>

int main(int argc, char** argv) {
    MPI_Init(NULL, NULL);

    int world_rank;
    MPI_Comm_rank(MPI_COMM_WORLD, &world_rank);

    int world_size;
    MPI_Comm_size(MPI_COMM_WORLD, &world_size);

    // printf("最初的world_rank是: %d\n", world_rank);

    int token;
    if (world_rank != 0) {
        MPI_Recv(&token, 1, MPI_INT, world_rank - 1, 0, MPI_COMM_WORLD, MPI_STATUS_IGNORE);
        printf("Process %d received the token %d from process %d\n", world_rank, token, world_rank - 1);
    } else {
        token = -1;
    }

    MPI_Send(&token, 1, MPI_INT,  (world_rank + 1) % world_size, 0, MPI_COMM_WORLD);
    // printf("每次 world_rank 的变化： %d\n", world_rank);
    // printf("world_size 的变化： %d\n", world_size);

    if (world_rank == 0) {
        MPI_Recv(&token, 1, MPI_INT, world_size - 1, 0, MPI_COMM_WORLD, MPI_STATUS_IGNORE);
        printf("Process %d received token %d from process %d\n",
                   world_rank, token, world_size - 1);
    }

    MPI_Finalize();
}
// 有趣的是，加入上面的print语句，会由于操作系统介入导致输出顺序错乱
