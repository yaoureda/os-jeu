#include "EcranBochs.h"

#include <hal/fonctionsES.h>
#include <sextant/types.h>
#include <drivers/PortSerie.h>

ui8_t* BochsVBE::VRAM;

static bool erreur(const char *message) {
    PortSerie serie;
    serie.ecrireMot("EcranBochs : ");
    serie.ecrireMot(message);
    serie.ecrireMot("\n");
    return false;
}

bool BochsVBE::activer(ui16_t width, ui16_t height, ui16_t bpp, ui16_t octetsParPixel) {
    if (VRAM == 0)
        return erreur("carte Bochs/QEMU non trouvee, appelez checkBus(0) avant init()");

    ui16_t id = lireRegistre(VBE_INDEX::ID);
    if (id < 0xB0C0 || id > 0xB0C5)
        return erreur("interface VBE non reconnue");

    // deux pages (double tampon) doivent tenir dans la memoire video
    ui32_t memoire = (ui32_t)lireRegistre(VBE_INDEX::VIDEO_MEMORY_64K) << 16;
    if (memoire != 0 && 2 * (ui32_t)width * height * octetsParPixel > memoire)
        return erreur("memoire video insuffisante pour ce mode avec double tampon");

    // disable card
    ecrireRegistre(VBE_INDEX::ENABLE, VBE_DISPI_DISABLED);

    // set size & bit depth
    ecrireRegistre(VBE_INDEX::XRES, width);
    ecrireRegistre(VBE_INDEX::YRES, height);
    ecrireRegistre(VBE_INDEX::BPP, bpp);

    // enable screen
    ecrireRegistre(VBE_INDEX::ENABLE, VBE_DISPI_ENABLED | VBE_DISPI_LFB_ENABLED);

    // la carte corrige les valeurs qu'elle ne sait pas gerer : on verifie
    if (lireRegistre(VBE_INDEX::XRES) != width
        || lireRegistre(VBE_INDEX::YRES) != height
        || lireRegistre(VBE_INDEX::BPP) != bpp) {
        ecrireRegistre(VBE_INDEX::ENABLE, VBE_DISPI_DISABLED);
        return erreur("mode (taille ou profondeur) refuse par la carte");
    }

    // set virtual width for double buffering
    ecrireRegistre(VBE_INDEX::VIRT_WIDTH, width);
    ecrireRegistre(VBE_INDEX::X_OFFSET, 0);
    ecrireRegistre(VBE_INDEX::Y_OFFSET, 0);
    return true;
}

void BochsVBE::afficherLigne(ui16_t y) {
    ecrireRegistre(VBE_INDEX::Y_OFFSET, y);
}

void BochsVBE::chargerPalette(ui8_t palette_vga[256][3]) {
    ecrireOctet(0, 0x3C8);
    for (int i = 0; i < 256; ++i) {
        ecrireOctet(palette_vga[i][0], 0x3C9);
        ecrireOctet(palette_vga[i][1], 0x3C9);
        ecrireOctet(palette_vga[i][2], 0x3C9);
    }
}

ui16_t BochsVBE::lireRegistre(VBE_INDEX id) {
    ecrireMot(id, VBE_DISPI_IOPORT_INDEX);
    return lireMot(VBE_DISPI_IOPORT_DATA);
}

void BochsVBE::ecrireRegistre(VBE_INDEX id, ui16_t value) {
    ecrireMot(id, VBE_DISPI_IOPORT_INDEX);
    ecrireMot(value, VBE_DISPI_IOPORT_DATA);
}
