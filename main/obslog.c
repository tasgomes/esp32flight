#include "obslog.h"

#include <stdio.h>
#include <sys/stat.h>
#include <time.h>
#include <unistd.h>
#include "esp_log.h"

static const char *TAG = "obslog";

#define OBSLOG_MAX_BYTES (256 * 1024)

static FILE *obslog_open_append(void)
{
    struct stat st;
    if (stat(OBSLOG_PATH, &st) == 0 && st.st_size > OBSLOG_MAX_BYTES) {
        unlink(OBSLOG_OLD_PATH);
        rename(OBSLOG_PATH, OBSLOG_OLD_PATH);
        ESP_LOGI(TAG, "rotated log");
    }
    return fopen(OBSLOG_PATH, "a");
}

static void obslog_write_line(FILE *f, long long ts,
                              const aircraft_t *ac, const char *airline)
{
    fprintf(f, "%lld\t%s\t%s\t%s\t%s\n",
            ts,
            ac->hex,
            ac->callsign[0] ? ac->callsign : "-",
            ac->type_icao[0] ? ac->type_icao : "-",
            airline != NULL && airline[0] ? airline : "-");
}

void obslog_append(const aircraft_t *ac, const char *airline)
{
    FILE *f = obslog_open_append();
    if (f == NULL) {
        return;
    }
    obslog_write_line(f, (long long)time(NULL), ac, airline);
    fclose(f);
}

void obslog_append_batch(const aircraft_t *const *acs, int count)
{
    if (acs == NULL || count <= 0) {
        return;
    }
    FILE *f = obslog_open_append();
    if (f == NULL) {
        return;
    }
    long long ts = (long long)time(NULL);
    for (int i = 0; i < count; i++) {
        if (acs[i] != NULL) {
            obslog_write_line(f, ts, acs[i], NULL);
        }
    }
    fclose(f);
}
