#pragma once

namespace Net {
    bool InitFTP(char *string);
    void ExitFTP(void);
    /* ms0:/SYS-CONF/SMB2.CNF, or ef0:/SYS-CONF/SMB2.CNF on a PSP Go. */
    bool SmbConfigured(void);
    /* Same network dialog as FTP, then loads smb2fs.prx and smb2net.prx once an access point is up. */
    bool StartSmb(void);
}
