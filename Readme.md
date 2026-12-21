# Photoshop-TGA – projekt pro UPR

Konzolový program v jazyce C pro úpravu 24bitových TGA obrázků. Program načte obrázek, provede na něm příkazy, které zadá uživatel, a výsledek
uloží do souboru.

Při práci na projektu jsem použil tyto zdroje:
- https://mrlvsb.github.io/upr-skripta/c/aplikovane_ulohy/tga.html
- https://mrlvsb.github.io/upr-skripta/c/soubory/otevirani_souboru.html
- https://mrlvsb.github.io/upr-skripta/c/soubory/prace_se_soubory.html

## Soubory projektu

| Soubor | Obsah |
|---|---|
| `main.c` | hlavní soubor: zpracuje argumenty z příkazové řádky, čte a provádí příkazy (včetně `save` a `exit`) |
| `TGA.h`, `TGA.c` | struktury `TGAHeader`, `Pixel` a `Image`; načtení a uložení TGA souboru, uvolnění paměti |
| `OperaDIONS.h`, `OperaDIONS.c` | operace nad obrázkem: `resize`, `crop`, `copy`, `move`, `bw`, `info` |
| `Makefile` | automatický překlad programu |

## Příkazy pro úpravu TGA obrázků

| Příkaz | Popis |
|---|---|
| `resize w,h` | Změní velikost obrázku na šířku `w` a výšku `h`. 
    Pro každý pixel nového obrázku se v procentech spočítá pozice v původním obrázku (metoda nejbližšího souseda). |
| `crop x,y,w,h` | Ponechá jen obdélníkový výřez o šířce `w` a výšce `h`. Levý horní roh výřezu je v bodě `(x, y)`. |
| `copy x1,y1,w,h x2,y2` | Zkopíruje výřez `w`×`h` z pozice `(x1, y1)` na pozici `(x2, y2)`. 
    Překrývající se oblasti fungují správně, protože se výřez nejdřív uloží do dočasného bufferu. |
| `move x,y` | Posune obrázek o `x` pixelů dolů (záporné číslo = nahoru) a o `y` pixelů doprava (záporné číslo = doleva). 
    Pixely, které vypadnou z obrázku, se vrátí z opačné strany. |
| `bw` | Převede obrázek do odstínů šedi (průměr složek R, G, B). |
| `info` | Vypíše aktuální rozměry obrázku. |
| `save` | Uloží aktuální obrázek do souboru zadaného v `--output`. |
| `exit` | Uloží obrázek a ukončí program. |

Úpravy se dělají jen v paměti, na disk se zapisuje až příkazem `save` nebo `exit`. 
Při neznámém příkazu nebo špatných argumentech program vypíše chybu a čeká na další příkaz.

## Podporovaný formát

Program umí nekomprimované 24bitové barevné (RGB) TGA obrázky. 
Jiné formáty odmítne s chybovou hláškou. Uložený obrázek má počátek (0, 0)
vlevo nahoře.

## Překlad a spuštění

Je potřeba `gcc` a `make`.

```bash
make          # přeloží program do souboru ./photoshop
make asan     # verze s Address Sanitizerem a UBSan (./photoshop_asan)
make clean    # smaže přeložené soubory
```

Spuštění:

```bash
./photoshop --input vstup.tga --output vystup.tga
./photoshop --output vystup.tga --input vstup.tga
./photoshop --input carmack.tga --output out.tga < cmds.txt
```

| Argument | Význam |
|---|---|
| `--input <cesta>` | vstupní TGA obrázek (povinný) |
| `--output <cesta>` | soubor, kam se uloží výsledek (povinný) |

Oba argumenty jsou povinné a mohou být v libovolném pořadí. Pokud některý chybí, je zadán dvakrát nebo nemá hodnotu, program vypíše chybu a skončí
s kódem 1. Stejně skončí, když se vstupní soubor nepodaří načíst.

Po načtení program vypíše rozměry obrázku a čte příkazy ze vstupu, jeden na řádek. 
Příkazy lze psát ručně, nebo je dát do souboru (např. `cmds.txt`) a předat programu pomocí `< cmds.txt`

## Příklad příkazů
```
resize 256,256
move -20,0
crop 20,20,128,128
copy 5,5,10,10 35,20
save
move 20,35
bw
exit
```