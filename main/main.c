#include <stdbool.h>

#include "dht.h" // Componente para ler os dados do DHT

#include "freertos/FreeRTOS.h"
#include "freertos/task.h"

#include "esp_log.h" // Log no terminal

#define DHT_GPIO_PIN GPIO_NUM_4
#define DHT_SENSOR_TYPE DHT_TYPE_AM2301 // DHT22

static const char *TAG = "DHT22";

void read_temp(void *pvParameters)
{
    float temperature = 0.0f;
    float humidity = 0.0f;
    esp_err_t ret;

    // Atraso inicial para estabilização do sensor (recomendado)
    vTaskDelay(pdMS_TO_TICKS(1000)); // 1 segundo

    while (true)
    {
        // Tenta ler a temperatura e umidade
        ret = dht_read_float_data(DHT_SENSOR_TYPE, DHT_GPIO_PIN, &humidity, &temperature);

        if (ret == ESP_OK)
        {
            ESP_LOGI(TAG, "Umidade: %.1f %%", humidity);
            ESP_LOGI(TAG, "Temperatura: %.1f °C", temperature);
        }
        else if (ret == ESP_ERR_TIMEOUT)
        {
            // O DHT22 é lento. Tente novamente após o tempo de espera.
            ESP_LOGE(TAG, "Falha na leitura do sensor, timeout. Tente novamente.");
        }
        else
        {
            // Outros erros
            ESP_LOGE(TAG, "Falha na leitura do sensor, código de erro: %d", ret);
        }

        // O DHT22 só pode ser lido a cada 2 segundos.
        // Recomenda-se um atraso de 2000ms a 3000ms.
        vTaskDelay(pdMS_TO_TICKS(3000)); // Por segurança, escolhi 3000ms
    }
}

void app_main(void)
{
    // Segundo meus testes, configMINIMAL_STACK_SIZE + 300 foi o suficiente de memória para rodar sem erros.
    xTaskCreate(read_temp, "dht_task", configMINIMAL_STACK_SIZE + 300, NULL, 5, NULL);
}
