#ifndef ROS_STM32_HARDWARE_H_
#define ROS_STM32_HARDWARE_H_

#include "stm32f1xx_hal.h"

extern UART_HandleTypeDef huart1;

#ifndef ROS_STM32_RX_BUFFER_SIZE
#define ROS_STM32_RX_BUFFER_SIZE 512U
#endif

class STM32Hardware
{
protected:
    uint8_t rx_buf[ROS_STM32_RX_BUFFER_SIZE];
    volatile uint16_t head;
    volatile uint16_t tail;

public:
    STM32Hardware() : head(0), tail(0) {}

    void init()
    {
        /*
         * UART is initialized by CubeMX generated MX_USART1_UART_Init().
         * The first HAL_UART_Receive_IT() call is started from main.c after
         * setup_ros(), because rx_byte lives in ros_main.cpp.
         */
    }

    int read()
    {
        if (head == tail)
        {
            return -1;
        }

        const int c = rx_buf[tail];
        tail = static_cast<uint16_t>((tail + 1U) % ROS_STM32_RX_BUFFER_SIZE);
        return c;
    }

    void write(uint8_t *data, int length)
    {
        if ((data == 0) || (length <= 0))
        {
            return;
        }

        HAL_UART_Transmit(&huart1, data, static_cast<uint16_t>(length), 100U);
    }

    unsigned long time()
    {
        return HAL_GetTick();
    }

    void push_data(uint8_t data)
    {
        const uint16_t next_head =
            static_cast<uint16_t>((head + 1U) % ROS_STM32_RX_BUFFER_SIZE);

        /* Drop the newest byte on overflow; this keeps ISR bounded and non-blocking. */
        if (next_head != tail)
        {
            rx_buf[head] = data;
            head = next_head;
        }
    }
};

#endif /* ROS_STM32_HARDWARE_H_ */
