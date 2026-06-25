# STM32 rosserial bring-up

## Firmware side

Project:

```text
ROS-MDK/MDK-ARM/ROS_serial.uvprojx
```

Configured serial link:

```text
USART1
PA9  -> USB-TTL RX
PA10 -> USB-TTL TX
GND  -> USB-TTL GND
Baud -> 57600
```

The firmware publishes:

```text
/chatter    std_msgs/String    "Hello ROS!"
```

Core files:

```text
Core/Src/ros_main.cpp
Core/Inc/ros_main.h
Core/Inc/ros_lib/STM32Hardware.h
Core/Src/duration.cpp
Core/Src/time.cpp
```

`STM32Hardware.h` adapts rosserial to STM32 HAL UART:

```text
read()      reads bytes from an interrupt-fed ring buffer
write()     sends bytes through HAL_UART_Transmit on USART1
time()      returns HAL_GetTick()
push_data() called from HAL_UART_RxCpltCallback()
```

## Ubuntu ROS side

Install runtime once:

```bash
sudo apt update
sudo apt install -y ros-noetic-rosserial-python
```

Run:

```bash
roscore
```

In another terminal:

```bash
cd ~/Desktop/rosserial/rosserial/ROS-MDK
bash run_rosserial_noetic.sh /dev/ttyUSB0 57600
```

Verify:

```bash
rostopic list
rostopic echo /chatter
```

Expected output:

```text
data: "Hello ROS!"
```

## Common faults

```text
Unable to sync with device:
    TX/RX reversed, wrong port, wrong baud, board not flashed, or GND not connected.

Permission denied on /dev/ttyUSB0:
    sudo usermod -aG dialout $USER
    Log out and log back in, or use sudo temporarily.

No /chatter topic:
    serial_node is not connected to the board, or firmware is not running loop_ros().
```
