idf_component_register(SRCS "VoxBox-ESP32.cpp" "lib/wifi.cpp"
                    INCLUDE_DIRS ".")

spiffs_create_partition_image(storage ../partition FLASH_IN_PROJECT)
