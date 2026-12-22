\# Arkanoid+



Projekt gry Arkanoid napisany w C++17 z użyciem biblioteki SFML 3.0.0. Względem podstawowej wersji zadania dodane zostały m.in. zaokrąglona paletka z odbiciem optycznym, losowy serw po starcie i stracie życia, czasowe strefy połówkowe oraz losowe nagrody za niszczenie bloków.



\## Uruchomienie i testy



Projekt jest przygotowany pod Windowsa z MinGW i SFML 3.0.0 (ścieżki ustawione w skryptach: `C:\\SFML\\mingw64\\bin` oraz `C:\\SFML\\SFML-3.0.0`).



\- \*\*Uruchomienie gry:\*\* odpal `run.bat` (kompiluje do `sfml-app.exe` i uruchamia).

\- \*\*Uruchomienie testów:\*\* odpal `run\_tests.bat` (kompiluje do `tests.exe` i sprawdza paletkę, piłkę, odbicie optyczne, bloki oraz zapis/odczyt stanu gry).



Jeśli masz SFML albo MinGW w innym folderze, wystarczy zmienić zmienne `MINGW\_BIN` i `SFML\_DIR` na początku obu plików `.bat`.



\## Sterowanie



\- \*\*Menu:\*\* strzałki `Góra`/`Dół` – wybór opcji, `Enter` – zatwierdzenie, `Esc` – wyjście.

\- \*\*W grze:\*\* `A`/`D` lub strzałki `Lewo`/`Prawo` – ruch paletki, `P` – pauza, `F5` – zapis do `zapis.txt`, `Esc` – powrót do menu.

\- \*\*Pauza:\*\* `P` – wznowienie gry, `F5` – zapis stanu, `Esc` – powrót do menu.



\## Co zostało dodane



\- \*\*Zaokrąglona paletka i odbicie optyczne\*\* – górna krawędź paletki jest wypukłym łukiem, a piłka odbija się zgodnie z prawem odbicia względem normalnej do tego łuku (kąt odbicia zależy od miejsca trafienia).

\- \*\*Losowy serw z podglądem kierunku\*\* – na początku gry piłka startuje pod losowym kątem 15–40° (w lewo lub w prawo), a po stracie życia pod mniejszym kątem 6–14°. Przed startem piłki jest 1 sekunda przerwy z pokazaną linią kierunku (paletką można już wtedy ruszać).

\- \*\*Strefy połówkowe\*\* – co 10–16 s na lewej lub prawej połowie planszy pojawia się na 6 s jedna z 4 stref: `OBR. x2`, `OBR. x0.5` (co drugie trafienie zabiera 1 HP), `CZAS -20%` albo `CZAS +20%`.

\- \*\*Nagrody po zniszczeniu bloku:\*\*

&#x20; - `10%` – \*\*Paletka 2×\*\* (szersza paletka przez 10 s),

&#x20; - `5%` – \*\*Strzała\*\* (jednorazowo uderza wszystkie bloki w tej samej kolumnie od trafionego w górę),

&#x20; - `5%` – \*\*Bomba 3×3\*\* (jednorazowo uderza bloki w obszarze 3×3 wokół trafionego).

\- \*\*Zapis punktów i żyć\*\* – w pliku `zapis.txt` dopisywane są na końcu linie `SCORE` i `LIVES`, przy zachowaniu zgodności ze starszym formatem zapisu bez tych linii.

\- \*\*Testy jednostkowe\*\* – dopisane testy dla poszerzonej paletki, zmiany prędkości piłki, stałego rozmiaru hitboxa, odbicia optycznego, obrażeń bloków oraz nowego formatu zapisu.



\## Zmiany względem oryginału (pliki i linijki)



Numery linijek odnoszą się do aktualnej wersji plików w porównaniu do pierwotnej wersji Arkanoid+ (tej sprzed dodania łuku paletki, serwu, stref i bonusów).



\### `paletka.h` (57 → 152 linie)

\- \*\*linie 3–4:\*\* dodane `#include <cmath>` i `#include <cstddef>` do obliczeń łuku.

\- \*\*linie 13–18:\*\* nowe pola geometrii łuku (`m\_bazowyMaxKatRad`, `m\_maxKatRad`, `m\_promienLuku`, `m\_wysokoscLuku`), flaga `m\_wyrozniona` oraz zmiana kształtu z `sf::RectangleShape` na `sf::ConvexShape`.

\- \*\*linie 20–37:\*\* funkcja `przeliczLuk()` – liczy promień i wysokość łuku; dla paletki 2× ogranicza wysokość łuku do 70% wysokości paletki, żeby kształt się nie zniekształcał.

\- \*\*linie 39–62:\*\* funkcja `zbudujKsztalt()` – tworzy 25 punktów górnego łuku (24 segmenty) oraz 2 dolne rogi paletki.

\- \*\*linie 64–75:\*\* funkcja `aktualizujKolor()` – zwykły wygląd paletki i wyróżniony (jaśniejszy kolor + żółta ramka) podczas bonusu 2×.

\- \*\*linie 78–91:\*\* konstruktor z opcjonalnym parametrem `maxKatStopnie = 25.f` oraz wywołaniami `przeliczLuk()` i `zbudujKsztalt()`.

\- \*\*linie 120–135:\*\* nowe metody `setSzerokosc()` (zmiana szerokości z przebudową łuku) oraz `setWyrozniona()`.

\- \*\*linie 147–151:\*\* gettery do geometrii łuku (`getPromienLuku()`, `getMaxKatRad()`, `getWysokoscLuku()`, `getArcCenterY()`, `getArcEdgeY()`), używane przez kolizję w `Pilka.h`.



\### `Pilka.h` (95 → 177 linii)

\- \*\*linie 16–22:\*\* przepisany konstruktor (zwykłe przypisania w ciele zamiast listy inicjalizacyjnej).

\- \*\*linie 38–45:\*\* nowa metoda `setSpeed()` – zmienia prędkość piłki bez zmiany kierunku lotu (używane przez strefy ±20% i przy wczytaniu zapisu).

\- \*\*linie 48–52:\*\* nowa metoda `setWyglad()` – zmiana koloru i ramki piłki dla aktywnej Strzały lub Bomby.

\- \*\*linia 55:\*\* zakomentowana nazwa nieużywanego parametru `height` w `collideWalls()`.

\- \*\*linie 72–147:\*\* przepisane `collidePaddle()` – zamiast prostego odwrócenia `vy` realizuje odbicie wektorowe od łuku paletki (`v' = v - 2(v·n)n`), obsługuje trafienia w rogi, pilnuje minimalnej składowej pionowej (`minVyRatio = 0.25f`) i wypycha piłkę nad paletkę, żeby się nie przyklejała.

\- \*\*linie 174–176:\*\* `getGlobalBounds()` liczy hitbox ręcznie na podstawie `x`, `y` i `radius`, żeby obwódka graficzna przy Strzale albo Bombie nie powiększała kolizji.



\### `Stone.h` (48 → 54 linie) i `Stone.cpp` (8 → 9 linii)

\- \*\*`Stone.h`, linie 12–19:\*\* przepisany konstruktor z `if (L > 0)`.

\- \*\*`Stone.h`, linie 27–36:\*\* `trafienie(int obrazenia = 1)` przyjmuje teraz liczbę obrażeń (domyślnie 1), pomija wartości `<= 0` i ogranicza HP od dołu do 0 (dla strefy x2).

\- \*\*`Stone.h`, linie 38–44:\*\* uproszczony warunek indeksowania kolorów (`< 4` i `m\_colorLUT\[3]`) w `aktualizujKolor()`.

\- \*\*`Stone.cpp`, linia 3:\*\* przeniesiony komentarz z opisem kolorów nad tablicę `m\_colorLUT`.



\### `GameState.h` (33 → 43 linie) i `GameState.cpp` (88 → 141 linii)

\- \*\*`GameState.h`, linie 22–25:\*\* nowe pola `score`, `lives`, `hasScore`, `hasLives`.

\- \*\*`GameState.h`, linie 29–30:\*\* `capture()` rozszerzone o opcjonalne parametry `currentScore = -1` i `currentLives = -1`.

\- \*\*`GameState.h`, linie 39–42:\*\* gettery `getScore()`, `getLives()`, `hasSavedScore()`, `hasSavedLives()`.

\- \*\*`GameState.cpp`, linie 4–36:\*\* `capture()` zapisuje teraz również punkty i życia (jeśli przekazano wartość `>= 0`).

\- \*\*`GameState.cpp`, linie 54–65:\*\* `saveToFile()` dopisuje na końcu pliku opcjonalne linie `SCORE` i `LIVES`, zamyka plik i sprawdza `file.fail()`.

\- \*\*`GameState.cpp`, linie 100–129:\*\* `loadFromFile()` odczytuje linie `SCORE` i `LIVES` (jeśli występują) i dalej poprawnie wczytuje starsze pliki bez tych linii.

\- \*\*`GameState.cpp`, linie 137–139:\*\* w `apply()` zwykła pętla indeksowa z `push\_back` zamiast `emplace\_back`.



\### `Menu.h` (24 → 27 linii) i `Menu.cpp` (73 → 76 linii)

\- \*\*`Menu.h`, linia 3 i linie 17–18:\*\* dodany `#include <string>` oraz prywatne metody `wysrodkujTekst()` i `zamienNaUtf8()`.

\- \*\*`Menu.cpp`, linie 3–13:\*\* funkcje pomocnicze przeniesione z anonimowego `namespace` do klasy `Menu`.

\- \*\*`Menu.cpp`, linie 25–37:\*\* zamiana `std::array` na zwykłą tablicę `std::string` i pętli na `push\_back`.

\- \*\*`Menu.cpp`, linie 54–68:\*\* zawijanie wyboru w `przesunG()` i `przesunD()` rozpisane prostym `if` zamiast operatora `%`.



\### `game.h` (76 → 152 linie)

\- \*\*linia 3 i linia 69:\*\* usunięty `#include <memory>`; zamiast `std::unique\_ptr<Menu>` jest zwykły wskaźnik `Menu\*` (zwalniany w destruktorze).

\- \*\*linie 20–32:\*\* nowe enumy `TypStrefy` i `NagrodaPilki`.

\- \*\*linie 36–63:\*\* zamiana `static constexpr` na stałe `const` oraz dodanie parametrów rozgrywki (prędkość piłki `5.f`, czas przed serwem `1.0f`, czasy trwania i przerw stref, szanse procentowe nagród i czas paletki 2×).

\- \*\*linie 81–102:\*\* nowe pola dla timera serwu, stanu strefy, licznika osłabionych trafień (`m\_weakHitCounter`), aktywnej nagrody i timerów efektów wizualnych.

\- \*\*linie 104–150:\*\* deklaracje nowych metod (strefy, nagrody, serw, sortowanie wyników, rysowanie efektów/stref/podglądu serwu) oraz destruktora `\~Game()`.



\### `game.cpp` (404 → 868 linii)

\- \*\*linie 10–27:\*\* funkcje pomocnicze `toSfString()`, `formatujCzas()` i `losujPrzerweStrefy()` (losuje przerwę 10–16 s).

\- \*\*linie 29–58:\*\* w konstruktorze dodane `std::srand(...)`, tworzenie `m\_menu = new Menu(...)`, reset efektów i przygotowanie pierwszego serwu; dodany destruktor `\~Game()` z `delete m\_menu`.

\- \*\*linie 87–103:\*\* `resetujEfektyRozgrywki()` – czyści strefę, nagrodę na piłce, szeroką paletkę i efekty wizualne.

\- \*\*linie 105–113:\*\* `aktualizujWygladPilki()` – ustawia kolor i obwódkę piłki dla Strzały (cyjan z białą ramką) i Bomby (pomarańczowy z żółtą ramką).

\- \*\*linie 115–144:\*\* `przygotujSerw(bool latwyStart)` – zastępuje dawne `resetujPilke()`; ustawia paletkę na środku, losuje kąt (15–40° na starcie, 6–14° po stracie życia), wypisuje go w konsoli i włącza 1 s odliczania.

\- \*\*linie 156–209:\*\* obsługa stref połówkowych (`losujNowaStrefe()`, `aktualizujStrefe()`, `czyWStrefie()`, `czyStrefaPodwajaObrazenia()`).

\- \*\*linie 211–245:\*\* `obliczObrazeniaNormalne()` i `zadajObrazeniaBlokowi()` – liczenie obrażeń w strefach (`2x` oraz `0`/`1` co drugie trafienie w `x0.5`) i punktacji (10 pkt za 1 HP + 10 pkt bonusu za zniszczenie bloku).

\- \*\*linie 247–298:\*\* `aktywujStrzale()` (uszkadza bloki w kolumnie od trafionego w górę) i `aktywujBombe()` (obszar 3×3); obie respektują strefę `x2` i nie wywołują kolejnych losowań nagród.

\- \*\*linie 300–321:\*\* `losujNagrode()` – losuje nagrodę po zniszczeniu bloku zwykłym trafieniem (10% paletka 2×, 5% Strzała, 5% Bomba; aktywnej Strzały/Bomby nie nadpisuje).

\- \*\*linie 324–334:\*\* `posortujWyniki()` – proste sortowanie malejące listy Top 5 zamiast `std::sort` (wywoływane w liniach `347` i `359`).

\- \*\*linie 400–423:\*\* przy wczytywaniu gry z menu resetuje efekty, ustawia bazową prędkość piłki oraz odtwarza `m\_score` i `m\_lives` z zapisu.

\- \*\*linie 436–464:\*\* przy pauzie (`P`) i zapisie (`F5`) przekazuje `m\_score` i `m\_lives` do `capture()`.

\- \*\*linie 488–555:\*\* w `update()` ogranicza `clampedDt` do `0.1f`, odlicza efekty wizualne, pozwala ruszać paletką już w trakcie 1 s przed serwem, odlicza czas szerokiej paletki, aktualizuje strefy i skaluje prędkość piłki (±20%).

\- \*\*linie 561–612:\*\* przy kolizji piłki z blokiem uruchamia Strzałę/Bombę albo zwykłe obrażenia + losowanie nagrody; po stracie życia wywołuje `przygotujSerw(true)`.

\- \*\*linie 628–734:\*\* nowe metody rysowania: `drawZoneOverlay()` (półprzezroczysta połówka ekranu, linia środkowa i podpis z czasem), `drawSpecialEffects()` (promień Strzały i pierścień Bomby) oraz `drawServePreview()` (linia kierunku serwu i napis „Gotowy...”).

\- \*\*linie 763–779:\*\* w `drawHUD()` dodany pasek pod podpowiedzią klawiszy z informacją o gotowej Strzale/Bombie i czasie trwania paletki 2×.

\- \*\*linie 820–836:\*\* w `render()` dopięte rysowanie strefy i podglądu serwu.

\- \*\*linie 863–865:\*\* zmniejszona czcionka (`15u`) i obniżone położenie komunikatu statusu (`HEIGHT - 16.f`).



\### `tests.cpp` (163 → 247 linii)

\- \*\*linie 13–15:\*\* `almostEqual` zmienione na `prawieRowne` i wyjęte z anonimowego `namespace`.

\- \*\*linie 33–45:\*\* w `testPaletka()` sprawdzenie poszerzenia paletki 2× (limit wysokości łuku, `clampToBounds` na 200 px i powrót do 100 px).

\- \*\*linie 57–70:\*\* w `testPilka()` testy `setSpeed()` oraz sprawdzanie, czy obwódka Strzały/Bomby nie zmienia rozmiaru `getGlobalBounds()`.

\- \*\*linie 108–152:\*\* nowa funkcja `testOdbicieOptyczne()` – sprawdza równość cosinusa kąta padania i odbicia względem normalnej na środku, zboczu paletki 100 px i zboczu paletki 200 px.

\- \*\*linie 154–169:\*\* w `testStone()` dodane testy `trafienie(0)` i `trafienie(2)`.

\- \*\*linie 180–237:\*\* w `testGameState()` sprawdzanie zapisu i odczytu `SCORE`/`LIVES` oraz wczytywania starszego pliku bez tych linii (`test\_save\_legacy.txt`).

\- \*\*linia 242:\*\* wywołanie `testOdbicieOptyczne()` w `main()`.



\### `run.bat` i `run\_tests.bat` (20 → 36 linii)

\- \*\*linie 2–21:\*\* dodane `setlocal`, `cd /d "%\~dp0"`, zmienione ścieżki z `E:\\208913\\...` na `C:\\SFML\\mingw64\\bin` i `C:\\SFML\\SFML-3.0.0` oraz sprawdzanie przed kompilacją, czy istnieje `g++.exe` i `SFML\\Graphics.hpp`.



\### `.gitignore` (11 → 12 linii)

\- \*\*linia 8:\*\* dodany plik tymczasowy `test\_save\_legacy.txt`.



\### `main.cpp` (7 linii)

\- bez zmian.

