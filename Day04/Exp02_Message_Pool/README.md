# 实验二｜固定大小消息池

**目标**是从 4 个预分配消息块中借出和归还槽位。每块能容纳 32 字节载荷。通过槽位编号传递消息的所有权。

## 在 WSL 构建

在 `/mnt/c/embedded-learning/Day04` 执行下面三条命令。

```bash
cmake -S Exp02_Message_Pool -B build/wsl-exp02 -DCMAKE_BUILD_TYPE=Debug
cmake --build build/wsl-exp02
ctest --test-dir build/wsl-exp02 --output-on-failure
```

起步测试要求空池能借出第一块。[message_pool.c](core/src/message_pool.c) 的 `acquire` 当前返回 `MESSAGE_POOL_TODO`，用例会在你写好借出步骤后通过。

## 怎么写

1. 用 `in_use_mask` 的低 4 位表示 4 个槽的状态。先写 `acquire`，寻找空闲位、标为占用、把槽号交给调用者。成功时将这块消息的长度清零。
2. 写 `get`。先验证槽号在范围内，再检查是否已借出。有效时返回消息地址，其他情况返回空指针。
3. 写 `release`。先检查槽号，再检查占用位；给非法编号、已归还和正常归还分别返回状态。先验证再做位运算。
4. 在 [host_test/main.c](host_test/main.c) 测满池耗尽、借出编号唯一、合法取块、非法槽号、重复释放、释放后重借。
5. 画出所有权流向。发送者借块并填数据，消费者完成使用后归还。归还后原持有者停止访问。借出和还回先在单线程验证。

这个实验练的是固定内存与所有权。UART 实验先用字节环跑通，再根据消息边界决定是否把消息池接入。
