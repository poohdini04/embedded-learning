# 实验一｜SPSC 环形缓冲

**目标**是用固定数组实现先进先出。生产者推进 `head`，消费者推进 `tail`。当前约定环有 8 个槽，留一个槽区分空和满，可存 7 个字节。

## 在 WSL 构建

在 `/mnt/c/embedded-learning/Day04` 执行下面三条命令。

```bash
cmake -S Exp01_Ring_Buffer -B build/wsl-exp01 -DCMAKE_BUILD_TYPE=Debug
cmake --build build/wsl-exp01
ctest --test-dir build/wsl-exp01 --output-on-failure
```

第一项验收检查空环能否接收第一个字节。[ring_buffer.c](core/src/ring_buffer.c) 的 `push` 当前返回 `RING_BUFFER_TODO`，所以这个用例起步时是红灯。

## 怎么写

1. 先在纸上画出 8 个槽。两个索引重合时环为空；从 `head` 往前走一格会撞到 `tail` 时环满。索引抵达数组末尾后回到 0。
2. 先写单字节 `push`。检查是否满，写入当前生产位置，最后推进 `head`。满时返回 `FULL`，保持队列原样。
3. 再写单字节 `pop`。空时返回 `EMPTY`，有数据才写入输出参数和推进 `tail`。加一个写入两个字节再依次取出的用例，核对先进先出。
4. 最后写批量 `write` 和 `read`，复用单字节操作。写不完或读不完时返回实际数量。长度为 0 时保留队列状态，允许数据指针为空。

在 [host_test/main.c](host_test/main.c) 增加空读、FIFO、填满后拒绝、索引跨末尾、批量部分传输、零长度等检查。先在单线程跑通。接入 ISR 和主循环时，由调用者保证共享访问的同步；UART 实验会复用 Day 03 的短临界区。
