<h1 align="center">proxy4cpp</h1>

<p align="center">
    为cpp创建的代理服务<br>
</p>

<p align="center">
  <img src=https://img.shields.io/badge/created%20by-luoshen-blue>
</p>

---
### 项目结构

```text
include/proxy4cpp/   对外头文件，按功能模块组织
src/                 各模块实现文件
main.cpp             程序入口
```

模块职责：

- `common/`：通用错误类型和基础设施
- `config/`：配置定义与加载
- `core/`：代理服务器生命周期及客户端会话
- `http/`：HTTP 请求、响应和解析
- `net/`：TCP 监听与连接封装
- `proxy/`：代理请求处理及上游服务器连接
- `security/`：访问控制
- `logging/`：日志初始化与封装

client 和 server 可通过 `proxy4cpp/logging/logger.h` 使用统一日志接口，例如：

```cpp
proxy4cpp::logging::info("client connected: {}", client_id);
proxy4cpp::logging::error("server error: {}", error_message);
```

调用日志接口前使用 `proxy4cpp::logging::initialize()` 初始化日志。

运行日志单元测试：

```shell
cmake -S . -B build
cmake --build build --parallel
ctest --test-dir build --output-on-failure
```

### git 相关知识
移除对文件的追踪, 比如build的文件夹
```shell
git rm -r --cached build
```

初始化仓库
```shell
git remote add origin https://github.com/Alone36368/proxy4cpp.git
git branch -M main
git commit -m "Initial commit"
git push -u origin main
```

