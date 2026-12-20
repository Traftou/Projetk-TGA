# Photoshop-TGA – projekt pro UPR

Tento program je konzolová utilita v jazyce C pro úpravu a ukládání 24bitových TGA obrázků. Program načte TGA obrázek, provede na něm příkazy, které zadá uživatel, a výsledek uloží na disk.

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
| `resize w,h` | Změní velikost obrázku na šířku `w` a výšku `h`. Pro každý pixel nového obrázku se v procentech spočítá pozice v původním obrázku (metoda nejbližšího souseda). |
| `crop x,y,w,h` | Ponechá jen obdélníkový výřez o šířce `w` a výšce `h`. Levý horní roh výřezu je v bodě `(x, y)`. |
| `copy x1,y1,w,h x2,y2` | Zkopíruje výřez `w`×`h` z pozice `(x1, y1)` na pozici `(x2, y2)`. Překrývající se oblasti fungují správně, protože se výřez nejdřív uloží do dočasného bufferu. |
| `move x,y` | Posune obrázek o `x` pixelů dolů (záporné číslo = nahoru) a o `y` pixelů doprava (záporné číslo = doleva). Pixely, které vypadnou z obrázku, se vrátí z opačné strany. |
| `bw` | Převede obrázek do odstínů šedi (průměr složek R, G, B). |
| `info` | Vypíše aktuální rozměry obrázku. |
| `save` | Uloží aktuální obrázek do souboru zadaného v `--output`. |
| `exit` | Uloží obrázek a ukončí program. |

Všechny úpravy se dělají v paměti. Na disk se obrázek zapisuje jen příkazy `save` a `exit`. Pokud uživatel zadá neznámý příkaz nebo špatné argumenty, program vypíše chybovou hlášku a čeká na další příkaz.

## Podporovaný formát

- Program podporuje nekomprimované 24bitové barevné (RGB) TGA obrázky.
- Maximální rozměr obrázku je 65535 × 65535 pixelů.
- Počátek obrázku je vlevo nahoře, tedy v bodě (0, 0).
- Jiné formáty program odmítne s chybovou hláškou.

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

Argumenty lze zadat v libovolném pořadí. Pokud některý chybí, je zadán vícekrát nebo je bez hodnoty, program vypíše chybovou hlášku a skončí s kódem 1. Stejně skončí, pokud se vstupní soubor nepodaří načíst nebo má nepodporovaný formát.
Pokud je vše zadáno správně, program vypíše rozměry obrázku a čeká na příkazy. Příkazy lze psát ručně v terminálu, nebo je připravit předem do souboru (například `cmds.txt`) a předat programu pomocí `< cmds.txt`.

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
Co se stane: obrázek se zmenší nebo zvětší na 256×256, posune se o 20 pixelů nahoru, ponechá se výřez 128×128 od bodu (20, 20), blok 10×10 z pozice (5, 5) se zkopíruje na pozici (35, 20), obrázek se uloží, potom se posune o 20 pixelů dolů a o 35 doprava, převede se na černobílý a při ukončení programu se znovu uloží.