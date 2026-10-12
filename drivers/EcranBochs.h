#pragma once

#include <sextant/types.h>

enum VBE_INDEX {
    ID = 0,
    XRES,
    YRES,
    BPP,
    ENABLE,
    BANK,
    VIRT_WIDTH,
    VIRT_HEIGHT,
    X_OFFSET,
    Y_OFFSET,
    VIDEO_MEMORY_64K
};

#define VBE_DISPI_IOPORT_INDEX  0x01CE
#define VBE_DISPI_IOPORT_DATA   0x01CF



#define VBE_DISPI_DISABLED  0x00
#define VBE_DISPI_ENABLED   0x01

#define VBE_DISPI_LFB_ENABLED   0x40
#define VBE_DISPI_NOCLEARMEM    0x80


/*
 * Formats de pixel : un type par profondeur de couleur.
 *
 * Le format est choisi a la compilation (EcranBochs<RGB565>...), ce qui
 * evite de tester la profondeur a chaque pixel : chaque fonction de dessin
 * est compilee pour un seul format et se reduit a des ecritures directes.
 *
 * Les formats RGB fournissent rgb(r, g, b) qui convertit une couleur
 * (composantes de 0 a 255) en pixel.
 */

/* 8 bits : le pixel est un indice dans la palette (voir set_palette) */
struct Indexe8 {
    typedef ui8_t Pixel;
    static const ui16_t BPP = 8;
};

/* 15 bits : 5 bits par composante */
struct RGB555 {
    typedef ui16_t Pixel;
    static const ui16_t BPP = 15;
    static Pixel rgb(ui8_t r, ui8_t g, ui8_t b) {
        return (r >> 3) << 10 | (g >> 3) << 5 | (b >> 3);
    }
};

/* 16 bits : 5 bits de rouge, 6 de vert, 5 de bleu */
struct RGB565 {
    typedef ui16_t Pixel;
    static const ui16_t BPP = 16;
    static Pixel rgb(ui8_t r, ui8_t g, ui8_t b) {
        return (r >> 3) << 11 | (g >> 2) << 5 | (b >> 3);
    }
};

/* 24 bits : 3 octets par pixel, dans l'ordre bleu, vert, rouge */
struct RGB888 {
    struct Pixel {
        ui8_t b, g, r;
        bool operator!=(const Pixel& autre) const {
            return b != autre.b || g != autre.g || r != autre.r;
        }
    } __attribute__((packed));
    static const ui16_t BPP = 24;
    static Pixel rgb(ui8_t r, ui8_t g, ui8_t b) {
        Pixel p = { b, g, r };
        return p;
    }
};

/* 32 bits : 0x00RRGGBB */
struct XRGB8888 {
    typedef ui32_t Pixel;
    static const ui16_t BPP = 32;
    static Pixel rgb(ui8_t r, ui8_t g, ui8_t b) {
        return (ui32_t)r << 16 | (ui32_t)g << 8 | b;
    }
};


/*
 * Partie materielle, commune a tous les formats : registres de la carte
 * Bochs/QEMU (VBE) et adresse de la memoire video.
 */
class BochsVBE {
    public:
        static const ui16_t PCI_VENDOR = 0x1234;
        static const ui16_t PCI_DEVICE = 0x1111;
        static ui8_t* VRAM; // renseignee par checkBus()

    protected:
        ui16_t lireRegistre(VBE_INDEX id);
        void ecrireRegistre(VBE_INDEX id, ui16_t value);

        /**
         * Passe la carte dans le mode demande, avec deux pages pour le
         * double tampon. En cas d'echec, explique l'erreur sur le port
         * serie et renvoie false.
         */
        bool activer(ui16_t width, ui16_t height, ui16_t bpp, ui16_t octetsParPixel);

        /* Affiche la page qui commence a la ligne y de la memoire video */
        void afficherLigne(ui16_t y);

        void chargerPalette(ui8_t palette_vga[256][3]);
};


/*
 * Ecran graphique Bochs/QEMU au format de pixel Format, par exemple :
 *
 *     EcranBochs<XRGB8888> vga(640, 400);
 *     vga.init();
 *     vga.clear(XRGB8888::rgb(0, 0, 64));
 *     vga.swapBuffer();
 *
 * Le dessin se fait dans une page cachee, affichee par swapBuffer().
 */
template <typename Format>
class EcranBochs : public BochsVBE {
    public:
        typedef typename Format::Pixel Pixel;

    private:
        const ui16_t width;
        const ui16_t height;
        int pageAffichee;

        Pixel* framebuffer; // page dans laquelle on dessine (0 avant init())

    public:
        EcranBochs(ui16_t width, ui16_t height);

        /* Renvoie false si la carte ou le mode ne sont pas disponibles */
        bool init();
        void swapBuffer();

        ui16_t getWidth() const { return width; }
        ui16_t getHeight() const { return height; }

        /* Pas de verification ici : paint() doit rester une simple ecriture */
        void paint(unsigned int x, unsigned int y, Pixel color) {
            framebuffer[y * width + x] = color;
        }
        void clear(Pixel color);
        void plot_square(int x, int y, int size, Pixel color);

        /* Les pixels du sprite egaux a 'transparent' ne sont pas dessines */
        void plot_sprite(const Pixel* sprite, ui16_t w, ui16_t h, ui16_t x, ui16_t y, Pixel transparent = Pixel());

        /* Variantes RGB (composantes de 0 a 255), formats 15 bits et plus */
        void paint(unsigned int x, unsigned int y, ui8_t r, ui8_t g, ui8_t b);
        void clear(ui8_t r, ui8_t g, ui8_t b);
        void plot_square(int x, int y, int size, ui8_t r, ui8_t g, ui8_t b);

        /* Palette : format 8 bits uniquement */
        void set_palette(ui8_t palette_vga[256][3]);
        void plot_palette(int x, int y, int size);
};


/*
 * Les fonctions d'un template doivent etre visibles de tous les fichiers
 * qui l'utilisent : elles sont donc definies ici et non dans le .cpp.
 */

#define EXIGE_RGB(fonction) \
    static_assert(Format::BPP != 8, fonction " : en mode 8 bits la couleur est un indice de palette, utilisez la variante qui prend un Pixel")
#define EXIGE_PALETTE(fonction) \
    static_assert(Format::BPP == 8, fonction " : la palette n'existe qu'en mode 8 bits (EcranBochs<Indexe8>)")

template <typename Format>
EcranBochs<Format>::EcranBochs(ui16_t width, ui16_t height)
    : width(width), height(height), pageAffichee(0), framebuffer(0) {
}

template <typename Format>
bool EcranBochs<Format>::init() {
    if (!activer(width, height, Format::BPP, sizeof(Pixel)))
        return false;

    // la page 0 est affichee, on dessine dans la page 1
    pageAffichee = 0;
    framebuffer = (Pixel*)VRAM + (ui32_t)width * height;
    return true;
}

template <typename Format>
void EcranBochs<Format>::swapBuffer() {
    if (framebuffer == 0)
        return;

    framebuffer = (Pixel*)VRAM + (ui32_t)pageAffichee * width * height;
    pageAffichee = 1 - pageAffichee;
    afficherLigne(pageAffichee * height);
}

template <typename Format>
void EcranBochs<Format>::clear(Pixel color) {
    if (framebuffer == 0)
        return;

    Pixel* p = framebuffer;
    Pixel* fin = p + (ui32_t)width * height;
    while (p != fin)
        *p++ = color;
}

template <typename Format>
void EcranBochs<Format>::plot_square(int x, int y, int size, Pixel color) {
    if (framebuffer == 0)
        return;

    Pixel* ligne = framebuffer + y * width + x;
    for (int row = 0; row < size; row++, ligne += width)
        for (int col = 0; col < size; col++)
            ligne[col] = color;
}

template <typename Format>
void EcranBochs<Format>::plot_sprite(const Pixel* sprite, ui16_t w, ui16_t h, ui16_t x, ui16_t y, Pixel transparent) {
    if (framebuffer == 0)
        return;

    Pixel* ligne = framebuffer + y * width + x;
    for (ui16_t row = 0; row < h; row++, ligne += width) {
        for (ui16_t col = 0; col < w; col++) {
            Pixel color = *sprite++;
            if (color != transparent)
                ligne[col] = color;
        }
    }
}

template <typename Format>
void EcranBochs<Format>::paint(unsigned int x, unsigned int y, ui8_t r, ui8_t g, ui8_t b) {
    EXIGE_RGB("paint(x, y, r, g, b)");
    paint(x, y, Format::rgb(r, g, b));
}

template <typename Format>
void EcranBochs<Format>::clear(ui8_t r, ui8_t g, ui8_t b) {
    EXIGE_RGB("clear(r, g, b)");
    clear(Format::rgb(r, g, b));
}

template <typename Format>
void EcranBochs<Format>::plot_square(int x, int y, int size, ui8_t r, ui8_t g, ui8_t b) {
    EXIGE_RGB("plot_square(x, y, size, r, g, b)");
    plot_square(x, y, size, Format::rgb(r, g, b));
}

template <typename Format>
void EcranBochs<Format>::set_palette(ui8_t palette_vga[256][3]) {
    EXIGE_PALETTE("set_palette()");
    chargerPalette(palette_vga);
}

template <typename Format>
void EcranBochs<Format>::plot_palette(int x, int y, int size) {
    EXIGE_PALETTE("plot_palette()");
    for (int row = 0; row < 16; row++)
        for (int col = 0; col < 16; col++)
            plot_square(x + col * size, y + row * size, size, (Pixel)(row * 16 + col));
}

#undef EXIGE_RGB
#undef EXIGE_PALETTE
