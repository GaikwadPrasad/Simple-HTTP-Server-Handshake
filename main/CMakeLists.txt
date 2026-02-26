idf_component_register(SRCS "main.c"
                    REQUIRES nvs_flash esp_event esp_netif esp_wifi esp_http_server
                    INCLUDE_DIRS ".")
