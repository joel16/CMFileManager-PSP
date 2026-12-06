#include <pspumd.h>

#include "colours.h"
#include "config.h"
#include "fs.h"
#include "g2d.h"
#include "gui.h"
#include "log.h"
#include "net.h"
#include "textures.h"
#include "utils.h"

namespace GUI {
    static int selection = 0;
    static float pos_x = -180.f;
    static const float pos_x_bounds = 0.f;

    void HandleMenubarAnim(float &delta) {
        pos_x += delta;
        
        if (pos_x > 0)
            pos_x = pos_x_bounds;
    }

    struct MenubarDev {
        const char *label;
        const char *cwd;
        BROWSE_STATE state;
        int secure;
        const char *assign_dev;
        const char *assign_block;
        const char *assign_fs;
        int umd;
    };

    /* Memory stick devices, then smb0:, then the developer devices. */
    static int MenubarDevices(MenubarDev *dev, int maxn) {
        int n = 0;

        if (n < maxn) {
            if (isPSPGo && !isMSInserted)
                dev[n++] = { "ef0:/", "ef0:", BROWSE_STATE_INTERNAL, 0, nullptr, nullptr, nullptr, 0 };
            else
                dev[n++] = { "ms0:/", "ms0:", BROWSE_STATE_EXTERNAL, 0, nullptr, nullptr, nullptr, 0 };
        }

        if ((isPSPGo && isMSInserted) && (n < maxn))
            dev[n++] = { "ef0:/", "ef0:", BROWSE_STATE_INTERNAL, 1, nullptr, nullptr, nullptr, 0 };

        if (Net::SmbConfigured() && (n < maxn))
            dev[n++] = { "smb0:/", "smb0:", BROWSE_STATE_SMB, 0, nullptr, nullptr, nullptr, 0 };

        if (cfg.dev_options) {
            if (n < maxn)
                dev[n++] = { "flash0:/", "flash0:/", BROWSE_STATE_FLASH0, 1, "flash0:", "lflash0:0,0", "flashfat0:", 0 };
            if (n < maxn)
                dev[n++] = { "flash1:/", "flash1:/", BROWSE_STATE_FLASH1, 1, "flash1:", "lflash0:0,1", "flashfat1:", 0 };
            if (n < maxn)
                dev[n++] = { "flash2:/", "flash2:/", BROWSE_STATE_FLASH2, 1, "flash2:", "lflash0:0,2", "flashfat2:", 0 };
            if (n < maxn)
                dev[n++] = { "flash3:/", "flash3:/", BROWSE_STATE_FLASH3, 1, "flash3:", "lflash0:0,3", "flashfat3:", 0 };
            if (!isPSPGo && (n < maxn))
                dev[n++] = { "disc0:/", "disc0:/", BROWSE_STATE_UMD, 1, nullptr, nullptr, nullptr, 1 };
        }

        return n;
    }

    static void AssignBlock(const char *dev, const char *block, const char *fat) {
        unsigned int ret = 0;

        if ((R_FAILED(ret = sceIoUnassign(dev))) && (ret != 0x80020321))
            Log::Error("sceIoUnassign(%s) failed: 0x%x\n", dev, ret);

        if (R_FAILED(ret = sceIoAssign(dev, block, fat, IOASSIGN_RDWR, nullptr, 0)))
            Log::Error("sceIoAssign(%s) failed: 0x%x\n", dev, ret);
    }

    void DisplayMenubar(void) {
        MenubarDev dev[8];
        int n = MenubarDevices(dev, 8);
        int i;
        /* Seven rows of 30 would run off the screen */
        int row = (n > 6)? 26 : 30;
        float text_y = 90 + ((row - (font->glyph->height - 6)) / 2);

        G2D::DrawImage(bg_header, pos_x, 18);
        G2D::DrawRect(pos_x, 90, 180, 254, BG_COLOUR);
        G2D::DrawRect(pos_x + 180, 18, 480, 254, G2D_RGBA(0, 0, 0, cfg.dark_theme? 50 : 80));
        G2D::DrawRect(pos_x, 90 + (row * selection), 180, row, SELECTOR_COLOUR);

        G2D::FontSetStyle(1.f, cfg.dark_theme? WHITE : BLACK, INTRAFONT_ALIGN_LEFT);

        for (i = 0; i < n; i++) {
            if (dev[i].secure)
                G2D::DrawImage(icon_secure[cfg.dark_theme], pos_x + 10, 92 + (row * i) - (30 - row) / 2);
            else
                G2D::DrawImage(icon_sd[cfg.dark_theme], pos_x + 10, 92 + (row * i) - (30 - row) / 2);

            G2D::DrawText(pos_x + 50, text_y + (row * i), dev[i].label);
        }
    }

    void ControlMenubar(MenuItem &item, int &ctrl) {
        if (ctrl & PSP_CTRL_UP)
            selection--;
        else if (ctrl & PSP_CTRL_DOWN)
            selection++;
            
        MenubarDev dev[8];
        int n = MenubarDevices(dev, 8);

        Utils::SetMax(selection, 0, n - 1);
        Utils::SetMin(selection, n - 1, 0);
        
        if (Utils::IsButtonPressed(PSP_CTRL_ENTER)) {
            unsigned int ret = 0;
            MenubarDev *chosen = &dev[selection];

            if (chosen->assign_dev)
                AssignBlock(chosen->assign_dev, chosen->assign_block, chosen->assign_fs);

            if (chosen->umd && (sceUmdCheckMedium() != 0)) {
                if (R_FAILED(ret = sceUmdActivate(1, "disc0:")))
                    Log::Error("sceUmdActivate(disc0) failed: 0x%x\n", ret);

                if (R_FAILED(ret = sceUmdWaitDriveStat(PSP_UMD_READY)))
                    Log::Error("sceUmdWaitDriveStat() failed: 0x%x\n", ret);
            }

            /* Brings up the access point and loads smb2fs.prx and smb2net.prx. */
            if ((chosen->state == BROWSE_STATE_SMB) && !Net::StartSmb())
                return;

            cfg.cwd = chosen->cwd;
            device = chosen->state;
            
            pos_x -= 10.0;
            pos_x = -180;
            FS::GetDirList(cfg.cwd, item.entries);
            if ((device == BROWSE_STATE_FLASH0) || (device == BROWSE_STATE_FLASH1) || (device == BROWSE_STATE_FLASH2) || (device == BROWSE_STATE_FLASH3))
                cfg.cwd.pop_back();

            item.state = MENU_STATE_FILEBROWSER;
        }
        else if ((Utils::IsButtonPressed(PSP_CTRL_CANCEL)) || (Utils::IsButtonPressed(PSP_CTRL_SELECT))) {
            pos_x -= 10.0;
            pos_x = -180;
            item.state = MENU_STATE_FILEBROWSER;
        }
    }
}
