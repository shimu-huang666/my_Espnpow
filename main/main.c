#include <stdio.h>
#include <string.h>

#include "freertos/FreeRTOS.h"
#include "freertos/task.h"

#include "esp_log.h"
#include "esp_err.h"
#include "esp_system.h"

#include "nvs_flash.h"
#include "esp_netif.h"
#include "esp_event.h"
#include "esp_wifi.h"
#include "esp_now.h"

static const char *TAG = "ESPNOW_RX";

/*
 * ESP-NOW 接收回调函数
 * 当有其他 ESP32 发数据过来时，系统会自动调用这个函数。
 */
static void espnow_recv_cb(const esp_now_recv_info_t *recv_info,
                           const uint8_t *data,
                           int len)
{
    if (recv_info == NULL || data == NULL || len <= 0) {
        return;
    }

    const uint8_t *mac = recv_info->src_addr;

    ESP_LOGI(TAG, "Received from %02X:%02X:%02X:%02X:%02X:%02X, len=%d",
             mac[0], mac[1], mac[2], mac[3], mac[4], mac[5], len);

    /*
     * 为了防止 data 不是字符串，这里复制到 buffer，并手动加 '\0'
     */
    char msg[128];

    int copy_len = len;
    if (copy_len >= sizeof(msg)) {
        copy_len = sizeof(msg) - 1;
    }

    memcpy(msg, data, copy_len);
    msg[copy_len] = '\0';

    ESP_LOGI(TAG, "Message: %s", msg);
}

/*
 * 初始化 NVS
 * WiFi 和 ESP-NOW 都可能用到 NVS。
 */
static void nvs_init_once(void)
{
    esp_err_t ret = nvs_flash_init();

    if (ret == ESP_ERR_NVS_NO_FREE_PAGES ||
        ret == ESP_ERR_NVS_NEW_VERSION_FOUND) {
        ESP_ERROR_CHECK(nvs_flash_erase());
        ret = nvs_flash_init();
    }

    ESP_ERROR_CHECK(ret);
}

/*
 * 初始化 WiFi
 * ESP-NOW 依赖 WiFi 硬件，所以即便不连接路由器，也要初始化 WiFi。
 */
static void wifi_init_for_espnow(void)
{
    ESP_ERROR_CHECK(esp_netif_init());
    ESP_ERROR_CHECK(esp_event_loop_create_default());

    wifi_init_config_t cfg = WIFI_INIT_CONFIG_DEFAULT();
    ESP_ERROR_CHECK(esp_wifi_init(&cfg));

    /*
     * ESP-NOW 常用 STA 模式。
     */
    ESP_ERROR_CHECK(esp_wifi_set_mode(WIFI_MODE_STA));

    /*
     * 启动 WiFi。
     * 注意：这里没有连接路由器，只是启动 WiFi 硬件。
     */
    ESP_ERROR_CHECK(esp_wifi_start());

    /*
     * 固定信道。
     * 发送端和接收端必须在同一个 WiFi 信道。
     * 这里先统一使用 channel 1。
     */
    ESP_ERROR_CHECK(esp_wifi_set_channel(1, WIFI_SECOND_CHAN_NONE));

    uint8_t mac[6];
    ESP_ERROR_CHECK(esp_wifi_get_mac(WIFI_IF_STA, mac));

    ESP_LOGI(TAG, "Receiver STA MAC: %02X:%02X:%02X:%02X:%02X:%02X",
             mac[0], mac[1], mac[2], mac[3], mac[4], mac[5]);
}

/*
 * 初始化 ESP-NOW 接收端
 */
static void espnow_init_receiver(void)
{
    ESP_ERROR_CHECK(esp_now_init());

    /*
     * 注册接收回调。
     * 只要有 ESP-NOW 数据进来，就会调用 espnow_recv_cb。
     */
    ESP_ERROR_CHECK(esp_now_register_recv_cb(espnow_recv_cb));

    ESP_LOGI(TAG, "ESP-NOW receiver initialized");
}
void app_main(void)
{
    nvs_init_once();
    wifi_init_for_espnow();
    espnow_init_receiver();
    
    ESP_LOGI(TAG, "Receiver is ready");
    while (1) {
        vTaskDelay(pdMS_TO_TICKS(1000));
    }
}