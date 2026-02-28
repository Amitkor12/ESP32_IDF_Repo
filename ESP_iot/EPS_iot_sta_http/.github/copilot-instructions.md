This repository is an ESP-IDF example project (Wi‑Fi station) with the ESP-IDF tree vendored under `esp-idf/`.

Keep guidance concise — the goal is to make an AI coding agent immediately productive when editing, building, or debugging.

Key facts
- Project type: ESP-IDF C project. Root CMakeLists uses `include($ENV{IDF_PATH}/tools/cmake/project.cmake)`.
- Main component: `main/station_example_main.c` (registered by `main/CMakeLists.txt` via `idf_component_register`).
- Configuration: uses Kconfig/`sdkconfig`/`sdkconfig.defaults`. See `sdkconfig.defaults` and `menuconfig` usage described below.

Where to look first (fast orientation)
- Architecture and example behavior: `main/station_example_main.c` — implements `app_main()` and `wifi_init_sta()` (Event-driven Wi‑Fi station using esp_event & esp_netif).
- Component registration: `main/CMakeLists.txt` (sources and include dirs for the `main` component).
- Project build boilerplate: top-level `CMakeLists.txt`.
- Default configuration values: `sdkconfig.defaults` and generated `sdkconfig`/`sdkconfig.cmake` under `build/`.

Build / run / debug (explicit commands)
- Configure: `idf.py menuconfig` (change Wi‑Fi SSID/password under "Example Configuration" or set Kconfig values).
- Build: `idf.py build`.
- Flash + monitor: `idf.py -p PORT flash monitor` (replace PORT with your serial device). To only flash: `idf.py -p PORT flash`. To only open monitor: `idf.py -p PORT monitor`.
- Clean: `idf.py fullclean` (removes build artifacts).

Project-specific conventions and patterns
- Component style: each component uses `idf_component_register`. Add C sources to `main/` and update `main/CMakeLists.txt`.
- Event handling: register event handlers using `esp_event_handler_instance_register` and use an EventGroup (FreeRTOS) for connection state bits. Follow the pattern in `wifi_init_sta()`.
- NVS initialization pattern: call `nvs_flash_init()` and if it returns `ESP_ERR_NVS_NO_FREE_PAGES` or `ESP_ERR_NVS_NEW_VERSION_FOUND` erase and re-init (see top of `app_main`). Keep that boilerplate.
- Configuration macros: code reads Kconfig-backed macros such as `CONFIG_ESP_MAXIMUM_RETRY` and `CONFIG_...` for features. Use `menuconfig` to change them rather than editing code where possible.
- Logging: use `ESP_LOGI/ESP_LOGE` with a `TAG` constant (see `static const char *TAG = "wifi station";`). Keep logs consistent and concise.

Secrets & defaults
- This example currently defines `ESP_WIFI_SSID` and `ESP_WIFI_PASS` as compile-time preprocessor defines in `main/station_example_main.c`. Prefer setting credentials via `idf.py menuconfig` or secure provisioning in production. Avoid committing real secrets.

Integration points & important files to reference
- `esp-idf/` — vendored ESP-IDF components used by the project. Look here for platform APIs and component implementations.
- `partition_table/` and `sdkconfig.defaults` — project-level configuration and partitioning.
- `main/Kconfig.projbuild` — Kconfig definitions for the example (controls `CONFIG_` options used in code).

What a PR should follow (concrete checklist for AI edits)
- Preserve `idf_component_register` usage. Add new C files to `main/CMakeLists.txt`.
- If changing runtime behavior (Wi‑Fi, NVS, event handling), keep the event-loop and NVS init patterns intact.
- Update README.md if user-visible behavior changes (build steps, required menuconfig options, new dependencies).
- Do not change `esp-idf/` sources unless explicitly asked — changes there affect all projects and require careful validation.

Search tips (quick greps)
- Find Kconfig-backed symbols: `grep -R "CONFIG_" -n main/`.
- Locate event handler registrations: `grep -R "esp_event_handler_instance_register" -n`.
- See component registration: `grep -R "idf_component_register" -n`.

If something is unclear
- Ask which target board and serial port are used (some commands require a PORT). Also ask whether secrets (SSID/PASS) should be kept in code or moved to menuconfig/secure storage.

Files mentioned: `main/station_example_main.c`, `main/CMakeLists.txt`, `main/Kconfig.projbuild`, `CMakeLists.txt`, `sdkconfig.defaults`, `esp-idf/`.

If you'd like, I can also:
- Add a short contributor section to README.md describing the idf.py commands used here.
- Move the SSID/password out of the C source into Kconfig if you prefer that convention.

Please review and tell me if you want the doc to be more prescriptive (e.g., strict coding style rules) or keep it minimal as above.
