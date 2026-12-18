#include <tamtypes.h>
#include <kernel.h>
#include <sifrpc.h>
#include <loadfile.h>
#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include <iopcontrol.h>
#include <sbv_patches.h>

#define NEUTRINO_ELF "mass:/NEUTRINO/neutrino.elf"
#define GAME_TXT     "mass:/JOGO.TXT"

static void delay_ms(int ms) {
    for (int i = 0; i < ms * 1000; i++) {
        asm("nop");
    }
}

int main(int argc, char *argv[]) {
    SifInitRpc(0);
    SifIopReset("", 0);
    while (!SifIopSync()) {}
    SifInitRpc(0);
    sbv_patch_enable_lmb();

    // Aguarda o USB montar e tenta abrir o JOGO.TXT por ate ~10 segundos
    FILE *f = NULL;
    char iso_path[256] = {0};

    for (int i = 0; i < 40; i++) {
        f = fopen(GAME_TXT, "r");
        if (f != NULL) break;
        delay_ms(250);
    }

    if (f != NULL) {
        if (fgets(iso_path, sizeof(iso_path), f)) {
            int len = strlen(iso_path);
            while (len > 0 && (iso_path[len-1] == '\n' || iso_path[len-1] == '\r' || iso_path[len-1] == ' ')) {
                iso_path[--len] = '\0';
            }
        }
        fclose(f);
    }

    if (iso_path[0] == '\0') {
        return 0;
    }

    char dvd_arg[270];
    snprintf(dvd_arg, sizeof(dvd_arg), "-dvd=%s", iso_path);

    char *neutrino_argv[3];
    neutrino_argv[0] = NEUTRINO_ELF;
    neutrino_argv[1] = "-bsd=usb";
    neutrino_argv[2] = dvd_arg;

    LoadExecPS2(NEUTRINO_ELF, 3, neutrino_argv);
    return 0;
}
