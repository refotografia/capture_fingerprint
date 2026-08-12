#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <fprint.h>

int main(void)
{
    GError *error = NULL;
    FpContext *ctx;
    GPtrArray *devices;
    FpDevice *dev;
    FpImage *image;

    ctx = fp_context_new();

    devices = fp_context_get_devices(ctx);

    if (devices->len == 0) {
        fprintf(stderr, "No fingerprint devices found.\n");
        g_ptr_array_unref(devices);
        g_object_unref(ctx);
        return 1;
    }

    dev = g_ptr_array_index(devices, 0);

    printf("Opening fingerprint reader...\n");

    if (!fp_device_open_sync(dev, NULL, &error)) {
        fprintf(stderr, "Could not open device: %s\n", error->message);
        g_error_free(error);
        g_ptr_array_unref(devices);
        g_object_unref(ctx);
        return 1;
    }

    printf("Place your finger on the reader...\n");

    image = fp_device_capture_sync(dev, TRUE, NULL, &error);

    if (!image) {
        fprintf(stderr, "Capture failed: %s\n", error->message);
        g_error_free(error);
        fp_device_close_sync(dev, NULL, NULL);
        g_ptr_array_unref(devices);
        g_object_unref(ctx);
        return 1;
    }

    {
        guint width;
        guint height;
        gsize len;
        const guchar *data;
        FILE *f;

        width = fp_image_get_width(image);
        height = fp_image_get_height(image);
        data = fp_image_get_data(image, &len);

        printf("Capture successful!\n");
        printf("Image size: %u x %u\n", width, height);
        printf("Image data: %zu bytes\n", len);

        time_t now = time(NULL);
	struct tm *t = localtime(&now);
	char filename[64];

	strftime(filename, sizeof(filename),
       		 "finger_%Y-%m-%d_%H-%M-%S.pgm", t);

	f = fopen(filename, "wb");

        if (!f) {
            perror("finger_001.pgm");
            g_object_unref(image);
            fp_device_close_sync(dev, NULL, NULL);
            g_ptr_array_unref(devices);
            g_object_unref(ctx);
            return 1;
        }

        fprintf(f, "P5\n%u %u\n255\n", width, height);
        fwrite(data, 1, len, f);

        fclose(f);

        printf("Saved: %s\n", filename);
    }

    g_object_unref(image);

    fp_device_close_sync(dev, NULL, NULL);
    g_ptr_array_unref(devices);
    g_object_unref(ctx);

    return 0;
}
