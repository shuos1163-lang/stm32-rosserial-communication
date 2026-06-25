#include "ros_main.h"
#include "main.h"

#include <ros.h>
#include <std_msgs/String.h>
#include <std_msgs/Bool.h>

ros::NodeHandle nh;

static std_msgs::String str_msg;
static ros::Publisher chatter("chatter", &str_msg);
static char hello[] = "STM32 is OK!";

static void led_cb(const std_msgs::Bool& cmd_msg)
{
    /*
     * PA8 按老师代码作为 LED 控制脚；低电平点亮，高电平熄灭。
     * 如果实物板 LED 极性相反，只需要交换 SET/RESET。
     */
    HAL_GPIO_WritePin(GPIOA, GPIO_PIN_8,
                      cmd_msg.data ? GPIO_PIN_RESET : GPIO_PIN_SET);
}

static ros::Subscriber<std_msgs::Bool> sub_led("led_cmd", &led_cb);

uint8_t rx_byte;

void setup_ros(void)
{
    nh.initNode();
    nh.advertise(chatter);
    nh.subscribe(sub_led);
}

void loop_ros(void)
{
    static uint32_t last_pub_ms = 0U;
    const uint32_t now = HAL_GetTick();

    /*
     * spinOnce() 必须高频调用，否则 /led_cmd 回调会延迟。
     * 发布周期控制在 10 Hz，避免 57600 串口上持续刷屏影响协议同步。
     */
    nh.spinOnce();

    if ((now - last_pub_ms) >= 100U)
    {
        str_msg.data = hello;
        chatter.publish(&str_msg);
        last_pub_ms = now;
    }
}

extern "C" void HAL_UART_RxCpltCallback(UART_HandleTypeDef *huart)
{
    if ((huart != 0) && (huart->Instance == USART1))
    {
        nh.getHardware()->push_data(rx_byte);

        /* Re-arm one-byte interrupt reception immediately for rosserial framing. */
        HAL_UART_Receive_IT(huart, &rx_byte, 1U);
    }
}
