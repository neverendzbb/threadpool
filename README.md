# 线程池项目

这是一个基于 C++ 实现的轻量级线程池示例项目，用于演示如何使用线程池提交任务、并发执行并获取结果。

## 项目结构

- `th.h` - 线程池类实现
- `thtest.cpp` - 线程池测试程序

## 功能亮点

- 使用 `std::thread` 创建固定数量的工作线程
- 任务通过 `addtask(...)` 提交到线程池，并返回 `std::future`
- 线程安全任务队列，使用 `std::mutex` + `std::condition_variable`
- 线程池析构时自动停止并等待所有线程退出
- 支持任意可调用对象作为任务

## 主要类

### `threadpool`

- `threadpool(size_t t)`
  - 创建 `t` 个工作线程
- `addtask(T&& atask, A&&... a)`
  - 提交任务并返回 `std::future<ReturnType>`
- `~threadpool()`
  - 通知所有线程停止，并等待它们完成

## 编译与运行

建议使用支持 C++11 或更高版本的编译器，例如 `g++`。

```bash
g++ -Wall -Wextra -std=c++11 thtest.cpp -o thtest.exe
./thtest.exe
```

## 示例说明

`thtest.cpp` 中演示了以下过程：

1. 创建一个包含 4 个线程的线程池。
2. 提交 8 个任务，每个任务打印 `hello i`，休眠 1 秒，然后打印 `world i`。
3. 使用 `std::future` 等待任务完成并获取返回结果。
4. 输出每个任务的执行结果。

## 运行效果

程序运行后，你会看到类似以下输出：

```text
hello 0
hello 1
hello 2
hello 3
world 0
world 1
world 2
world 3
hello 4
...
Result: 0
Result: 1
...
```

## 后续改进建议

- 支持动态调整线程池大小
- 支持任务优先级队列
- 添加任务取消功能
- 更完善的异常处理

---
