#include <stdio.h>
#include <string.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "esp_wifi.h"
#include "esp_event.h"
#include "esp_log.h"
#include "nvs_flash.h"
#include "esp_netif.h"
#include "esp_http_server.h"

#define WIFI_SSID      "YOUR_WIFI_NAME"
#define WIFI_PASS      "YOUR WIFI PASSWORD"

static const char *TAG = "HTTP_SERVER";

//WIFI Section
static void wifi_event_handler(void* arg, esp_event_base_t event_base,
                                int32_t event_id, void* event_data)
{
    if (event_base == WIFI_EVENT && event_id == WIFI_EVENT_STA_START) {
        esp_wifi_connect();
    }
    else if (event_base == WIFI_EVENT && event_id == WIFI_EVENT_STA_DISCONNECTED) {
        esp_wifi_connect();
        ESP_LOGI(TAG, "Retrying WiFi...");
    }
    else if (event_base == IP_EVENT && event_id == IP_EVENT_STA_GOT_IP) {
        ESP_LOGI(TAG, "WiFi Connected!");
    }
    else if (event_base == IP_EVENT && event_id == IP_EVENT_STA_GOT_IP) {

    ip_event_got_ip_t* event = (ip_event_got_ip_t*) event_data;

    ESP_LOGI(TAG, "WiFi Connected!");
    ESP_LOGI(TAG, "IP Address: " IPSTR, IP2STR(&event->ip_info.ip));

    // start_webserver();   // Start server here
}
}

void wifi_init(void)
{
    esp_netif_init();
    esp_event_loop_create_default();
    esp_netif_create_default_wifi_sta();

    wifi_init_config_t cfg = WIFI_INIT_CONFIG_DEFAULT();
    esp_wifi_init(&cfg);

    esp_event_handler_instance_register(WIFI_EVENT,
                                         ESP_EVENT_ANY_ID,
                                         &wifi_event_handler,
                                         NULL,
                                         NULL);

    esp_event_handler_instance_register(IP_EVENT,
                                         IP_EVENT_STA_GOT_IP,
                                         &wifi_event_handler,
                                         NULL,
                                         NULL);

    wifi_config_t wifi_config = {
        .sta = {
            .ssid = WIFI_SSID,
            .password = WIFI_PASS
        },
    };

    esp_wifi_set_mode(WIFI_MODE_STA);
    esp_wifi_set_config(WIFI_IF_STA, &wifi_config);
    esp_wifi_start();
}

//HTTP Handshake

// GET handler
static esp_err_t hello_get_handler(httpd_req_t *req)
{
    const char* response = "Hello from ESP32 HTTP Server!";
    httpd_resp_send(req, response, HTTPD_RESP_USE_STRLEN);
    return ESP_OK;
}

// JSON GET handler
static esp_err_t sensor_get_handler(httpd_req_t *req)
{
    int temperature = 28;   // Example sensor value

    char json_response[100];
    sprintf(json_response, "{\"temperature\": %d}", temperature);

    httpd_resp_set_type(req, "application/json");
    httpd_resp_send(req, json_response, HTTPD_RESP_USE_STRLEN);

    return ESP_OK;
}

static esp_err_t root_get_handler(httpd_req_t *req)
{
    const char* html =
        "<!DOCTYPE html>"
        "<html>"
        "<head>"
        "<title>ESP32 Dashboard</title>"
        "<style>"
        "body{font-family:Arial;text-align:center;margin-top:50px;}"
        "button{padding:10px 20px;margin:10px;font-size:16px;}"
        "#temp{font-size:20px;color:blue;}"
        "</style>"
        "</head>"
        "<body>"
        "<h2>ESP32 Sensor Dashboard</h2>"

        "<button onclick=\"connectESP()\">Connect</button>"
        "<button onclick=\"MSGESP()\">message</button>"

        "<button onclick=\"getTemp()\">Get Temperature</button>"

        "<p id='status'></p>"
        "<p id='temp'></p>"

        "<script>"
        "function connectESP(){"
        " document.getElementById('status').innerHTML='Connected to ESP32';"
        "}"

        "function getTemp(){"
        " fetch('/sensor')"
        " .then(response => response.json())"
        " .then(data => {"
        "   document.getElementById('temp').innerHTML ="
        "   'Temperature: ' + data.temperature + ' C';"
        " });"
        "}"
        "</script>"

        "</body>"
        "</html>";

    httpd_resp_send(req, html, HTTPD_RESP_USE_STRLEN);
    return ESP_OK;
}
// start server
httpd_handle_t start_webserver(void)
{
    httpd_config_t config = HTTPD_DEFAULT_CONFIG();
    httpd_handle_t server = NULL;

    if (httpd_start(&server, &config) == ESP_OK) {

        httpd_uri_t hello_uri = {
            .uri      = "/hello",
            .method   = HTTP_GET,
            .handler  = hello_get_handler,
            .user_ctx = NULL
        };

        httpd_uri_t root_uri ={
            .uri      = "/",
            .method   = HTTP_GET,
            .handler   = root_get_handler,
            .user_ctx = NULL
        };

        httpd_uri_t sensor_uri = {
            .uri      = "/sensor",
            .method   = HTTP_GET,
            .handler  = sensor_get_handler,
            .user_ctx = NULL
        };

        httpd_register_uri_handler(server, &hello_uri);
        httpd_register_uri_handler(server, &sensor_uri);
        httpd_register_uri_handler(server, &root_uri);
    }

    return server;
}

// Main 

void app_main(void)
{
    nvs_flash_init();
    wifi_init();
    vTaskDelay(5000 / portTICK_PERIOD_MS);  // wait for WiFi

    start_webserver();
}