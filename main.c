#include "pico/stdlib.h"
#include <stdio.h>

#define DHT_PIN 15

// Function to read DHT22 sensor
int read_dht22(float *temperature, float *humidity) {
    uint8_t data[5] = {0};

    // Start signal
    gpio_set_dir(DHT_PIN, GPIO_OUT);
    gpio_put(DHT_PIN, 0);
    sleep_ms(2);
    gpio_put(DHT_PIN, 1);
    sleep_us(30);
    gpio_set_dir(DHT_PIN, GPIO_IN);

    // Wait for DHT22 response
    uint32_t timeout = 0;

    while (gpio_get(DHT_PIN)) { if (++timeout > 100000) return -1; }
    timeout = 0;
    while (!gpio_get(DHT_PIN)) { if (++timeout > 100000) return -1; }
    timeout = 0;
    while (gpio_get(DHT_PIN)) { if (++timeout > 100000) return -1; }

    // Read 40 bits
    for (int i = 0; i < 40; i++) {
        while (!gpio_get(DHT_PIN)) {}
        uint32_t width = 0;

        while (gpio_get(DHT_PIN)) {
            sleep_us(1);
            width++;
        }

        data[i / 8] <<= 1;
        if (width > 40) data[i / 8] |= 1;
    }

    // Checksum
    if ((uint8_t)(data[0] + data[1] + data[2] + data[3]) != data[4])
        return -1;

    // Convert to real values
    *humidity = ((data[0] << 8) + data[1]) / 10.0;
    *temperature = ((data[2] << 8) + data[3]) / 10.0;

    return 0;
}

int main() {
    stdio_init_all();
    gpio_init(DHT_PIN);

    printf("🌤️ Weather Station (DHT22 - Real Sensor)\n");

    float temperature, humidity;

    while (true) {
        int status = read_dht22(&temperature, &humidity);

        if (status == 0) {
            printf("Temperature: %.1f °C | Humidity: %.1f %%\n",
                   temperature, humidity);
        } else {
            printf("DHT22 read error!\n");
        }

        sleep_ms(2000);
    }
}
