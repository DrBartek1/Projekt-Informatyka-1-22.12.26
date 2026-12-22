# Arkanoid+

Projekt gry Arkanoid w C++17 z użyciem SFML 3.0.0. Względem podstawowej wersji zadania dodane zostały: zaokrąglona paletka z odbiciem optycznym, losowy serw z podglądem kierunku, strefy połówkowe, nagrody za niszczenie bloków oraz zapis punktów i żyć.

## Uruchomienie i testy

Projekt jest przygotowany pod Windowsa z MinGW i SFML 3.0.0 (ścieżki ustawione w skryptach: `C:\SFML\mingw64\bin` i `C:\SFML\SFML-3.0.0`).

- **Gra:** uruchom `run.bat` (kompiluje do `sfml-app.exe` i startuje).
- **Testy:** uruchom `run_tests.bat` (kompiluje do `tests.exe` i uruchamia testy jednostkowe bez otwierania okna gry).

Jeśli masz SFML albo MinGW w innym katalogu, zmień zmienne `MINGW_BIN` i `SFML_DIR` na początku obu skryptów `.bat`.

## Sterowanie

- **Menu:** `Góra`/`Dół` – wybór opcji, `Enter` – zatwierdzenie, `Esc` – wyjście.
- **W grze:** `A`/`D` lub `Lewo`/`Prawo` – ruch paletką, `P` – pauza, `F5` – zapis do `zapis.txt`, `Esc` – powrót do menu.
- **Pauza:** `P` – wznowienie, `F5` – zapis stanu, `Esc` – powrót do menu.

## Gdzie znajdują się nowe mechaniki (pliki i linijki)

### 1. Zaokrąglona paletka i odbicie optyczne
Górna krawędź paletki jest wypukłym łukiem, a kąt odbicia piłki zależy od miejsca trafienia.

- **`paletka.h`:**
  - **linie 13–18:** pola geometrii łuku, flaga wyróżnienia `m_wyrozniona` i kształt `sf::ConvexShape`.
  - **linie 20–37:** `przeliczLuk()` – liczenie promienia i wysokości łuku (dla szerokości 2× limit do 70% wysokości paletki).
  - **linie 39–62:** `zbudujKsztalt()` – budowanie górnego łuku z 24 segmentów i 2 dolnych rogów.
  - **linie 64–75:** `aktualizujKolor()` – zwykły wygląd paletki i wyróżniony (jaśniejszy kolor + żółta ramka) na czas bonusu 2×.
  - **linie 78–91:** konstruktor z domyślnym kątem brzegu łuku `maxKatStopnie = 25.f`.
  - **linie 120–135:** `setSzerokosc()` i `setWyrozniona()` (zmiana szerokości pod bonus z przebudową łuku).
  - **linie 147–151:** gettery geometrii łuku (`getPromienLuku()`, `getMaxKatRad()`, `getWysokoscLuku()`, `getArcCenterY()`, `getArcEdgeY()`).
- **`Pilka.h`:**
  - **linie 72–147:** `collidePaddle()` – odbicie wektorowe od normalnej do łuku (`v' = v - 2(v·n)n`), obsługa trafień w rogi, limit minimalnej składowej pionowej (`minVyRatio = 0.25f`) i wypychanie piłki nad paletkę.

### 2. Losowy serw z 1 s odliczania
Na początku gry piłka startuje pod losowym kątem 15–40° (w lewo lub w prawo), a po stracie życia pod kątem 6–14°. Przed ruchem piłki jest 1 sekunda przerwy z widoczną linią kierunku.

- **`game.h`:**
  - **linie 47–48:** stałe `PREDKOSC_PILKI` (`5.f`) i `CZAS_PRZED_SERWEM` (`1.0f`).
  - **linia 81:** timer odliczania `m_serveTimer`.
- **`game.cpp`:**
  - **linie 115–144:** `przygotujSerw(bool latwyStart)` – ustawienie paletki na środku, losowanie strony i kąta, reset piłki oraz start timera 1 s.
  - **linie 514–531:** ruch paletki dostępny w trakcie odliczania i wstrzymanie piłki do wyzerowania `m_serveTimer`.
  - **linie 603–612:** wywołanie `przygotujSerw(true)` po stracie życia.
  - **linie 711–734:** `drawServePreview()` – rysowanie linii kierunku lotu piłki i napisu `"Gotowy..."`.
  - **linie 823–825:** wywołanie `drawServePreview()` w `render()`.

### 3. Strefy połówkowe
Co 10–16 s na lewej lub prawej połowie planszy pojawia się na 6 s jedna z czterech stref: `OBR. x2`, `OBR. x0.5` (co drugie trafienie zabiera 1 HP), `CZAS -20%` albo `CZAS +20%`.

- **`game.h`:**
  - **linie 20–26:** `enum class TypStrefy`.
  - **linie 52–54:** czasy przerw i trwania strefy.
  - **linie 86–90:** pola stanu strefy (m.in. `m_strefa`, `m_strefaLewa`, `m_strefaTimer`, `m_weakHitCounter`).
- **`game.cpp`:**
  - **linie 23–27:** `losujPrzerweStrefy()` (losowanie przerwy 10–16 s).
  - **linie 156–209:** `losujNowaStrefe()`, `aktualizujStrefe()`, `czyWStrefie()` i `czyStrefaPodwajaObrazenia()`.
  - **linie 211–229:** `obliczObrazeniaNormalne()` – obrażenia w strefie `OBR. x2` oraz licznik co drugiego trafienia w `OBR. x0.5`.
  - **linie 231–245:** `zadajObrazeniaBlokowi()` – zadawanie obrażeń i naliczanie punktów (10 pkt za 1 HP + 10 pkt za zniszczenie bloku).
  - **linie 544–555:** aktualizacja strefy i skalowanie prędkości piłki (`0.8f` / `1.2f`) w `update()`.
  - **linie 628–669:** `drawZoneOverlay()` – półprzezroczysta połówka planszy, linia środkowa i podpis z czasem.
  - **linie 821, 830:** wywołanie `drawZoneOverlay()` w `render()` (dla stanów `Playing` i `Paused`).
- **`Pilka.h`:**
  - **linie 38–45:** `setSpeed()` – zmiana prędkości piłki bez zmiany kierunku lotu.
- **`Stone.h`:**
  - **linie 27–36:** `trafienie(int obrazenia = 1)` – parametr obrażeń pod strefę `x2`.

### 4. Nagrody za zniszczenie bloku
Po rozbiciu bloku zwykłym trafieniem losowana jest jedna z nagród: **Paletka 2×** (10% na 10 s), **Strzała** (5%, jednorazowo uderza kolumnę bloków w górę) albo **Bomba 3×3** (5%, jednorazowo uderza kwadrat 3×3 wokół trafienia, bez odpalania kolejnych nagród).

- **`game.h`:**
  - **linie 28–32:** `enum class NagrodaPilki`.
  - **linie 57–60:** szanse procentowe nagród i czas działania szerokiej paletki.
  - **linie 93–102:** pola aktywnej nagrody, timera szerokiej paletki i timerów efektów wizualnych.
- **`game.cpp`:**
  - **linie 87–103:** `resetujEfektyRozgrywki()` – czyszczenie stref, nagród i efektów przy nowej grze oraz wczytaniu zapisu.
  - **linie 105–113:** `aktualizujWygladPilki()` – kolor i ramka piłki dla Strzały i Bomby.
  - **linie 247–270:** `aktywujStrzale()` – uderzenie bloków w kolumnie od trafionego w górę (z uwzględnieniem strefy `x2`).
  - **linie 272–298:** `aktywujBombe()` – uderzenie obszaru 3×3 wokół trafionego bloku (z uwzględnieniem strefy `x2`).
  - **linie 300–321:** `losujNagrode()` – losowanie bonusu (nie nadpisuje aktywnej Strzały ani Bomby).
  - **linie 501–508:** odliczanie timerów animacji Strzały i Bomby.
  - **linie 534–542:** odliczanie czasu szerokiej paletki i powrót do `PADDLE_BASE_WIDTH`.
  - **linie 588–598:** uruchamianie Strzały/Bomby albo zwykłego trafienia i losowania nagrody przy kolizji z blokiem.
  - **linie 680–709:** `drawSpecialEffects()` – rysowanie promienia Strzały i fali Bomby.
  - **linie 763–779:** wyświetlanie aktywnych bonusów w `drawHUD()`.
- **`Pilka.h`:**
  - **linie 48–52:** `setWyglad()` – zmiana koloru i ramki piłki.
  - **linie 174–176:** `getGlobalBounds()` – hitbox liczony ręcznie z `radius`, żeby obwódka graficzna nie powiększała kolizji.

### 5. Zapis punktów i żyć w `zapis.txt`
Do pliku zapisu dopisywane są opcjonalne linie `SCORE` i `LIVES`, z zachowaniem obsługi starszego formatu bez tych linii.

- **`GameState.h`:**
  - **linie 22–25:** pola `score`, `lives`, `hasScore`, `hasLives`.
  - **linie 29–30:** rozszerzone `capture(..., int currentScore = -1, int currentLives = -1)`.
  - **linie 39–42:** gettery `getScore()`, `getLives()`, `hasSavedScore()`, `hasSavedLives()`.
- **`GameState.cpp`:**
  - **linie 21–35:** zapisywanie punktów i żyć w `capture()`.
  - **linie 54–59:** dopisywanie linii `SCORE` i `LIVES` w `saveToFile()`.
  - **linie 100–129:** odczyt opcjonalnych linii `SCORE` i `LIVES` w `loadFromFile()`.
- **`game.cpp`:**
  - **linie 401–419:** wczytywanie `m_score` i `m_lives`, reset efektów i przywrócenie bazowej prędkości piłki.
  - **linie 437, 441:** przekazywanie `m_score` i `m_lives` do `capture()` przy pauzie (`P`) i zapisie (`F5`).

### 6. Testy jednostkowe nowych mechanik
- **`tests.cpp`:**
  - **linie 33–44:** test poszerzenia paletki 2× (limit wysokości łuku, `clampToBounds` dla 200 px i powrót do 100 px).
  - **linie 57–69:** testy `setSpeed()` oraz stałego rozmiaru `getGlobalBounds()` mimo obwódki.
  - **linie 108–152:** `testOdbicieOptyczne()` – sprawdzenie kąta odbicia względem normalnej dla paletki 100 px i 200 px.
  - **linie 159–163:** testy `trafienie(0)` i `trafienie(2)`.
  - **linie 191–221:** testy zapisu/odczytu `SCORE`/`LIVES` oraz starszego formatu (`test_save_legacy.txt`).
  - **linia 242:** wywołanie `testOdbicieOptyczne()` w `main()`.
