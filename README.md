# STM32F411 智能手表

用 STM32F411CUE6、FreeRTOS 和 LVGL 做的一款智能手表原型。包含心率、气压/海拔、温湿度、指南针、秒表和设置等界面，支持熄屏与 STOP 模式唤醒。

## 实物界面

| 低功耗唤醒 | 页面切换 |
| :---: | :---: |
| <img src="./GithubSource/lowpower.gif" width="230" alt="低功耗唤醒"> | <img src="./GithubSource/UI_Change.gif" width="230" alt="页面切换"> |

| 心率 | 秒表 | 指南针 | 温湿度 |
| :---: | :---: | :---: | :---: |
| <img src="./GithubSource/HeartRate.gif" width="160" alt="心率"> | <img src="./GithubSource/stopwatch.gif" width="160" alt="秒表"> | <img src="./GithubSource/compass.gif" width="160" alt="指南针"> | <img src="./GithubSource/Env.gif" width="160" alt="温湿度"> |

<details>
<summary>主页和设置界面</summary>

<img src="./GithubSource/Home.jpg" width="180" alt="主页"> <img src="./GithubSource/Home_Top.jpg" width="180" alt="主页顶部">

<img src="./GithubSource/1.jpg" width="150" alt="设置 1"> <img src="./GithubSource/2.jpg" width="150" alt="设置 2"> <img src="./GithubSource/3.jpg" width="150" alt="设置 3"> <img src="./GithubSource/4.jpg" width="150" alt="设置 4">

</details>

## 软件架构

![软件架构](./GithubSource/SoftFrame.png)

### 传感器和界面数据流

心率 EM7028、温湿度 AHT21、电子罗盘 LSM303、气压计 SPL06_001 和 MPU6050，共用软件 I2C。底层总线驱动见 [BSP/MyI2C.c](./BSP/MyI2C.c)。

中间层用 C 结构体和函数指针统一设备接口，减少应用层对具体驱动的依赖：

```c
typedef struct {
    HW_RTC_InterfaceTypeDef RealTimeClock;
    HW_Power_InterfaceTypeDef Power;
    HW_LCD_InterfaceTypeDef LCD;
    HW_AHT21_InterfaceTypeDef AHT21;
    HW_Barometer_InterfaceTypeDef Barometer;
    HW_Ecompass_InterfaceTypeDef Ecompass;
    HW_HRmeter_InterfaceTypeDef HR_meter;
    HW_IMU_InterfaceTypeDef IMU;
} HW_InterfaceTypeDef;
```

[HWDataAccess.h](./User/MiddleLayer/HWDataAccess.h) 定义接口，[HWDataAccess.c](./User/MiddleLayer/HWDataAccess.c) 将具体 BSP 函数挂到 `HWInterface`。传感器任务按当前页面更新数据，LVGL 定时器读取并刷新控件，不在回调里直接访问总线。

源码：[SensorUpdateTask.c](./User/Tasks/SensorUpdateTask.c)。

### 页面管理与显示

页面采用栈管理：进入新页面时入栈，返回时出栈，主页保留在栈底。每页提供初始化、反初始化和对象引用。按键读取与页面回退分开处理。

- [PageManager.h](./User/MiddleLayer/PageManager.h) / [PageManager.c](./User/MiddleLayer/PageManager.c)
- [KeyTask.c](./User/Tasks/KeyTask.c) / [ScrRenewTask.c](./User/Tasks/ScrRenewTask.c)

屏幕为 240 × 280、RGB565。LVGL 使用两块各占屏幕 1/10 的绘制缓冲，共 26.25 KiB。SPI + DMA 发送像素；当前发布版本的 flush 回调会等待 DMA 传输结束再通知 LVGL，未把它描述为完全异步的渲染。

源码：[lv_port_disp.c](./LVGL/examples/porting/lv_port_disp.c)、[LCD.c](./BSP/LCD.c)。

### FreeRTOS 任务

| 模块 | 职责 |
| --- | --- |
| [TaskInit](./User/Tasks/TaskInit.c) / [HardwareInit](./User/Tasks/HardwareInitTask.c) | 启动任务和硬件初始化 |
| [RunMode](./User/Tasks/RunMode.c) | 空闲计时、熄屏、STOP 与唤醒 |
| [KeyTask](./User/Tasks/KeyTask.c) | 按键 |
| [ScrRenewTask](./User/Tasks/ScrRenewTask.c) | 页面管理 |
| [SensorUpdateTask](./User/Tasks/SensorUpdateTask.c) | 按页采集与更新读数 |

任务优先级主要按系统状态、按键响应和界面更新需要安排；初始化完成后释放初始化任务资源。

### 低功耗

运行 → 空闲熄屏 → STOP 休眠。空闲时间通过软件定时器累计，操作会清零；持续空闲则关闭屏幕并在满足条件时进入 STOP。唤醒时恢复系统节拍和时钟，判断是否需要点亮屏幕，再初始化 LCD、恢复背光与触摸。

当前工程实现运行、熄屏、休眠三种状态。原计划中的彻底关机状态不算作已实现功能。

## 开发环境

STM32CubeMX + Keil MDK，GUI Guider 生成 LVGL 代码后移植。

- [templete.ioc](templete.ioc)
- [templete.uvprojx](MDK-ARM/templete.uvprojx)

<details>
<summary>开发环境截图</summary>

![CubeMX](./GithubSource/CubeMX.png)
![Keil](./GithubSource/Keil.png)
![GUI Guider](./GithubSource/GUI_Guider.png)

</details>

上板前按实际硬件核对引脚及外设配置。本仓库保留实物演示，暂未附统一测试条件下的帧率、功耗或唤醒耗时数据。
