#include <cstdio>
#include <cstdlib>
#include <mpi.h>
#include <vector>
#include <time.h>

// walker结构体
typedef struct {
    int location; // 游走器当前所在位置
    int num_steps_left_in_walk; // 游走器到子域边界的距离
} Walker;

// 将整个域分为多个子域
void decompose_domain(int domain_size, int world_rank, int world_size, int* subdomain_start, int* subdomain_size) {
    // 这里假设域的大小一定比核心数大
    if (world_size > domain_size) {
        MPI_Abort(MPI_COMM_WORLD, 1);
    }

    *subdomain_start = domain_size / world_size * world_rank; // 子域名的起点
    *subdomain_size = domain_size / world_size; //将整个域分割为大小相等的子域
    // 如果无法均分，将剩余的位置分给最后一个子域
    if (world_rank == world_size - 1) {
        *subdomain_size += domain_size % world_size;
    }
}

// 初始化游走器
void initialize_walkers(int num_walkers_per_proc, int max_walk_size, int subdomain_start, std::vector<Walker>* incoming_walkers) {
    Walker walker;

    // 生成 num_walkers_per_proc 个 walker 初始化后放进 incoming_walkers
    for (int i = 0; i < num_walkers_per_proc; i++) {
        walker.location = subdomain_start;
        walker.num_steps_left_in_walk = (rand() / (float)RAND_MAX) * max_walk_size;
        incoming_walkers->push_back(walker);
    }
}

// 定义游走器行为
void walk(Walker* walker, int subdomain_start, int subdomain_size, int domain_size, std::vector<Walker>* outgoing_walkers) {

    while (walker->num_steps_left_in_walk > 0) {
        // 判断游走器是否跨域
        if (walker->location == subdomain_start + subdomain_size) {
            // 游走器的值如果等于整个域的大小则将游走器值置零形成回环
            if(walker->location == domain_size) {
                walker->location = 0;
            }
            outgoing_walkers->push_back(*walker); // 将跨域的walker放进outgoing_walkers里，准备交给其他进程
            break;
        } else { // 没跨域的就加加减减
            walker->num_steps_left_in_walk--;
            walker->location++;
        }
    }
}

// 将跨域的walker发送给其他进程
void send_outgoing_walkers(std::vector<Walker>* outgoing_walkers, int world_rank, int world_size) {
    MPI_Send((void*)outgoing_walkers->data(), outgoing_walkers->size() * sizeof(Walker), MPI_BYTE, (world_rank + 1) % world_size, 0 ,MPI_COMM_WORLD);
    outgoing_walkers->clear();
}

// 接收其他进程发过来的walker
void recive_incoming_walkers(std::vector<Walker>* incoming_walkers, int world_rank, int world_size) {
    MPI_Status status;
    int incoming_rank = (world_rank == 0) ? world_size -1 : world_rank - 1; // 发过来的应该分配给第几个子域
    MPI_Probe(incoming_rank, 0, MPI_COMM_WORLD, &status);
    int incoming_walker_size; // 发过来的walker数量
    MPI_Get_count(&status, MPI_BYTE, &incoming_walker_size);
    incoming_walkers->resize(incoming_walker_size / sizeof(Walker));
    MPI_Recv((void*)incoming_walkers->data(), incoming_walker_size, MPI_BYTE, incoming_rank, 0, MPI_COMM_WORLD, MPI_STATUS_IGNORE);
}

int main(int argc, char** argv) {
    int domain_size; // 整个域的大小
    int max_walk_size; // 最大walker数量
    int num_walkers_per_proc; // 每个进程拥有的walker数量

    if (argc < 4) {
        fprintf(stderr, "Usage: %s random_walk domain_size max_walk_size num_walkers_per_proc\n", argv[0]);
        return 1;
    }

    // 将输入字符转成int
    domain_size = atoi(argv[1]);
    max_walk_size = atoi(argv[2]);
    num_walkers_per_proc = atoi(argv[3]);

    MPI_Init(NULL, NULL);

    int world_rank;
    MPI_Comm_rank(MPI_COMM_WORLD, &world_rank);

    int world_size;
    MPI_Comm_size(MPI_COMM_WORLD, &world_size);

    srand(time(NULL));
    int subdomain_start, subdomain_size;
    std::vector<Walker> incoming_walkers, outgoing_walkers;

    // 划分子域
    decompose_domain(domain_size, world_rank, world_size, &subdomain_start, &subdomain_size);

    // 初始化游走器
    initialize_walkers(num_walkers_per_proc, max_walk_size, subdomain_start, &incoming_walkers);
    printf("Process %d initiated %d walkers in subdomain %d - %d\n", world_rank, num_walkers_per_proc, subdomain_start, subdomain_start + subdomain_size - 1);

    // 估算需要跨域传输的最大值
    int maximum_sends_recv = max_walk_size / (domain_size / world_size) + 1;
    for (int m = 0; m < maximum_sends_recv; m++) {
        for (int i = 0; i < incoming_walkers.size(); i++) {
            walk(&incoming_walkers[i], subdomain_start, subdomain_size, domain_size, &outgoing_walkers);
        }
        printf("Process %d sending %d outgoing walkers to process %d\n", world_rank, (int)outgoing_walkers.size(), (world_rank + 1) % world_size);

        // 偶数进程先发再收，奇数进程先收再发，防止死锁
        if (world_rank % 2 == 0) {
            send_outgoing_walkers(&outgoing_walkers, world_rank, world_size);
            recive_incoming_walkers(&incoming_walkers, world_rank, world_size);
        } else {
            recive_incoming_walkers(&incoming_walkers, world_rank, world_size);
            send_outgoing_walkers(&outgoing_walkers, world_rank, world_size);
        }

        printf("Process %d received %d incoming walkers\n", world_rank, (int)incoming_walkers.size());
    }

    printf("Process %d done\n", world_rank);

    MPI_Finalize();
    return 0;
}
