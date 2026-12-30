#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <dos.h>
#include "mvelib32.h"
#include "sos.h"

_SOS_DIGI_DRIVER sosDriver;

int dword_32D3A0[32]; // fixme
int blaster[7]; // fixme
int hackvar123;

int dword_11A82C = 0;
HANDLE sosDriverHandle = -1; // dword_11A830
HANDLE sosTimerHandle = -1; // dword_11A834

char *cardlist[] = {
    "SB",
    "SBPro",
    "SBProMono",
    "SB16",
    "SB16Mono",
    "SB16-16",
    "SB16Mono-16",
    "PAS",
    "PASMono",
    "PAS-16",
    "PASMono-16",
    "AdlibGold",
    "AdlibGoldMono",
    "AdlibGold-16",
    "AdlibGoldMono-16",
    "Yamaha",
    "Microsoft",
    "MicrosoftMono",
    "Microsoft-16",
    "MicrosoftMono-16",
    "AudioDrive",
    "AudioDriveMono",
    "AudioDrive-16",
    "AudioDriveMono-16",
    "SoundScape",
    "SoundScapeMono",
    "SoundScape-16",
    "SoundScapeMono-16",
    "Gus",
    "GusMono",
    "Gus-16",
    "GusMono-16",
    "GusMax",
    "GusMaxMono",
    "GusMax-16",
    "GusMaxMono-16",
    "WaveJammer",
    "WaveJammerMono",
    "WaveJammer-16",
    "WaveJammerMono-16",
    "Tempocs",
    "TempocsMono",
    "Tempocs-16",
    "TempocsMono-16"
};

unsigned short cardid[] = {
    _SOUND_BLASTER_8_MONO,
    _SOUND_BLASTER_8_ST,
    _SBPRO_8_MONO,
    _SB16_8_ST,
    _SB16_8_MONO,
    _SB16_16_ST,
    _SB16_16_MONO,
    _MV_PAS_8_ST,
    _MV_PAS_8_MONO,
    _MV_PAS_16_ST,
    _MV_PAS_16_MONO,
    _ADLIB_GOLD_8_ST,
    _ADLIB_GOLD_8_MONO,
    _ADLIB_GOLD_16_ST,
    _ADLIB_GOLD_16_MONO,
    _YAMAHA_8_MONO,
    _MICROSOFT_8_ST,
    _MICROSOFT_8_MONO,
    _MICROSOFT_16_ST,
    _MICROSOFT_16_MONO,
    _ESS_AUDIODRIVE_8_ST,
    _ESS_AUDIODRIVE_8_MONO,
    _ESS_AUDIODRIVE_16_ST,
    _ESS_AUDIODRIVE_16_MONO,
    _SOUNDSCAPE_8_ST,
    _SOUNDSCAPE_8_MONO,
    _SOUNDSCAPE_16_ST,
    _SOUNDSCAPE_16_MONO,
    _GUS_8_ST,
    _GUS_8_MONO,
    _GUS_16_ST,
    _GUS_16_MONO,
    _GUS_MAX_8_ST,
    _GUS_MAX_8_MONO,
    _GUS_MAX_16_ST,
    _GUS_MAX_16_MONO,
    _WAVEJAMMER_8_ST,
    _WAVEJAMMER_8_MONO,
    _WAVEJAMMER_16_ST,
    _WAVEJAMMER_16_MONO,
    _TEMPOCS_8_ST,
    _TEMPOCS_8_MONO,
    _TEMPOCS_16_ST,
    _TEMPOCS_16_MONO
};

int dword_11A940 = 1;
int dword_11A944 = 1;

void * cdecl mvealloc(unsigned int size) // func_A8570
{
    return malloc(size);
}

void cdecl mvefree(void* ptr) // func_A8594
{
    free(ptr);
}

void setblaster(unsigned short port, unsigned short irq, unsigned short dma) // func_A85B0
{
    blaster[0] = port;
    blaster[2] = irq;
    blaster[4] = dma;
}

unsigned short findcardid(char *cardname) // func_A85F0
{
    int i;
    char *endptr;
    int num;
    if (!*cardname)
        return 0xffff;

    num = strtol(cardname, &endptr, 0);
    if (!*endptr)
        return num;

    for (i = 0; i < 44; ++i)
    {
        if (!strcmpi(cardname, cardlist[i]))
        {
            return cardid[i];
        }
    }

    return 0xffff;
}

void listcards(void) // func_A8688
{
    int i;
    for (i = 0; i < 44; ++i)
    {
        printf("%s ", cardlist[i]);
    }
    exit(1);
}

void initsound(char *cardname, char *driverdir) // func_A86DC
{
    unsigned short card;
    unsigned short err;

    sosDriver.wDriverRate = 22050;
    sosDriver.wDMABufferSize = 8192;

    card = findcardid(cardname);

    sosTIMERInitSystem(_TIMER_DOS_RATE, 0);
    if (card == 0xffff)
    {
        sosDriverHandle = -1;
        MVE_SOS_sndInit(-1);
        return;
    }

    err = sosDIGIDetectInit(driverdir);
    if (err)
    {
        printf("Error: %s", sosGetErrorString(err));
        exit(1);
    }
    if (card == 0)
        err = sosDIGIDetectFindFirst(&sosDriver);
    else
        err = sosDIGIDetectFindHardware(card, &sosDriver);
    if (err)
    {
        printf("Error: %s", sosGetErrorString(err));
        sosDIGIDetectUnInit();
        exit(1);
    }
    sosDriver.sHardware.wPort = blaster[0];
    sosDriver.sHardware.wIRQ = blaster[2];
    sosDriver.sHardware.wDMA = blaster[4];
    sosDriver.sHardware.wParam = -1;
    if (err)
    {
        printf("Error: %s", sosGetErrorString(err));
        sosDIGIDetectUnInit();
        exit(1);
    }
    sosDIGIDetectUnInit();
    sosDIGIInitSystem(driverdir, 0);
    err = sosDIGIInitDriver(&sosDriver, &sosDriverHandle);
    if (err)
    {
        printf("Error: %s", sosGetErrorString(err));
        sosDriverHandle = -1;
        exit(1);
    }
    err = sosTIMERRegisterEvent(120, sosDriver.pfnMixFunction, &sosTimerHandle);
    if (err)
    {
        printf("Error: %s", sosGetErrorString(err));
        sosTimerHandle = -1;
        exit(1);
    }
    MVE_SOS_sndInit(sosDriverHandle);
}

void uninitsound(void) // func_A88DC
{
    if (sosTimerHandle != -1)
        sosTIMERRemoveEvent(sosTimerHandle);
    sosTIMERUnInitSystem(0);
    if (sosDriverHandle != -1)
    {
        sosDIGIUnInitDriver(sosDriverHandle, 1, 1);
        sosDIGIUnInitSystem();
    }
}


unsigned int cdecl mveread(int handle, void *buf, unsigned int count) // func_A8930
{
    unsigned int bytesread;
    int err;
    err = _dos_read(handle, buf, count, &bytesread);

    if (err || bytesread != count)
        return 0;
    return 1;
}

int cdecl mvecheckkey(void) // func_A8984
{
    static int poll_count = 0; // dword_11A948
    if (kbhit())
    {
        getch();
        return 1;
    }
    ++poll_count;
    return 0;
}

extern int FXDevice;

void playmve(char *filename, char *exepath, char uninit)
{
    int handle;
    int result;
    static int sound_initialized = 0; // dword_11A94C
    if (_dos_open(filename, 512, &handle))
        return;

    {
        char drive[4];
        char buf[144];
        char dir[132];
        MVE_memCallbacks(mvealloc, mvefree);
        _splitpath(exepath, drive, dir, NULL, NULL);
        strcpy(buf, drive);
        strcat(buf, dir);

        if (!sound_initialized)
        {
            switch (FXDevice)
            {
            case 0:
                initsound("SB", buf);
                break;
            case 6:
                initsound("SB16-16", buf);
                break;
            case 1:
            case 2:
            case 3:
            case 4:
            case 5:
            case 7:
            case 8:
            case 9:
            case 10:
            case 11:
            default:
                initsound("", buf);
                break;
            }

            sound_initialized = 1;
        }
    }

    MVE_ioCallbacks(mveread);
    MVE_rmCallbacks(mvecheckkey);

    dword_32D3A0[4] = 0;

    result = MVE_RunMovie(handle, -1, -1, 0);
    MVE_ReleaseMem();
    if (uninit)
        uninitsound();
    _dos_close(handle);
}
