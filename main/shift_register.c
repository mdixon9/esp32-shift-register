#include <stdio.h>
#include "driver/gpio.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "esp_log.h"

const char *tag = "shift_register";

#define HIGH 1
#define LOW 0

/* shift register inputs */
#define SER GPIO_NUM_10
#define SRCLK GPIO_NUM_11
#define RCLK GPIO_NUM_12
#define SRCLR GPIO_NUM_13

/* counter and clear buttons */
#define COUNTER_PIN GPIO_NUM_20
#define CLEAR_PIN GPIO_NUM_21

void latch_byte()
{
  gpio_set_level(RCLK, HIGH);
  gpio_set_level(RCLK, LOW);
}

void send_byte(int data)
{
  uint32_t bit = 0;

  for (int i = 7; i >= 0; i--)
  {
    /* set serial input */
    bit = (data >> i) & 1;
    gpio_set_level(SER, bit);

    /* send serial clk pulse */
    gpio_set_level(SRCLK, HIGH);
    gpio_set_level(SRCLK, LOW);
  }

  /* latch byte */
  latch_byte();
}

void clear_shift_register()
{
  gpio_set_level(SRCLR, LOW);
  gpio_set_level(SRCLR, HIGH);
  latch_byte();
}

void configure_shift_reg()
{
  /* configure gpio pins for shift register input */
  gpio_set_direction(SER, GPIO_MODE_OUTPUT);
  gpio_set_direction(SRCLK, GPIO_MODE_OUTPUT);
  gpio_set_direction(RCLK, GPIO_MODE_OUTPUT);
  gpio_set_direction(SRCLR, GPIO_MODE_OUTPUT);

  /* clear shift register */
  clear_shift_register();
}

int count = 0;
void increment_count(void *args)
{
  ESP_LOGI(tag, "Increment button pressed!");
  count = (count + 1) % 8;
  send_byte(count);
}

void clear(void *args)
{
  ESP_LOGI(tag, "Clear button pressed!");
  clear_shift_register();
  count = 0;
}

void app_main(void)
{
  // int count = 0;
  configure_shift_reg();

  /* set counter and clear pin directions */
  gpio_set_direction(COUNTER_PIN, GPIO_MODE_INPUT);
  gpio_set_direction(CLEAR_PIN, GPIO_MODE_INPUT);

  /* enable by-pin interrupt handlers */
  gpio_install_isr_service(ESP_INTR_FLAG_LEVEL1 | ESP_INTR_FLAG_SHARED);

  /* counter isr */
  gpio_isr_handler_add(
      COUNTER_PIN,
      increment_count,
      &count);

  /* clear isr */
  gpio_isr_handler_add(
      CLEAR_PIN,
      clear,
      &count);

  int num = 0;
  while (1)
  {
    /* block here */
    num++;
  }
}
