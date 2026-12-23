# Changelog

All notable changes to this project are documented here.
The format follows [Keep a Changelog](https://keepachangelog.com/en/1.1.0/) and the project uses [semantic versioning](https://semver.org).

## [Unreleased]

- App icon, installed in the hicolor icon theme (SVG and PNG sizes) and used by the application menu entry.
- The desktop entry is now named `io.github.soliTR.gamepad-tester.desktop`, and the window reports the same app ID, so docks and window lists show the icon. A manually installed `gamepad-tester.desktop` from an earlier version can be deleted.
- AppStream metadata (`io.github.soliTR.gamepad-tester.metainfo.xml`) with description, screenshots and releases, installed to `share/metainfo` so software centers can show the program.

## [1.1.0] - 2026-12-09

Deeper tests for worn controllers and a test report.

- Overview tab: polling rate of the controller and its jitter, measured from the input event timestamps of the last second, with the standard rate it matches (125 to 8000 Hz) and a live graph of the last 10 seconds.
- Test report: `S` (or the button in the Overview tab) saves all results as a Markdown file in the documents folder: controller data, polling rate, button checklist with chatter, trigger test, stick drift rest and circle tests, gyro rest test; tests not run are marked.
- Buttons tab: chatter detection; a button that is pressed again less than 10 ms after it was released (one press registered as two, typical for worn buttons) is counted and marked in red.
- Sticks tab: trigger test showing per trigger the maximum travel reached, the first value it registers and the number of steps (resolution); digital triggers are recognized.

## [1.0.0] - 2026-11-18

First release.

- Seven test tabs: overview, buttons with checklist, sticks, stick drift (rest test and circle test), rumble, gyro with 3D view and gyro rest test, extras (touchpad, LED color, player LED, battery).
- Tested with the PS5 DualSense, an 8BitDo Ultimate 2 and the Nintendo Switch 2 Pro Controller (USB).
- Hotplug and switching between several connected controllers.
- Portable release archives for x86_64 and aarch64 with SDL 3.4.20 built in, SHA-256 checksums and signed build provenance.
- `--version` and `--help` options.

[1.1.0]: https://github.com/soliTR/gamepad-tester/releases/tag/v1.1.0
[1.0.0]: https://github.com/soliTR/gamepad-tester/releases/tag/v1.0.0
