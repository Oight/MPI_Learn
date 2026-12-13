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
mpicc program_name.c -o program

// 运行：

mpirun -np 核心数 program
```

## 致谢

参考[mpitutorial](https://mpitutorial.com/)和其[仓库](https://github.com/mpitutorial/mpitutorial/)学习

感谢**Wes Kendall**的宝贵教程
