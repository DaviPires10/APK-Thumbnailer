# APK Thumbnailer

APK Thumbnailer is a small, fast icon extractor for Android APK files, written in C.

It reads an APK directly, resolves the launcher icon declared in `AndroidManifest.xml`, and renders a PNG thumbnail. It supports legacy raster icons, Adaptive Icons, and Vector Drawables without requiring the Android runtime or SDK tools.

It is designed for file managers that implement the [Freedesktop Thumbnail Management Specification](https://specifications.freedesktop.org/thumbnail-spec/thumbnail-spec-latest.html), and installs a `.thumbnailer` definition for `application/vnd.android.package-archive` files.

---

## Why This Project Exists

This project grew out of frustration with the lack of lightweight alternatives that could extract APK icons without depending on Android SDK tools or a Java runtime. It was also a personal exercise driven by curiosity: learning C and its low-level tooling while exploring the internals of the Android resource and binary XML formats.

The goal is a small native program that does one job directly, with minimal dependencies and no Android build chain.

---

## Features

- Extracts PNG and WebP launcher icons.
- Renders Adaptive Icons, including color and drawable backgrounds and foregrounds.
- Renders Vector Drawables by converting Android Vector XML to SVG.
- Resolves references through `resources.arsc`.
- Selects appropriate resource configurations, preferring default, non-night, non-localized resources while preserving density-based icon selection.
- Resolves common Android framework colors such as black, white, and transparent.
- Handles Android Binary XML (AXML) for manifests and icon resources.
- Works as a standalone CLI tool and as an installed Freedesktop thumbnailer.

---

## Dependencies

Build requirements:

- [libzip](https://libzip.org)
- [cairo](https://cairographics.org)
- [librsvg](https://wiki.gnome.org/Projects/LibRsvg)
- [libwebp](https://developers.google.com/speed/webp)
- [Meson](https://mesonbuild.com)
- [Ninja](https://ninja-build.org)
- A C compiler with C99 support (GCC or Clang)

---

## Building

```bash
meson setup build
meson compile -C build
```

The executable is created at:

```bash
build/apk-thumbnailer
```

---

## Installation

```bash
sudo meson install -C build
```

This installs:

- `apk-thumbnailer` into `$prefix/bin`
- `apk-thumbnailer.thumbnailer` into `$prefix/share/thumbnailers`

The installed `.thumbnailer` file lets compatible file managers generate APK thumbnails automatically.

---

## Usage

```bash
apk-thumbnailer -i input.apk -o output.png -s SIZE
```

### Options

| Option          | Description                                      |
| --------------- | ------------------------------------------------ |
| `-i, --input`   | Input APK file                                   |
| `-o, --output`  | Output PNG file                                  |
| `-s, --size`    | Requested thumbnail size in pixels (square)      |
| `-v, --verbose` | Enable verbose output                            |
| `-h, --help`    | Show help message                                |

Example:

```bash
apk-thumbnailer -i app.apk -o thumbnail.png -s 256
```

---

## How It Works

1. Opens the APK as a ZIP archive and reads `AndroidManifest.xml`.
2. Parses the binary manifest to find the application icon resource ID.
3. Reads `resources.arsc`, resolves references, and selects the best matching configuration for the icon path and colors.
4. Loads the icon resource and identifies its format by magic bytes: PNG, WebP, or Android Binary XML.
5. For Adaptive Icons, resolves the `<background>` and `<foreground>` layers. Layers may be colors, raster images, or vector drawables.
6. For Vector Drawables, converts Android vector XML into SVG, resolves referenced colors and drawables, and rasterizes it with librsvg.
7. Renders and composites the layers with cairo, scales to the requested size, and writes the PNG thumbnail.

---

## Supported Icon Types

| Icon type | Handling |
| --- | --- |
| PNG launcher icon | Decoded and scaled with cairo |
| WebP launcher icon | Decoded with libwebp and scaled with cairo |
| Adaptive Icon XML | Loads background and foreground layers, then composites them |
| Vector Drawable XML | Converted to SVG and rasterized with librsvg |
| Color drawable XML | Resolved as a solid color surface |

---

## Limitations

- APK split resources are not supported.
- Only the main `android:icon` manifest attribute is considered.
- Framework color resolution covers common built-in colors; device-theme/dynamic color references are not resolved.

---

## License and attribution

This project is a C rewrite of
[kde-thumbnailer-apk](https://github.com/z3ntu/kde-thumbnailer-apk).

Original work:

- Copyright (C) 2013 Ni Hui <shuizhuyuanluo@126.com>
- Copyright (C) 2017-2024 Luca Weiss <luca (at) z3ntu (dot) xyz>

C rewrite and additional work:

- Copyright (C) 2026 Davi Pires <davipiresalvesdacunha2@gmail.com>

The original project is licensed under
`GPL-2.0-only OR GPL-3.0-only OR LicenseRef-KDE-Accepted-GPL`.
This project is distributed under `GPL-3.0-only`; see [LICENSE](LICENSE).

---

## Credits

- [kde-thumbnailer-apk](https://github.com/z3ntu/kde-thumbnailer-apk) by Ni Hui and Luca Weiss for the original implementation and APK parsing logic.
- [Just An Application](https://justanapplication.wordpress.com/tag/androidbinaryxml) for the documentation on the Android Binary XML format.
- [Sens' AndroidBinaryXml Structure Visual](https://raw.githubusercontent.com/senswrong/AndroidBinaryXml/main/AndroidBinaryXml.png) for the visual breakdown of the chunk formats.
- [Android VectorDrawable Documentation](https://developer.android.com/reference/android/graphics/drawable/VectorDrawable.html) for mapping Android attributes to standard vector geometry.
- [avd-to-svg](https://github.com/restorer/avd-to-svg/blob/master/README.md) for providing a reference roadmap on transforming Android Vector Drawables into standard SVG markup.
- [Android Platform Framework ResourceTypes.h](https://android.googlesource.com/platform/frameworks/base/+/master/libs/androidfw/include/androidfw/ResourceTypes.h) for the native implementation layouts of the AXML chunks.
- [Android SDK TypedValue.java](https://github.com/AndroidSDKSources/android-sdk-sources-for-api-level-25/blob/master/android/util/TypedValue.java) for the bit-masking algorithms used to decode dynamic dimensions, fractions, and radix values.
