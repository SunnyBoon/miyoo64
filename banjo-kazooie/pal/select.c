/* Language selection for the single NBKP cartridge. Framebuffer handoff from
 * the reviewed Universal PAL selector (miyoo64 #95, db56b889). */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include "../../kit-i18n/miyoo_utf8.h"
#include <SDL.h>
extern void miyoo_glyph_extended(unsigned, uint8_t [11]);
static const char *names[] = {"English", "Français", "Deutsch"};
static const char *hints[] = {
    "Choose   A Start   B Back", "Choisir   A Jouer   B Retour",
    "Wählen   A Start   B Zurück"
};

/* Same panel, highlight and 8-pixel type as the Miyoo64 in-game menu. */
enum { WIDTH = 640, HEIGHT = 480 };
static const Uint32 paper = 0xffececec, accent = 0xffffc040, edge = 0xff505860;

static void box(SDL_Surface *s, int x, int y, int w, int h, Uint32 color)
{
    SDL_Rect r = {x, y, w, h};
    SDL_FillRect(s, &r, color);
}

static void label(SDL_Surface *s, int cy, int k, const char *str, Uint32 color)
{
    int x = (s->w - miyoo_utf8_width(str, k)) / 2;
    int y = cy - 7*k; /* three extra rows for accents, then the eight-row cell */
    while (*str) {
        uint8_t rows[11];
        miyoo_glyph_extended(miyoo_utf8_next(&str), rows);
        for (int j = 0; j < 11; j++) for (int b = 0; b < 8; b++)
            if (rows[j] & (1 << b)) box(s, x + b*k, y + j*k, k, k, color);
        x += 8*k;
    }
}

static void draw(SDL_Surface *s, const int *list, int count, int pos)
{
    SDL_FillRect(s, NULL, 0xff1a273e);
    box(s, 28, 38, 584, 404, edge);
    box(s, 30, 40, 580, 400, 0xff101418);
    label(s, 86, 3, "Banjo-Kazooie PAL", paper);
    box(s, 60, 122, 520, 2, edge);
    box(s, 60, 366, 520, 2, edge);
    for (int i = 0; i < count; ++i) {
        int y = 245 + (2*i + 1 - count)*27;
        if (pos == i) {
            box(s, 50, y-22, 540, 44, 0xff283038);
            box(s, 50, y-22, 6, 44, accent);
        }
        label(s, y, 3, names[list[i]], pos == i ? accent : paper);
    }
    const char *hint = hints[list[pos]];
    int x = (WIDTH - miyoo_utf8_width(hint, 2))/2 - 20;
    for (int i = 0; i < 4; ++i) {
        box(s, x-2*i, 394+2*i, 2+4*i, 2, accent);
        box(s, x-2*i, 412-2*i, 2+4*i, 2, accent);
    }
    label(s, 404, 2, hint, paper);
}

/* Onion's accelerated fills can write 32-bit patterns even on a 16-bit
 * display surface. Compose in software, then present once at native size. */
static int show(SDL_Surface *screen, SDL_Surface *menu)
{
    const char *r = getenv("BK_ROTATE");
    int rot = !r || *r != '0';
    if (SDL_MUSTLOCK(screen) && SDL_LockSurface(screen) < 0) return -1;
    for (int y = 0; y < HEIGHT; y++) {
        const Uint32 *src = (const Uint32 *)((const Uint8 *)menu->pixels + y*menu->pitch);
        int dy = rot ? HEIGHT-1-y : y;
        Uint32 *dst = (Uint32 *)((Uint8 *)screen->pixels + dy*screen->pitch);
        if (rot) {
            for (int x = 0; x < WIDTH; x++) dst[WIDTH-1-x] = src[x];
        } else {
            memcpy(dst, src, WIDTH*sizeof(*src));
        }
    }
    if (SDL_MUSTLOCK(screen)) SDL_UnlockSurface(screen);
    return SDL_Flip(screen);
}

static int choose(const int *list, int count, int pos)
{
    int result = -1;
    SDL_Surface *menu = NULL;
    if (SDL_Init(SDL_INIT_VIDEO) < 0) {
        fprintf(stderr, "SDL_Init: %s\n", SDL_GetError());
        return -1;
    }
    SDL_ShowCursor(SDL_DISABLE);
    SDL_Surface *screen = SDL_SetVideoMode(WIDTH, HEIGHT, 32, SDL_HWSURFACE | SDL_DOUBLEBUF);
    if (!screen) goto error;
    SDL_PixelFormat *fmt = screen->format;
    fprintf(stderr, "selector: %dx%d, %d bpp, pitch %d\n",
            screen->w, screen->h, fmt->BitsPerPixel, screen->pitch);
    if (screen->w != WIDTH || screen->h != HEIGHT || fmt->BytesPerPixel != 4 ||
        fmt->BitsPerPixel != 32 || screen->pitch < 4*WIDTH ||
        fmt->Rmask != 0xff0000 || fmt->Gmask != 0xff00 || fmt->Bmask != 0xff) {
        SDL_SetError("Unsupported display format");
        goto error;
    }
    menu = SDL_CreateRGBSurface(SDL_SWSURFACE, WIDTH, HEIGHT, 32,
                                fmt->Rmask, fmt->Gmask, fmt->Bmask, 0);
    if (!menu) goto error;

    int dirty = 1;
    for (;;) {
        if (dirty) {
            draw(menu, list, count, pos);
            if (show(screen, menu) < 0) goto error;
            dirty = 0;
        }
        SDL_Event e;
        if (!SDL_WaitEvent(&e)) goto error;
        if (e.type == SDL_QUIT) break;
        if (e.type != SDL_KEYDOWN) continue;
        SDLKey key = e.key.keysym.sym;
        if (!count || key == SDLK_ESCAPE || key == SDLK_LCTRL) break;
        if (key == SDLK_UP || key == SDLK_DOWN) {
            pos = (pos + (key == SDLK_UP ? count-1 : 1)) % count;
            dirty = 1;
        }
        if (key == SDLK_SPACE || key == SDLK_RETURN) { result = list[pos]; break; }
    }

    /* SDL_Quit restores page zero. Leave both pages black during exec. */
    SDL_FillRect(menu, NULL, 0xff000000);
    if (show(screen, menu) < 0 || show(screen, menu) < 0) goto error;
    SDL_FreeSurface(menu);
    SDL_Quit();
    return result;

error:
    fprintf(stderr, "selector: %s\n", SDL_GetError());
    if (menu) SDL_FreeSurface(menu);
    SDL_Quit();
    return -1;
}

int main(void)
{
    const int list[] = {0, 1, 2};
    FILE *f = fopen("data/language", "r");
    int last = f ? fgetc(f) - '0' : 0;
    if (f) fclose(f);
    int choice = choose(list, 3, last >= 0 && last < 3 ? last : 0);
    if (choice < 0) return 0;
    char lang[] = {(char)('0'+choice), 0};
    if (setenv("BK_LANGUAGE", lang, 1)) return 1;
    f = fopen("data/language.tmp", "w");
    if (f) {
        int ok = fputs(lang, f) >= 0;
        if (!fclose(f) && ok) rename("data/language.tmp", "data/language");
    }
    execl("./banjo", "banjo", (char *)NULL);
    perror("banjo");
    return 1;
}
