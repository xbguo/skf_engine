# skf_utility

基于 **GMT 0016** 标准的国密智能卡（UKey）开发辅助组件。

---

## 项目结构

```
skf_utility/
├── include/              # 公共头文件（GMT_0016 类型定义、函数原型）
├── skf_wrapper/          # SKF 动态库封装（核心模块）
├── skf_engine/           # OpenSSL Engine 实现（开发中）
├── skf_card/             # 虚拟智能卡（规划中）
├── test/                 # 测试程序
└── CMakeLists.txt
```

## 功能模块

| 模块 | 状态 | 说明 |
|------|------|------|
| **skf_wrapper** | ✅ 可用 | 对厂商 SKF 共享库的轻量封装，动态加载 + 函数转发 |
| **skf_engine** | 🔧 开发中 | 基于 skf_wrapper 实现 OpenSSL Engine，类似 PKCS#11 |
| **skf_card** | 📋 规划中 | 纯软件实现的虚拟智能卡，方便开发调试 |

### skf_wrapper 做了什么

国密智能卡厂商通常直接提供 SKF 库的共享库（`.dll` 或 `.so`）。使用原生 SKF 库需要：

1. 自己定义 GMT_0016 规定的所有类型、结构体、函数原型
2. 动态加载 SKF 库
3. 通过 `GetProcAddress` / `dlsym` 逐个查找函数地址并转换为函数指针
4. 通过函数指针调用

`skf_wrapper` 帮你完成了这些工作：

- 定义好 GMT_0016 标准的全部类型、结构体和函数原型
- 提供 `SKF_LoadLibrary` / `SKF_FreeLibrary` 完成动态库加载和函数地址解析
- 为每个 SKF 函数提供一个封装函数，原型与标准一致，直接转发调用

**使用方式非常简单：**

```c
#include "skf.h"

// 1. 加载厂商 SKF 动态库
ULONG ret = SKF_LoadLibrary("your_vendor_skf.dll");
if (ret != SAR_OK) { /* 处理错误 */ }

// 2. 正常调用 GMT_0016 标准接口
DEVHANDLE dev;
ret = SKF_ConnectDev(NULL, &dev);
// ...

// 3. 卸载（可选，进程退出时操作系统会自动清理已加载的动态库）
SKF_UnloadLibrary();
```

---

## 编译方式

### 前置条件

- **CMake >= 3.10**
- **C99 兼容编译器**
  - Windows: MSVC（Visual Studio 2019+）
  - Linux: GCC / Clang
  - macOS: Clang

### 模块开关

| CMake 选项 | 默认值 | 说明 |
|------------|--------|------|
| `BUILD_SKF_WRAPPER` | `ON` | 构建 SKF 封装库（建议保持开启） |
| `BUILD_SKF_ENGINE` | `OFF` | 构建 OpenSSL Engine（需要 OpenSSL） |
| `BUILD_SKF_CARD` | `OFF` | 构建虚拟智能卡 |

### Windows (Visual Studio)

```powershell
# 在项目根目录执行
cmake -B build -G "Visual Studio 17 2022" -A x64
cmake --build build --config Release
```

产出物：
- `build/skf_wrapper/Release/skf_wrapper.dll`
- `build/skf_wrapper/Release/skf_wrapper.lib`（链接导入库）
- `build/skf_wrapper/test_build/Release/skf_check.exe`（测试程序）

### Linux

```bash
mkdir -p build && cd build
cmake .. -DCMAKE_BUILD_TYPE=Release
make -j$(nproc)
```

产出物：
- `build/skf_wrapper/libskf_wrapper.so`
- `build/skf_wrapper/test_build/skf_check`

### macOS

```bash
mkdir -p build && cd build
cmake .. -DCMAKE_BUILD_TYPE=Release
make -j$(sysctl -n hw.ncpu)
```

### 仅构建 skf_wrapper（推荐起步方式）

```bash
cmake -B build -DBUILD_SKF_WRAPPER=ON -DBUILD_SKF_ENGINE=OFF -DBUILD_SKF_CARD=OFF
cmake --build build
```

---

## 注意事项

### 这是一个轻量封装层

`skf_wrapper` 的设计目标是**极简、透明**，它只做两件事：

1. 动态加载厂商 SKF 共享库并解析函数地址
2. 将调用参数原样转发给 SKF 库中的对应函数

**它不做的事情：**

- ❌ **不做参数校验** — 参数合法性由调用者和底层 SKF 库负责
- ❌ **不做错误码翻译** — 直接返回厂商 SKF 库的原始错误码
- ❌ **不做多线程同步** — 这一点尤为重要，见下文
- ❌ **不做内存管理** — GMT_0016 接口的内存分配/释放规则由底层 SKF 库定义

### 多线程同步 ⚠️

**skf_wrapper 本身不做任何多线程同步。** 它对底层厂商 SKF 库是纯转发调用，既不会比底层更安全，也不会比底层更危险。线程安全的责任全在调用方。

**1. 动态库生命周期（Load / Unload）**

`SKF_LoadLibrary` 和 `SKF_UnloadLibrary` 是进程级操作，不应该在多线程并发运行时反复调用。正确做法是**在单线程阶段一次性完成**：

```c
int main() {
    ULONG ret = SKF_LoadLibrary("vendor_skf.dll");  // 主线程，一次性
    if (ret != SAR_OK) return -1;

    // 这里之后再创建工作线程进入多线程环境
    pthread_t t;
    pthread_create(&t, NULL, worker, NULL);
    // ...

    SKF_UnloadLibrary();  // 所有线程都退出后，主线程一次性
    return 0;
}
```

靠**时序设计**保证这两个函数不与任何业务调用交错，而不是靠锁——锁只能防“自己人”，防不了“Unload 与正在执行的业务调用”之间的冲突。

**2. 业务函数的并发调用**

同一个 `DEVHANDLE` / `HCONTAINER` 被多个线程同时使用时，是否安全取决于**厂商 SKF 库自身的实现**，以厂商文档为准。如果厂商没承诺线程安全，你需要自行串行化。如果厂商承诺线程安全，则可并发调用；`skf_wrapper` 本身不提供额外保护。

### 运行时依赖

`skf_wrapper` 在运行时需要：

1. **厂商提供的 SKF 动态库**（`.dll` / `.so`）— 通过 `SKF_LoadLibrary` 动态加载，与编译时无关
2. **UKey 设备驱动** — 由厂商安装，与 SKF 动态库配合工作

### 跨平台说明

- Windows 下调用约定为 `__stdcall`，Linux/macOS 为默认 C 调用约定
- Linux 下链接需要 `libdl`（`-ldl`），已在 CMakeLists.txt 中自动处理
- 头文件 `include/skf.h` 已处理好跨平台的基础类型定义差异

---

## 运行测试程序

测试程序 `skf_check` 会对连接的 UKey 进行一次完整的接口调用链验证，包括：设备枚举、应用管理、文件管理、容器管理、随机数生成、RSA 加解密/签名等。

### 硬编码配置（必须修改）

`test/skf_check.c` 中有两处硬编码内容，**运行前必须根据你的环境修改**：

| 位置 | 硬编码内容 | 说明 |
|------|-----------|------|
| `skf_check.c:114` | `"mtoken_gm3000.dll"` | 厂商 SKF 动态库文件名，改成你使用的 UKey 厂商提供的库 |
| `skf_check.c:342` | `"12345678"` | User PIN 码，改成你 UKey 的实际 PIN |

### 运行

```powershell
# Windows
cd build\skf_wrapper\Release
copy <你的SKF动态库.dll> .\
.\skf_check.exe

# Linux
cd build/skf_wrapper
cp /path/to/your/libskf.so ./
LD_LIBRARY_PATH=./ ./test_build/skf_check
```

### 预期输出

正常情况下会看到一系列 `check passed!` 的绿色输出。如果 PIN 错误、SKF 库找不到或设备未连接，会有红色 `failed` 提示并附带错误码。
