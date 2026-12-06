# CMFileManager PSP [![C/C++ CI](https://github.com/joel16/CMFileManager-PSP/actions/workflows/c-cpp.yml/badge.svg?branch=next)](https://github.com/joel16/CMFileManager-PSP/actions/workflows/c-cpp.yml) ![Github latest downloads](https://img.shields.io/github/downloads/joel16/CMFileManager-PSP/total.svg)

CMFileManager PSP is a PSP application built using the unofficial PSPSDK and [glib2d (modded)](https://github.com/joel16/gLib2D). The user interface in this homebrew is heavily inspired and based on the LineageOS/CM file manager. The aim of this project is to provide a stable and up to date file manager that makes use of updated tools, whilst offering a modernized and user friendly interace. CMFileManager PSP is the **only** homebrew that properly uses the 'move' function correctly for moving files/folder from one place to another. Unlike other file managers for PSP which copies a file from one place to another and then deletes it, which can take a while depending on the file size.

<p align="center">
  <img src="https://i.imgur.com/VhxiN0s.png" alt="CMFileManager-PSP"/>
</p>

**Features:**

- Copy files/folders.
- Move files/folders.
- Delete files/folders.
- Multi file handling functions for copy/move/delete.
- Edit text files. (Supported extensions include .JSON, .INI, .CFG, .LOG, .TXT and .MD)
- File properties. (File size, creation time, modification time, access times, permissions)
- Creating directories.
- Renaming files/folders.
- Image viewer (BMP, GIF - non animated, JPG/JPEG, PGM, PPM, PNG, PSG, TGA and TIFF).
- Dark theme mode.
- Extract metadata from homebrew (Eboots) or ISOs. (ICON0.PNG, ICON1.PMF, PIC0.PNG, PIC1.PNG, SND0.AT3)
- Browse other drives like flah0, flash1 and UMD (if not using PSP Go).
- Support for both ef0:/ (internal) and ms0:/ (external) drives on PSP Go.
- Screenshots in .PNG format. Use L + R to capture a screenshot.
- Audio Player 16-Bit short 41K - 48K Hz. (FLAC, IT, MOD, MP3, OGG, OPUS, S3M, WAV and XM)
- FTP connection
- SMB2 network shares as smb0:/ (optional, see below)
- Extract archives (7Z, LZMA, RAR, TAR and ZIP)


**FTP Mode Instructions:**
1. Press *START* to open settings menu and select `FTP connection`.
3. Select a network connection when the Network dialog pops up.
4. After it is connected successfully, a message will appear saying `FTP Connection established IP:Port`. Use an FTP client like WinSCP and enter the IP and port (1337) and make sure to use anonymous login.
6. Once an FTP connection is established from your server, you *may* not see any folders or files. If this is the case, you can manually enter the path of the device like `ip:port/ms0:` (A real example would look something like: `127.0.0.1:1337/ms0:`)


**SMB Share Instructions (smb0:/):**
1. Build `smb2fs.prx` and `smb2net.prx` from the `psp` branch of [usmb2](https://github.com/sahlberg/usmb2) (`make -f Makefile.psp && make -f Makefile.psp-net`) and copy both to `ms0:/PSP/GAME/CMFileManager/`, next to `fs_driver.prx`.
2. Create `ms0:/SYS-CONF/SMB2.CNF` (`ef0:/SYS-CONF/SMB2.CNF` on a PSP Go) with five lines per share:
```
NAME=Share
USERNAME=user
PASSWORD=password
SERVER=192.168.0.10
SHARE=share
```
3. `smb0:/` now shows in the menubar. Select it, then pick a network connection when the Network dialog pops up. Each share is a folder named after `NAME`.
4. Problems are logged to `ms0:/smb2fs.log`. Note that an access point with client (AP) isolation stops the PSP from reaching the server.


**Buttons:**

- Press *DPAD Up* to move the cursor up.
- Press *DPAD Right* to move the cursor down.
- Press *DPAD Left* to position the cursor to the start of the directory.
- Press *DPAD Right* to position the cursor to the end of the directory.
- Press *Start* to open settings.
- Press *Select* to open menubar.
- Press *Triangle* to bring up file options.
- Press *enter button (depending on your region)* to enter directory/open file.
- Press *cancel button (depending on your region)* to go back to previous directory/menu.
- Press *L + R* to caputre screenshot.
- Press *Home* to display exit dialog.
- Press *Start* on FTP mode or Audio player to disable/enable screen to save battery.


**Image Viewer controls:**
- L/R - Rotate anti-clockwise/clockwise
- Up/Down - Zoom in/out
- Select - Help menu
- Left/Right - Previous/Next image
- Analog stick - Position image after zoom
- Triangle - Flip vertically
- Square - Flip horizantally
