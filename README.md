# Microsoft Fingerprint Reader Image Capture

A small Linux experiment for capturing fingerprint images from an old Microsoft Fingerprint Reader using `libfprint`.

The reader is identified by USB as:

```text
045e:00bd Microsoft Corp. Fingerprint Reader
```

`libfprint` identifies it as a:

```text
Digital Persona U.are.U 4000/4000B/4500
```

The program captures an image through the `libfprint` API and saves it as an uncompressed 8-bit grayscale PGM file.

## Why?

This started as an experiment with an obsolete USB fingerprint reader found among discarded hardware.

Rather than using the device for fingerprint authentication, the goal is simply to access the image produced by the sensor and preserve it as a normal image file.

## Requirements

- Linux
- GCC
- `libfprint-2`
- `libfprint-2-dev`
- `pkg-config`
- A supported Digital Persona fingerprint reader

On Debian/MX Linux:

```bash
sudo apt install libfprint-2-2 libfprint-2-dev pkg-config gcc
```

## Compile

```bash
gcc capture_fingerprint.c -o capture_fingerprint \
    $(pkg-config --cflags --libs libfprint-2)
```

## USB permissions

The fingerprint reader is a USB device and normally requires permission to access its device node.

Instead of running the capture program as root, this project uses a small `udev` rule to give members of the `plugdev` group read/write access to the reader.

Create:

```text
/etc/udev/rules.d/70-microsoft-fingerprint.rules
```

with:

```text
SUBSYSTEM=="usb", ATTR{idVendor}=="045e", ATTR{idProduct}=="00bd", MODE="0660", GROUP="plugdev"
```

Make sure your user belongs to `plugdev`:

```bash
groups
```

If necessary:

```bash
sudo usermod -aG plugdev "$USER"
```

Then reload the rules:

```bash
sudo udevadm control --reload-rules
sudo udevadm trigger
```

Unplug and reconnect the fingerprint reader.

The resulting USB device should have permissions similar to:

```text
crw-rw---- 1 root plugdev ... /dev/bus/usb/005/003
```

The bus and device numbers will vary.

The capture program can then be run normally, without `sudo`:

```bash
./capture_fingerprint
```

## Capture

The program waits for a finger to be placed on the reader and saves the resulting image using the current date and time.

Example:

```text
Opening fingerprint reader...
Place your finger on the reader...
Capture successful!
Image size: 384 x 290
Image data: 111360 bytes
Saved: finger_2026-08-12_11-00-43.pgm
```

The timestamp format is:

```text
finger_YYYY-MM-DD_HH-MM-SS.pgm
```

This makes filenames naturally sortable by capture time.

## Image format

The images are saved using the binary PGM (`P5`) format.

For the current reader, the captured image is:

```text
384 × 290 pixels
```

with:

```text
111360 bytes
```

of 8-bit grayscale image data.

The numbers correspond exactly:

```text
384 × 290 = 111360
```

A typical PGM file begins with:

```text
P5
384 290
255
```

followed by the image data.

PGM files can be opened directly by many image-processing programs, including GIMP.

They can also be converted to PNG with ImageMagick:

```bash
magick finger_2026-08-12_11-00-43.pgm \
        finger_2026-08-12_11-00-43.png
```

## Important note about "raw" images

The image saved by this program is the image returned by the `libfprint` driver through its `FpImage` API.

It should therefore not necessarily be considered the electrically raw output of the fingerprint sensor. The driver may perform processing or normalization before exposing the image.

Determining how closely this image corresponds to the original sensor data would require further investigation of the Digital Persona device and its USB protocol.

## Status

Experimental, but working.

Tested with:

- Microsoft Fingerprint Reader `045e:00bd`
- Digital Persona U.are.U 4000/4000B/4500
- `libfprint` 1.94.9
- Debian Trixie / MX Linux
- x86_64

Successful capture:

```text
384 × 290
8-bit grayscale
111360-byte image
```

The device can be accessed by a normal user through the `plugdev` udev rule; `sudo` is not required for image capture.

## License

[Choose a license appropriate for your project.]