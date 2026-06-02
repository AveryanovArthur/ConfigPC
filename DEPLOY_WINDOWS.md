# ConfigPC Windows Deployment Guide

## 1) Build Release

1. Open project in Qt Creator.
2. Select `Release` kit configuration.
3. Build project (`Build -> Build Project`).
4. Confirm `ConfigPC.exe` exists in your release build folder.

## 2) Prepare distribution folder

1. Create folder, for example: `ConfigPC_Windows_dist`.
2. Copy `ConfigPC.exe` into this folder.
3. Copy project data folder so relative path stays valid:
   - `data/components.json`
4. Open **Qt 6 terminal** from Start menu.
5. Change directory to your dist folder:
   - `cd C:\path\to\ConfigPC_Windows_dist`
6. Run:
   - `windeployqt ConfigPC.exe`

After this command you must see Qt dependencies:
- `Qt6Core.dll`, `Qt6Gui.dll`, `Qt6Widgets.dll`
- `platforms\qwindows.dll`
- `imageformats\...`

## 3) Verify on clean machine

1. Run `ConfigPC.exe` from dist folder.
2. Check component selection and compatibility report.
3. Zip folder:
   - `ConfigPC_Windows_dist.zip`
4. Test archive on another PC without Qt.

## 4) Build installer (Inno Setup)

1. Install Inno Setup.
2. Open `installer/ConfigPC.iss`.
3. Update `SourcePath` constant in script to your real dist folder.
4. Compile script and get `setup.exe`.
5. Test install/uninstall from Control Panel.
