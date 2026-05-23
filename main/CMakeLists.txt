idf_component_register(
  SRCS "shift_register.c"
  INCLUDE_DIRS "."
  PRIV_REQUIRES esp_driver_gpio
)