# Arkanoid a Piškvorky — textová hra



## 1. Popis hry
Projekt je terminálová aplikácia v jazyku C s knižnicou **World**. Obsahuje dve hry:
**Arkanoid** — hráč ovláda pádlo (`A`/`D`), odráža loptu a ničí tehličky. Sú tri typy tehličiek: normálne (`##`), silné (`[]`) a s power-upom (`@@`). Power-upy: širšie pádlo (dočasne), spomalená lopta, výbuch okolitých tehličiek. Po prvej prehre je krátky matematický kvíz — pri správnej odpovedi hráč dostane jeden druhý pokus.
**Piškvorky** — dvaja hráči (X a O) zadávajú súradnice riadku a stĺpca. Výhra je trojica v rade; podporované sú väčšie polia (3×3 až 9×9).
Hlavné menu umožňuje spustiť hru, otvoriť nastavenia (rýchlosť, farby, veľkosť poľa) a ukončiť program.



## 2. Preklad a spustenie
**Požiadavky:** kompilátor `gcc`, knižnica `ncurses` (na serveri `sigma` je nainštalovaná).
```bash
make
./final
```
Vyčistenie: `make clean`



## 3. Návod na hranie a ukončenie hry

### Ovládanie
| Režim | Klávesy |
|-------|---------|
| Menu | `W`/`S` — výber, `E` — potvrdiť, `Q` — ukončiť |
| Arkanoid | `A`/`D` — pádlo, `SPACE` — štart lopty, `Q` — návrat do menu |
| Nastavenia | `W`/`S` — položka, `A`/`D` — zmena hodnoty, `E` — späť, `Q` — menu |
| Piškvorky | číslice podľa veľkosti poľa — riadok, potom stĺpec; `Q` — menu |

### Cheat kódy (Arkanoid)
| Kláves | Účinok |
|--------|--------|
| `V` | Okamžitá výhra |
| `B` | Zničí jednu náhodnú tehličku |
| `P` | Náhodný power-up |

### Ukončenie
- **Arkanoid — prehra:** lopta prepadne pod pádlo. Ak ešte nebol použitý druhý pokus, zobrazí sa kvíz (10 s). Správna odpoveď = pokračovanie; zlá odpoveď alebo `Q` = menu.
- **Arkanoid — výhra:** všetky tehličky zničené.
- **Piškvorky:** výhra hráča X/O alebo remíza; ďalšia klávesa vráti do menu.
- **Program:** položka Exit v menu alebo `Q` v menu.

### Kvíz po prehre
Zadajte číslicu (`0`–`9`), **Backspace** vymaže poslednú číslicu, **Enter** odošle odpoveď. Po **Enter** už odpoveď nemožno meniť.



## 4. Programovanie — štruktúry a funkcie

### Štruktúry stavu hry
| Štruktúra | Súbor | Popis |
|-----------|-------|--------|
| `struct GameApp` | `main.c` | Celý stav aplikácie: aktuálny režim, menu, nastavenia, kvíz |
| `GameState` | `arkanoid.h` | Arkanoid: pádlo, lopta, matica tehličiek, skóre, power-upy |
| `struct TttState` | `tictactoe.h` | Piškvorky: doska, aktuálny hráč, ťahy |
| `struct Settings` | `config.h` | Nastavenia oboch hier (rýchlosť, farby, veľkosti) |
| `struct event` | `world.h` | Udalosť z knižnice World (kláves, timeout, …) |

### Funkcie meniace stav podľa klávesy
- **`handle_game_key`** (`main.c`) — v Arkanoid-e reaguje na `A`/`D`/`SPACE` a cheat klávesy.
- **`handle_settings_key`** + **`settings_apply`** — menia nastavenia podľa `A`/`D`.
- **`ttt_handle_key`** (`tictactoe.c`) — ukladá ťah hráča.

### Ďalšie funkcie meniace stav (aspoň 3)
- **`arkanoid_move_paddle`** — posun pádla.
- **`arkanoid_launch_ball`** — spustí loptu.
- **`arkanoid_update`** — pohyb lopty, kolízie, power-upy.
- **`arkanoid_init`** — nová hra Arkanoid.

### Vykreslenie
- **`render_app`** (`main.c`) — podľa režimu zavolá príslušné vykreslenie.
- **`arkanoid_render`**, **`ttt_render_board`** — kreslia cez `set_cell`, `set_color_cell`, `set_message` z knižnice World.

Všetky volania ncurses sú len v **`world.c`**.
### Hlavná slučka
```c
start_world(init_game, game_world_event, destroy_game);
```
Knižnica World volá **`game_world_event`** pri každej udalosti; funkcia spracuje klávesu, aktualizuje stav a zavolá vykreslenie.



## 5. Modifikácie knižnice World

Súbor **`world.h`** zostáva v pôvodnej podobe. V **`world.c`** je implementácia:

1. Vnútorný buffer obrazovky (znaky a farby) pred výpisom do ncurses.
2. Funkcia **`start_world`** — inicializácia terminálu, herná slučka, volanie callbackov.
3. **`set_message`** — vykreslí reťazec znak po znaku cez `set_cell`.
4. Obsluha **`EVENT_RESIZE`** — úprava rozmery bufferu pri zmene terminálu.



## 6. Odkazy

- [Dokumentácia NCURSES](https://invisible-island.net/ncurses/man/)
- [C referencia (cppreference)](https://en.cppreference.com/w/c)
- Knižnica World: https://github.com/hladek/world
- **Piškvorky (Java, môj GitHub):** https://github.com/KarpatskiDemon/AP/tree/main/pr9

### Súbory projektu
| Súbor | Úloha |
|-------|--------|
| `main.c` | `main()`, stav aplikácie, obsluha udalostí |
| `world.c`, `world.h` | Knižnica World |
| `config.c`, `config.h` | Nastavenia |
| `arkanoid.c`, `arkanoid.h` | Logika Arkanoidu |
| `arkanoid_render.c` | Vykreslenie Arkanoidu |
| `tictactoe.c`, `tictactoe.h` | Logika piškvoriek |
| `ttt_render.c` | Vykreslenie piškvoriek |
| `Makefile` | Preklad príkazom `make` |



## 7. Piškvorky z Javy

Piškvorky som pôvodne naprogramoval v **Jave** (predmet AP). Zdrojový kód je v mojom repozitári:

https://github.com/KarpatskiDemon/AP/tree/main/pr9

Do tohto projektu som hru preportoval do C a napojil na knižnicu World (`tictactoe.c`, `ttt_render.c`).

## 8. Použitie umelej inteligencie

Pri tvorbe bol použitý jazykový model (AI asistent) na:

- návrh rozdelenia zdrojových súborov,
- **pomoc pri preporte piškvoriek z Javy do C** (návrh štruktúr `struct TttState`, funkcie `ttt_handle_key`, vykreslenie cez World),
- refaktoring na API `start_world` podľa `world.h`,
- korektúru a štruktúru dokumentácie,
- ladenie kolízií lopty a textov v README.

Logiku hier, pravidlá a väčšinu algoritmov písal autor; AI slúžilo ako pomocník pri preporte a úpravách kódu.