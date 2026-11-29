# Custom Build Changelog (`elecrow10` / `tgom`)

Automated log of custom firmware builds for the **Elecrow CrowPanel Advanced 10.1 ESP32-P4 (`elecrow10`)**, updated on every generated `build-elecrow10/esp32flight.bin`.

## `0.4.7+tgom.6-elecrow10` — 2026-11-29 15:52
- **Binary:** `build-elecrow10/esp32flight.bin` (`2,272,864` bytes, sha256 `d50b3f9290`)
- **Changes:**
  - Batched newly-spotted aircraft into a single obslog_append_batch() SPIFFS open/write/close pass per poll cycle to eliminate ~48 s boot stalls and reduce flash wear on crowded partitions (main/obslog.h, main/obslog.c, main/flight_task.c).

## `0.4.7+tgom.5-elecrow10` — 2026-11-29 15:32
- **Binary:** `build-elecrow10/esp32flight.bin` (`2,272,608` bytes, sha256 `18d8e2cb07`)
- **Changes:**
  - Shared api.adsb.lol HTTP 429 park state between flight_data.c and routes.c, and parked failing /api/0/routeset requests for 5 min (6 h on 401/403) so route lookups fall through immediately to keep-alive adsbdb/hexdb.
  - Skipped route API lookups for non-airline callsigns (!flight_is_airline) such as GA registrations and ground vehicles (main/flight_task.c).
  - Paced flight_task from cycle start (tick_ms) with a 1 s minimum breather for a steady 8 s poll cadence (main/flight_task.c).

## `0.4.7+tgom.4-elecrow10` — 2026-11-28 01:22
- **Binary:** `build-elecrow10/esp32flight.bin` (`2,271,776` bytes, sha256 `011072e7ff`)
- **Changes:**
  - Raised tilemap MAX_ZOOM from 11 to 13 (exact ceiling for the 13-bit tx/ty cache key) for sharp close-range views such as 5 nm radius (main/tilemap.c).
  - Synced develop with PR branch fix/openaip-airspace-query (keep native 1:1 P4 map canvases local on develop).

## `0.4.7+tgom.3-elecrow10` — 2026-11-28 01:11
- **Binary:** `build-elecrow10/esp32flight.bin` (`2,271,776` bytes, sha256 `ad6b95ca42`)
- **Changes:**
  - Fixed OpenAIP HTTP 403 by switching /api/airspaces from WAF-blocked pos/dist params to country=<CC>&fields=name,type,geometry (resolved offline via bundled airport DB) with pagination and local proximity filtering (main/airspace.c).
  - Aligned OpenAIP airspace type codes (8=TRA, 26=CTA, 36=MCTR) with the live API schema (main/airspace.c, main/ui.c).

## `0.4.7+tgom.2-elecrow10` — 2026-11-28 00:47
- **Binary:** `build-elecrow10/esp32flight.bin` (`2,270,352` bytes, sha256 `47dc0b081f`)
- **Changes:**
  - Rendered ambient (1024x600), radar (627x522), and embedded route (627x320) map canvases at native 1:1 resolution on ESP32-P4 (main/ui.c) to remove LVGL upscaling blur.

## `0.4.7+tgom.1-elecrow10` — 2026-11-28 00:28
- **Binary:** `build-elecrow10/esp32flight.bin` (`2,276,112` bytes)
- **Changes:**
  - Disabled `CONFIG_ESP_TASK_WDT_CHECK_IDLE_TASK_CPU0` in `sdkconfig.elecrow10` (eliminates boot-time `task_wdt` dumps and display glitches).
  - Paused SPIFFS `ftile_put()` writes when `/assets` exceeds 75% occupancy or fails a write, and raised ESP32-P4 PSRAM tile cache to 4 MB / 256 entries (`main/tilemap.c`).
  - Displayed live firmware version dynamically in the web panel top banner (`main/web_server.c`) and switched custom version format to `+tgom.N`.
