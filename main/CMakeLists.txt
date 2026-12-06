idf_component_register(
    SRCS 
        "main.cpp"
        "slave_logic.cpp"
        "womo_webserver.cpp"
    INCLUDE_DIRS 
        "."
    REQUIRES 
        nvs_flash 
        esp_wifi 
        lwip 
        esp_timer
        driver
        esp_http_server
        esp_http_client
        mbedtls
        app_update
        littlefs
)

target_compile_options(${COMPONENT_LIB} PRIVATE -std=gnu++20)





