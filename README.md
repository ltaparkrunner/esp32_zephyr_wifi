# ESP32 Wi-Fi Server on Zephyr RTOS

## Развёртывание и сборка
1. Создайте рабочую папку и инициализируйте проект:
   ```bash
   west init -m https://github.com<ВАШ_ЛОГИН>/esp32-zephyr-wifi.git workspace
   cd workspace
   west update
   west blobs fetch hal_espressif
   ```
2. Соберите и прошейте (на примере ESP32 DevKitC):
   ```bash
   west build -p always -b esp32_devkitc/esp32/procpu esp32-zephyr-wifi
   west flash
   ```

