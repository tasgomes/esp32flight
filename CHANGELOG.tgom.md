# Custom Build Changelog (`elecrow10` / `tgom`)

Automated log of custom firmware builds for the **Elecrow CrowPanel Advanced 10.1 ESP32-P4 (`elecrow10`)**, updated on every generated `build-elecrow10/esp32flight.bin`.

## `0.4.9+tgom.7-elecrow10` — 2026-12-20 17:50
- **Binary:** `build-elecrow10/esp32flight.bin` (`2,473,568` bytes, sha256 `169ba06eb6`)
- **Changes:**
  - Keep aircraft gliding at full speed for 20 s between position updates (was 10 s) and age each fix by its fetch-to-render delay, so planes no longer slow down and then rush to catch up when the list refreshes
  - Park an aircraft source that times out while another one answers (2 min, doubling up to 30 min) and skip it in the merge pass, instead of paying its 12 s timeout every cycle
  - Cap route/airline lookups at 6 s per cycle and move weather, METAR/TAF and the update check to the extras task, so the next position fetch stays on its 8 s beat
  - Pause the adsb.lol routeset lookup for 30 min on its first timeout instead of the third

## `0.4.9+tgom.6-elecrow10` — 2026-12-16 23:12
- **Binary:** `build-elecrow10/esp32flight.bin` (`2,464,928` bytes, sha256 `e5827c0adf`)
- **Changes:**
  - Reset an aircraft's trail on takeoff after spending >= 2 min on the ground so new departures start cleanly instead of extending the previous arrival trail (quick touch-and-gos still keep their pattern)

## `0.4.9+tgom.5-elecrow10` — 2026-12-13 00:35
- **Binary:** `build-elecrow10/esp32flight.bin` (`2,464,800` bytes, sha256 `910ce4c1f2`)
- **Changes:**
  - Strip trailing CR (CRLF) in types.c and airports.c so Windows-checked-out TSV files do not inject hidden line breaks that caused '...' truncation on flight overlay cards
  - Switch Radar and Ambient Sky Map flight overlay card labels (title, route, stats) to LV_LABEL_LONG_WRAP so long airline/model/route strings wrap cleanly instead of cutting off

## `0.4.9+tgom.4-elecrow10` — 2026-12-11 22:28
- **Binary:** `build-elecrow10/esp32flight.bin` (`2,464,672` bytes, sha256 `21e972e4ef`)
- **Changes:**
  - Replace wobbling Hermite motion estimator with continuous velocity + exponentially damped residual estimator (using gs_kts, seen_pos_s, track_deg, and deadbanded turn rate) at 20 Hz so straight flights stay dead straight and late polls never freeze
  - Add sub-pixel bilinear aircraft sprite renderer (plane_gfx in theme.c) and floating-point map projection (tilemap_project_f) across Radar, Ambient Sky Map, and full-screen Route Map so aircraft glide at 0.1 px precision without discrete 1 px pops or shallow-angle staircasing
  - Add segment-only trail-tip invalidation (trail_gfx_move_tip) to eliminate full-trail frame-drop stutter and sync Route Map poll updates with smoothed position

## `0.4.9+tgom.3-elecrow10` — 2026-12-11 19:18
- **Binary:** `build-elecrow10/esp32flight.bin` (`2,459,840` bytes, sha256 `d3053fb4d5`)
- **Changes:**
  - Fix frozen aircraft in full-screen Route Map: update aircraft position, altitude color, trail, and footer progress live on every ADS-B poll without resetting manual pan/zoom
  - Add 1 Hz dead-reckoning smooth motion for the plane icon and trail tip in the full-screen Route Map

## `0.4.9+tgom.2-elecrow10` — 2026-12-11 18:54
- **Binary:** `build-elecrow10/esp32flight.bin` (`2,457,408` bytes, sha256 `d933cc92a3`)
- **Changes:**
  - Add tactical military helicopter sprite (img_mil_heli / FSPR_MIL_HELI) across Radar, Ambient Sky Map, Route Map, and Web UI
  - Detect helicopters by ICAO type designator (EC35, AS32, EC45, H60, H47, NH90, etc.) and type description in addition to ADS-B A7 so military and category-less rotorcraft show helicopter icons instead of jet/glider icons

## `0.4.9+tgom.1-elecrow10` — 2026-12-11 13:57
- **Binary:** `build-elecrow10/esp32flight.bin` (`2,452,992` bytes, sha256 `f8aac54a08`)
- **Changes:**
  - Merge upstream main (0.4.9 + 14 post-0.4.9 commits: OpenAIP vector-tile airspace, on-device SGP4 satellites/ISS, aurora alerts, winds aloft, window view filter, local DOC 8643 aircraft models, whole-map traffic & airport tag toggles, screensaver freeze fix, and adsb.lol routeset circuit breaker) while retaining tick_ms fixed-rate poll pacing and elecrow10 fork tooling

## `0.4.7+tgom.23-elecrow10` — 2026-12-06 10:06
- **Binary:** `build-elecrow10/esp32flight.bin` (`2,317,776` bytes, sha256 `e94a47d23e`)
- **Changes:**
  - Smooth Flightradar24 altitude-gradient trails across Radar, Ambient Sky Map, and Route Map (embedded + full-screen): per-point altitude history in PSRAM, smooth FR24 color scale (white -> yellow -> lime -> green -> cyan -> blue -> purple -> magenta-red), and selected trails keep their altitude gradient at 100% opacity and 3 px width while the selected aircraft icon highlights red-orange

## `0.4.7+tgom.22-elecrow10` — 2026-12-06 09:53
- **Binary:** `build-elecrow10/esp32flight.bin` (`2,315,792` bytes, sha256 `590838ef58`)
- **Changes:**
  - Map Swiss Air-Rescue Rega helicopters (RGA01..RGA19) to 'Rega (Swiss Air-Rescue)' instead of defunct Royal Ghanaian Airlines, classify them as helicopters (skipping bogus airline route lookups), and render a built-in red/white Swiss-cross Rega logo badge

## `0.4.7+tgom.21-elecrow10` — 2026-12-03 22:47
- **Binary:** `build-elecrow10/esp32flight.bin` (`2,314,864` bytes, sha256 `3135a8f5bf`)
- **Changes:**
  - Added clickable 3-letter IATA airport tags positioned just below runway strips (+12 px) on both Radar and Ambient Sky Map, with direct label hit-testing and online fallback resolution (route cache, batch `aviationweather.gov`, and `hexdb.io`) plus Unicode punctuation sanitization for `font_pl_*` (main/airports.h, main/airports.c, main/runways.h, main/runways.c, main/ui.c).
  - Added a bottom-left airport detail overlay card (mutually exclusive with the flight card) showing real airport name, IATA code, city, full country name, distance, elevation, local time, sorted human-readable runways with lengths, clean Open-Meteo weather (temperature, condition icon/label, wind), and live Inbound/Outbound route lists with city, country, and airport code (main/weather.h, main/weather.c, main/metar.h, main/metar.c, main/ui.c).

## `0.4.7+tgom.20-elecrow10` — 2026-12-03 20:49
- **Binary:** `build-elecrow10/esp32flight.bin` (`2,293,712` bytes, sha256 `5efb733319`)
- **Changes:**
  - Fetch ADS-B traffic at 2.15x radius_nm (capped at 250 nm) so Radar and Ambient Sky Map fill the full 1024x600 screen with aircraft and 15-min trails while keeping the subtle radius_nm circle as a distance reference (main/flight_task.c, main/ui.c).
  - Keep stats, spotting log, alerts, FlightAware, header count, left list, auto-cycle, MQTT, and web panel strictly scoped to radius_nm, while allowing any visible plane outside the circle to be tapped on Radar or Ambient to inspect its info card (main/flight_task.c, main/ui.c).

## `0.4.7+tgom.19-elecrow10` — 2026-12-03 20:31
- **Binary:** `build-elecrow10/esp32flight.bin` (`2,292,416` bytes, sha256 `f07b01e937`)
- **Changes:**
  - Keep the Radar bottom flight info card open when auto-cycle switches to the next flight; it now only closes when you tap the currently selected plane again (main/ui.c).

## `0.4.7+tgom.18-elecrow10` — 2026-11-30 00:00
- **Binary:** `build-elecrow10/esp32flight.bin` (`2,292,416` bytes, sha256 `2f5103ae89`)
- **Changes:**
  - Added Wake-up display mode (wake_display + wake_radius_nm slider 1-250 nm in Settings Display tab and Web panel): sleeps backlight when no filtered aircraft is within wake radius, wakes directly onto Radar focused on the closest aircraft with its bottom info card open (including during night hours), uses an 18 s exit grace, and re-arms after 30 s of touch inactivity (main/settings.h, main/settings.c, main/lang.h, main/lang.c, main/ui_settings.h, main/ui_settings.c, main/web_server.c, main/ui.c).

## `0.4.7+tgom.17-elecrow10` — 2026-11-29 23:14
- **Binary:** `build-elecrow10/esp32flight.bin` (`2,289,504` bytes, sha256 `29c3435187`)
- **Changes:**
  - Radar bottom info card now stays hidden until you tap a flight (on Radar or in the left list), toggles off when tapping the same flight again, and auto-hides when entering Radar or resuming auto-cycle (main/ui.c).

## `0.4.7+tgom.16-elecrow10` — 2026-11-29 23:05
- **Binary:** `build-elecrow10/esp32flight.bin` (`2,289,504` bytes, sha256 `a4e2039256`)
- **Changes:**
  - Replaced floating selected-plane bubbles on Radar and Ambient Sky Map with a static bottom-left flight info card showing logo, callsign, airline/type, City CODE (CC) origin/destination, progress bar, altitude, speed, % complete, km to go, and ETA (main/ui.c).

## `0.4.7+tgom.15-elecrow10` — 2026-11-29 18:01
- **Binary:** `build-elecrow10/esp32flight.bin` (`2,288,544` bytes, sha256 `84d034614b`)
- **Changes:**
  - Moved route label (e.g. ZRH > BUD) in the left flight list right below the aircraft type and increased row height to 68 px so altitude/speed/distance never overlaps the route (main/ui.c).

## `0.4.7+tgom.14-elecrow10` — 2026-11-29 17:52
- **Binary:** `build-elecrow10/esp32flight.bin` (`2,288,544` bytes, sha256 `3e0f403624`)
- **Changes:**
  - Route Map (VIEW_MAP) now shows a 5 s world-map overview while zooming tiles load in the background, then reveals the zoomed route/rain map for 10 s (15 s total per flight) before auto-cycling (main/ui.c).
  - Fixed emb_release() freeing boot-allocated s_emb_tiles so Route Map zoomed tiles keep working after switching away and returning to Route Map (main/ui.c).

## `0.4.7+tgom.13-elecrow10` — 2026-11-29 17:43
- **Binary:** `build-elecrow10/esp32flight.bin` (`2,288,032` bytes, sha256 `0cee97244f`)
- **Changes:**
  - Auto-cycle interval raised to 10 s on Radar and 30 s on Route Map (counted after map tiles finish loading), with a 30 s hold after any manual selection/touch (main/ui.c).
  - Fixed Route Map (VIEW_MAP) tile-loading race so auto-cycle never switches planes mid-download and stale in-flight tiles are discarded instead of flashing over a newly selected flight (main/ui.c).

## `0.4.7+tgom.12-elecrow10` — 2026-11-29 17:28
- **Binary:** `build-elecrow10/esp32flight.bin` (`2,287,904` bytes, sha256 `316ecb83bf`)
- **Changes:**
  - Keep selected aircraft trail at uniform 2 px width (still FR24 red-orange at full opacity on Radar and Ambient Sky Map) (main/ui.c).

## `0.4.7+tgom.11-elecrow10` — 2026-11-29 17:21
- **Binary:** `build-elecrow10/esp32flight.bin` (`2,287,904` bytes, sha256 `605e423fae`)
- **Changes:**
  - Selected aircraft keeps uniform size and turns FR24-style red-orange (#ff4d2e) on Radar and Ambient Sky Map (main/ui.c).
  - Selected aircraft trail turns red-orange, 4 px wide at full opacity, raised above unselected trails/planes; smooth-motion tap hit-testing on Ambient Sky Map now uses displayed coordinates (main/ui.c).

## `0.4.7+tgom.10-elecrow10` — 2026-11-29 17:00
- **Binary:** `build-elecrow10/esp32flight.bin` (`2,287,392` bytes, sha256 `babc49f555`)
- **Changes:**
  - Extended aircraft trail history to ~15 minutes (TRAIL_LEN = 114 at 8 s polling) and moved trail storage to PSRAM to save ~20 KB internal RAM (main/trails.h, main/trails.c, main/ui.c, main/ui_map.c).
  - Made Settings switch labels clickable, expanded switch touch hitboxes (+12 px), and added bottom scroll padding on the Filters tab so Aircraft trails is easy to tap (main/ui_settings.c).

## `0.4.7+tgom.9-elecrow10` — 2026-11-29 16:48
- **Binary:** `build-elecrow10/esp32flight.bin` (`2,287,008` bytes, sha256 `3fdafffe75`)
- **Changes:**
  - Added opt-in Aircraft trails setting (off by default, NVS key 'trails') in touchscreen Settings (Filters/Layers tab) and Web panel (Filters card), localized for EN/PL/HU.
  - Rendered altitude-colored trails behind all visible aircraft on Radar (map & polar) and Ambient sky-map screensaver, keeping trail tips aligned behind smoothly gliding planes (main/ui.c).
  - Clarified Smooth motion (~8s delay) wording in Settings and Web panel (main/lang.c, main/web_server.c).

## `0.4.7+tgom.8-elecrow10` — 2026-11-29 16:29
- **Binary:** `build-elecrow10/esp32flight.bin` (`2,282,896` bytes, sha256 `cd457d21b1`)
- **Changes:**
  - Switched Smooth aircraft motion from dead-reckoning to FR24-style chord-clamped cubic Hermite interpolation between consecutive fixes (u in [0..1]) with path-tangent heading alignment so aircraft never fly backwards or crab sideways on turns/stale fixes (main/ui.c, main/web_server.c).

## `0.4.7+tgom.7-elecrow10` — 2026-11-29 16:10
- **Binary:** `build-elecrow10/esp32flight.bin` (`2,281,040` bytes, sha256 `88f12b49bb`)
- **Changes:**
  - Added opt-in Smooth aircraft motion setting (off by default, NVS key 'smooth') in touchscreen Settings (System tab) and Web panel (Display card), localized for EN/PL/HU.
  - Implemented 10 Hz hybrid dead-reckoning + soft exponential error blending in ui.c (with ADS-B track_rate and seen_pos support) across Radar, Ambient, and Detail map views.
  - Reverted obslog batching experiment on develop.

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
