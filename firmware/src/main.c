/*
 * ISM Memory SPD probe — TinyUSB + I2C reader for module J2 header.
 * Wire Pico GP4=SDA, GP5=SCL to memory/J2 pins 3/4; 3V3/GND to 1/2.
 * Original International Squirrel Machines work.
 */
#include <stdio.h>
#include "pico/stdlib.h"
#include "hardware/i2c.h"
#include "tusb.h"

#define I2C_PORT i2c0
#define PIN_SDA 4
#define PIN_SCL 5
#define SPD_ADDR 0x50

int main(void) {
  tusb_init();
  i2c_init(I2C_PORT, 100 * 1000);
  gpio_set_function(PIN_SDA, GPIO_FUNC_I2C);
  gpio_set_function(PIN_SCL, GPIO_FUNC_I2C);
  gpio_pull_up(PIN_SDA);
  gpio_pull_up(PIN_SCL);

  uint64_t next_probe = 0;
  while (true) {
    tud_task();
    uint64_t now = time_us_64();
    char line[64];
    if (tud_cdc_connected() && tud_cdc_write_available() >= sizeof line && now >= next_probe) {
      next_probe = now + 1000000;
      uint8_t reg = 0;
      uint8_t buf[16];
      int wr = i2c_write_timeout_us(I2C_PORT, SPD_ADDR, &reg, 1, true, 10000);
      int rd = wr == 1 ? i2c_read_timeout_us(I2C_PORT, SPD_ADDR, buf, sizeof buf, false, 10000) : wr;

      unsigned used = 0;
      if (wr == 1 && rd == (int)sizeof buf) {
        used = (unsigned)snprintf(line, sizeof line, "ISM SPD:");
        for (unsigned i = 0; i < sizeof buf; ++i) {
          used += (unsigned)snprintf(line + used, sizeof line - used, " %02x", (unsigned)buf[i]);
        }
        line[used++] = '\n';
      } else {
        used = (unsigned)snprintf(line, sizeof line, "ISM SPD: read failed (check J2)\n");
      }
      tud_cdc_write(line, used);
      tud_cdc_write_flush();
    }
    sleep_ms(1);
  }
}
