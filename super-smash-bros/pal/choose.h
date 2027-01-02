/* The upstream game logic has no PAL language option. Reuse its SDL panel
 * before the first scene so every subsequently loaded file sees the choice. */
static void pal_choose_language(void)
{
    static const char *const names[] = {"English", "Deutsch", "Français"};
    const char *lang = getenv("SSB64_LANG");
    if (lang && lang[0] >= '0' && lang[0] <= '2' && !lang[1]) {
        ssb_pal_language = lang[0] - '0';
        return;
    }
    FILE *f = fopen("data/language", "r");
    if (f) {
        int id = fgetc(f);
        if (id >= '0' && id <= '2') ssb_pal_language = id - '0';
        fclose(f);
    }
    int dirty = 1;
    while (!handheld_power_pending()) {
        if (dirty) {
            SDL_FillRect(sDraw, NULL, 0xff101418);
            text_centered(sDraw, 82, 3, HH_GAME_TITLE, C_TEXT);
            text_centered(sDraw, 153, 2, "LANGUAGE", C_DIM);
            for (int i = 0; i < 3; ++i)
                text_centered(sDraw, 222 + 52*i, 3, names[i], i == ssb_pal_language ? C_SEL : C_TEXT);
            text_centered(sDraw, 402, 2, "A / START", C_DIM);
            show(sScreenPtr);
            dirty = 0;
        }
        SDL_Event ev;
        if (!SDL_PollEvent(&ev)) { SDL_Delay(15); continue; }
        if (ev.type == SDL_QUIT) { port_request_exit(); return; }
        if (ev.type != SDL_KEYDOWN) continue;
        SDLKey key = ev.key.keysym.sym;
        if (key == SDLK_SPACE || key == SDLK_RETURN) break;
        if (key == SDLK_LCTRL || key == SDLK_ESCAPE) { port_request_exit(); return; }
        if (key == SDLK_UP || key == SDLK_DOWN) {
            ssb_pal_language = (ssb_pal_language + (key == SDLK_UP ? 2 : 1)) % 3;
            dirty = 1;
        }
    }
    f = fopen("data/language.tmp", "w");
    if (f) {
        int ok = fputc('0' + ssb_pal_language, f) != EOF;
        if (!fclose(f) && ok) rename("data/language.tmp", "data/language");
    }
    SDL_FillRect(sDraw, NULL, 0);
    show(sScreenPtr);
    show(sScreenPtr);
}
