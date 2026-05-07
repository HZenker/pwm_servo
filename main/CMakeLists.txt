idf_component_register(SRCS "pwm-main.cpp"
                    PRIV_REQUIRES esp_driver_ledc esp_driver_gpio
                    INCLUDE_DIRS "." "include")
set(CMAKE_CXX_STANDARD 17)