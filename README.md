# Heltec Wireless Paper V1.2 – SparkMiner Build

This fork adds a separate PlatformIO target for the Heltec Wireless Paper V1.2 display:

- Board: ESP32-S3 (`esp32-s3-devkitc-1`)
- Display: E0213A367-BW
- Display driver: Heltec's V1.2 SSD1682 driver sequence
- PlatformIO environment: `wireless-paper-v12`

The original `wireless-paper` environment and V1.1 driver are kept separate and unchanged.

## Build on GitHub (no local computer required)

1a. Download Release File https://github.com/ozeanruderin-beep/SparkMiner-Wireless-Paper-V1.2/releases/tag/Firmware

or

1b. Commit the V1.2 source changes and the workflow file in `.github/workflows/build-wireless-paper-v12.yml` to your fork's default branch.
2. Open the repository on GitHub.
3. Select **Actions**.
4. Select **Build Wireless Paper V1.2 Firmware**.
5. Press **Run workflow**, keep the default branch selected, then press the green **Run workflow** button.
6. Wait for the run to finish successfully.
7. Open the completed run and download the artifact named **SparkMiner-Wireless-Paper-V1.2**.

The artifact contains the generated `.bin` files, including the merged factory image and the update image when the PlatformIO post-build step produces both.

## Important test limitation

The V1.2 implementation uses full display refreshes. The V1.1 partial-refresh LUT and old-image RAM handling are not used by the V1.2 build. A successful GitHub Actions build confirms compilation only; the display initialization, image orientation, and refresh behavior still need to be tested on a physical Wireless Paper V1.2 board.
