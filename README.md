# MPI_Learn
本仓库用来记录学习MPI时的练习代码

## 如何运行
### 安装 OpenMPI

```bash
// ArchLinux:
sudo pacman -S openmpi

// Debian
sudo apt update
sudo apt install openmpi-bin openmpi-common libopenmpi-dev
```

### 运行

```bash
// 编译：
// 如果是.c文件：
mpicc program_name.c -o program
// 如果是.cc 或.cpp 文件：
mpicxx program_name.cc -o program 
或
mpic++ program_name.cpp -o program

// 运行：
mpirun -np 核心数 program
```

## 致谢

参考[mpitutorial](https://mpitutorial.com/)和其[仓库](https://github.com/mpitutorial/mpitutorial/)学习

感谢**Wes Kendall**的宝贵教程
