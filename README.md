# my_Espnpow

ESP32 ESP-NOW 接收端程序。基于 ESP-IDF 开发，监听 ESP-NOW 广播并打印接收到的消息。

## 硬件要求

- ESP32 系列开发板
- ESP-IDF v5.x（已配置 `IDF_PATH` 环境变量）

## 编译与烧录

```bash
# 编译
idf.py build

# 烧录（替换为实际串口）
idf.py -p /dev/ttyUSB0 flash

# 查看串口输出
idf.py -p /dev/ttyUSB0 monitor
```

## 使用说明

1. 烧录后，接收端会自动初始化 WiFi（STA 模式，信道 1）并启动 ESP-NOW 监听。
2. 发送端需绑定相同的 WiFi 信道（channel 1），即可向本设备发送数据。
3. 接收到的消息会通过串口日志输出，格式如下：

```
I (xxxx) ESPNOW_RX: Received from AA:BB:CC:DD:EE:FF, len=5
I (xxxx) ESPNOW_RX: Message: hello
```

## 项目结构

```
├── CMakeLists.txt       # 顶层 CMake 配置
├── main/
│   ├── CMakeLists.txt   # 组件注册
│   └── main.c           # 主程序（ESP-NOW 接收端）
├── sdkconfig            # 项目配置（已 gitignore）
└── .gitignore
```
