#include "storage.h"
#include "config.h"
#include <stdio.h>
#include <stdlib.h>

unsigned g_io_ops = 0;
static unsigned s_error_count = 0;

static FILE *open_file_checked(const char *filename, const char *mode) {
    FILE *fp = fopen(filename, mode);
    if (!fp) {
        s_error_count++;
        LOG_DEBUG("open failed for %s (mode %s), errors=%u", filename, mode, s_error_count);
    }
    return fp;
}

int storage_save_all(const char *filename, const Drone *items, size_t count) {
    FILE *fp = open_file_checked(filename, "wb");
    if (!fp) return 0;

    size_t written = fwrite(items, sizeof(Drone), count, fp);
    g_io_ops++;
    LOG_DEBUG("saved %zu/%zu records to %s", written, count, filename);
    fclose(fp);
    return written == count;
}

Drone *storage_load(const char *filename, size_t *out_count) {
    if (out_count) *out_count = 0;
    FILE *fp = open_file_checked(filename, "rb");
    if (!fp) return NULL;

    if (fseek(fp, 0, SEEK_END) != 0) {
        fclose(fp);
        return NULL;
    }
    long size = ftell(fp);
    rewind(fp);

    if (size <= 0 || (size % (long)sizeof(Drone)) != 0) {
        fclose(fp);
        return NULL;
    }

    size_t count = (size_t)size / sizeof(Drone);
    Drone *buf = (Drone *)malloc((size_t)size);
    if (!buf) {
        fclose(fp);
        return NULL;
    }

    size_t read_n = fread(buf, sizeof(Drone), count, fp);
    g_io_ops++;
    LOG_DEBUG("loaded %zu/%zu records from %s", read_n, count, filename);
    fclose(fp);

    if (out_count) *out_count = read_n;
    return buf;
}

int storage_update_at(const char *filename, size_t index, const Drone *item) {
    if (!item) return 0;
    FILE *fp = open_file_checked(filename, "rb+");
    if (!fp) return 0;

    long offset = (long)(index * sizeof(Drone));
    if (fseek(fp, offset, SEEK_SET) != 0) {
        fclose(fp);
        return 0;
    }

    size_t written = fwrite(item, sizeof(Drone), 1, fp);
    g_io_ops++;
    LOG_DEBUG("updated record %zu at offset %ld", index, offset);
    fclose(fp);
    return written == 1;
}
