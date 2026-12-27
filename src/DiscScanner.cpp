#include "DiscScanner.h"

#ifdef _WIN32
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>
#endif

QVector<OpticalDrive> DiscScanner::scan()
{
    QVector<OpticalDrive> drives;

#ifdef _WIN32
    const DWORD driveMask = GetLogicalDrives();

    if (driveMask == 0)
        return drives;

    for (wchar_t letter = L'A'; letter <= L'Z'; ++letter)
    {
        const DWORD bit = 1u << (letter - L'A');

        if ((driveMask & bit) == 0)
            continue;

        wchar_t root[] = { letter, L':', L'\\', L'\0' };

        if (GetDriveTypeW(root) != DRIVE_CDROM)
            continue;

        OpticalDrive drive;
        drive.rootPath = QString::fromWCharArray(root);
        drive.displayName =
            QStringLiteral("Unidade \u00D3ptica (%1)")
                .arg(QChar(letter));

        wchar_t volumeName[MAX_PATH] = {};
        wchar_t fileSystemName[MAX_PATH] = {};

        DWORD serialNumber = 0;
        DWORD maxComponentLength = 0;
        DWORD fileSystemFlags = 0;

        const UINT previousErrorMode =
            SetErrorMode(SEM_FAILCRITICALERRORS |
                         SEM_NOOPENFILEERRORBOX);

        const BOOL infoOk = GetVolumeInformationW(
            root,
            volumeName,
            MAX_PATH,
            &serialNumber,
            &maxComponentLength,
            &fileSystemFlags,
            fileSystemName,
            MAX_PATH
        );

        SetErrorMode(previousErrorMode);

        if (infoOk)
        {
            drive.volumeSerialNumber = static_cast<quint32>(serialNumber);
            drive.volumeLabel = QString::fromWCharArray(volumeName);
            drive.fileSystem = QString::fromWCharArray(fileSystemName);
            drive.ready = true;
        }

        if (drive.ready && !drive.volumeLabel.isEmpty())
        {
            drive.displayName =
                QStringLiteral("%1 \u2014 %2")
                    .arg(drive.displayName)
                    .arg(drive.volumeLabel);
        }

        drives.push_back(drive);
    }
#endif

    return drives;
}
