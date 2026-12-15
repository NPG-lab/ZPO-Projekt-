# Roguelike w terminalu (C++)

Prosta gra typu roguelike działająca w terminalu, napisana w C++17 w sposób obiektowy. Plansza z labiryntem jest generowana losowo, a po dotarciu do wyjścia czeka kolejny, większy poziom.

```
Poziom: 1   Kroki: 0
#####################
#@  #       #       #
### # ##### # ##### #
#   #     # #     # #
# ####### # ##### # #
#       # #     #   #
####### # ##### #####
#     # #     #     #
# ### # ##### ##### #
#   #         #    >#
#####################
```

**Platforma docelowa wydań:** Windows 10/11 (x64). Kod działa także na Linuksie i macOS (budowanie ze źródeł), ale gotowe paczki z [wydań](../../releases) są budowane dla Windowsa.

## Funkcje

- losowy labirynt generowany algorytmem *recursive backtracker* (DFS z cofaniem)
- opcjonalne pętle w labiryncie, żeby nie był „idealny" (jedna ścieżka do wyjścia)
- poruszanie postacią klawiszami WASD lub strzałkami
- kolejne poziomy z coraz większą planszą
- działa na Windowsie, Linuksie i macOS (bez zewnętrznych bibliotek)

## Sterowanie

| Klawisz | Akcja |
|---|---|
| `W` / `↑` | ruch w górę |
| `S` / `↓` | ruch w dół |
| `A` / `←` | ruch w lewo |
| `D` / `→` | ruch w prawo |
| `Q` | wyjście z gry |

Cel: dojść z pozycji startowej (`@`) do wyjścia (`>`).

## Wymagania

- kompilator C++ obsługujący C++17 (g++ 9+, clang 10+, MSVC 2019+)
- [CMake](https://cmake.org/) w wersji **3.25 lub nowszej**
- [Ninja](https://ninja-build.org/) (generator używany przez presety)
- dostęp do internetu przy pierwszej konfiguracji (CMake pobiera GoogleTest)

<details>
<summary>Instalacja zależności</summary>

**Windows (MSYS2, okno „MSYS2 UCRT64"):**

```bash
pacman -S mingw-w64-ucrt-x86_64-gcc mingw-w64-ucrt-x86_64-cmake mingw-w64-ucrt-x86_64-ninja
```

Folder `C:\msys64\ucrt64\bin` musi być w `PATH`.

**Ubuntu / Debian:** `sudo apt install build-essential cmake ninja-build`

**macOS:** `brew install cmake ninja`

</details>

## Budowanie i uruchamianie gry

```bash
cmake --preset default
cmake --build --preset default
```

Uruchomienie:

```bash
./build/roguelike          # Linux / macOS
.\build\roguelike.exe      # Windows (PowerShell)
```

> **Uwaga:** grę uruchamiaj w prawdziwym terminalu (np. w zintegrowanym terminalu VS Code, Windows Terminal), a nie w panelu *Output* ani przyciskiem „Run Code". Gra czyta pojedyncze klawisze w trybie raw, którego te panele nie obsługują. Terminal powinien mieć co najmniej ok. 35 wierszy wysokości i 80 kolumn szerokości na późniejszych poziomach.

## Testy

Testy jednostkowe napisane są w [GoogleTest](https://github.com/google/googletest). Cały cykl (konfiguracja, budowanie, uruchomienie testów) wykonuje **jedno polecenie**, takie samo na każdym systemie:

```bash
cmake --workflow --preset test
```

Przy błędzie CTest wypisuje szczegóły nieudanych testów. Jeśli projekt jest już zbudowany, same testy uruchomisz tak:

```bash
ctest --test-dir build --output-on-failure
```

Pojedynczy test lub grupę możesz uruchomić filtrem, np. `./build/roguelike_tests --gtest_filter=PlayerTest.*`.

<details>
<summary>Bez presetów (starsze CMake lub inny generator)</summary>

```bash
cmake -S . -B build
cmake --build build
ctest --test-dir build --output-on-failure
```

</details>

### Co jest testowane

Testy obejmują całą warstwę domenową (klasy niezależne od terminala), łącznie z przypadkami brzegowymi i błędnymi danymi:

| Klasa | Plik z testami | Przykładowe przypadki |
|---|---|---|
| `Position` | `test/test_position.cpp` | równość i nierówność, dodawanie, wartości ujemne, wartości graniczne `int` |
| `Entity` | `test/test_entity.cpp` | przechowywanie pozycji i znaku, wirtualny destruktor, użycie przez wskaźnik do bazy |
| `Maze` | `test/test_maze.cpp` | wymiary, granice planszy, odczyt/zapis poza planszą, przechodniość pól, błędne wymiary (`0`, ujemne) rzucają `std::invalid_argument` |
| `MazeGenerator` | `test/test_maze_generator.cpp` | nieparzyste wymiary, zbyt małe i ujemne rozmiary, ściany na obrzeżu, osiągalność wyjścia dla wielu seedów, idealny labirynt jako drzewo, powtarzalność seeda, błędny `loopChance` (poza `[0, 1]`, `NaN`, nieskończoność) |
| `Player` | `test/test_player.cpp` | ruch w czterech kierunkach, blokada na ścianach, wyjście poza planszę, licznik kroków, przejście wygenerowanego labiryntu od startu do wyjścia |

Klasy `Terminal`, `Renderer` i `Game` zależą od wejścia i wyjścia terminala, więc nie są objęte testami jednostkowymi.

## Ciągła integracja (CI)

Plik `.github/workflows/ci.yml` uruchamia GitHub Actions przy każdym `push` do gałęzi **`main`** oraz przy pull requestach do niej. Pipeline buduje grę i testy, a następnie uruchamia testy tym samym poleceniem co lokalnie (`cmake --workflow --preset test`). Nieprzechodzące testy oznaczają commit lub PR jako nieudany.

Jeśli Twoja główna gałąź nazywa się inaczej (np. `master`), zmień nazwę w sekcjach `branches` w pliku `ci.yml`.

Znaczek statusu do wklejenia na górę README (podmień `UŻYTKOWNIK/REPOZYTORIUM`):

```markdown
![CI](https://github.com/UŻYTKOWNIK/REPOZYTORIUM/actions/workflows/ci.yml/badge.svg)
```

## Wydania (pipeline wydania)

Plik `.github/workflows/release.yml` uruchamia się **wyłącznie** po wypchnięciu tagu w formacie `vX.Y.Z` ([wersjonowanie semantyczne](https://semver.org/lang/pl/)), np. `v0.1.0`. Nie reaguje na zwykłe commity ani gałęzie. Pipeline:

1. buduje grę na runnerze `windows-latest` (MSYS2 UCRT64, tryb Release, linkowanie statyczne, więc program nie wymaga żadnych bibliotek MSYS2),
2. uruchamia testy jednostkowe (wydanie nie powstanie, jeśli któryś test nie przejdzie),
3. pakuje program do archiwum `roguelike-vX.Y.Z-windows.zip` (zawiera `roguelike.exe` i `README.md`),
4. publikuje archiwum w **GitHub Releases**: tworzy wydanie z automatycznymi notatkami albo, jeśli wydanie dla tagu już istnieje (utworzone w przeglądarce), dołącza do niego paczkę.

### Jak utworzyć wydanie

Najpierw upewnij się, że ostatni commit na `main` ma zielony pipeline testowy. Wydanie możesz utworzyć na dwa sposoby.

**W przeglądarce (GitHub):**

1. Na stronie repozytorium wejdź w **Releases** (prawa kolumna) i kliknij **Draft a new release** (lub **Create a new release**).
2. Kliknij **Choose a tag**, wpisz numer wersji, np. `v0.1.0`, i wybierz **Create new tag: v0.1.0 on publish**. Gałąź docelowa (*Target*) to `main`.
3. Wpisz tytuł, np. `Roguelike v0.1.0`, i kliknij **Publish release**.
4. Publikacja tworzy tag, a tag uruchamia pipeline wydania. Po 2–3 minutach pipeline dołącza do wydania paczkę `roguelike-v0.1.0-windows.zip`. Postęp widać w zakładce **Actions**.

**W terminalu:**

```powershell
git pull
git tag v0.1.0
git push origin v0.1.0
```

W tym wariancie pipeline sam tworzy wydanie z notatkami i paczką.

Kolejne wydania tworzysz tak samo, zmieniając numer (`v0.2.0`, `v1.0.0`). Każdy tag wskazuje na commit, na którym go utworzono, więc przed kolejnym tagiem wprowadź i wypchnij zmiany w kodzie.

### Jak uruchomić pobraną paczkę

1. Pobierz `roguelike-vX.Y.Z-windows.zip` z zakładki **Releases** i rozpakuj.
2. Otwórz **PowerShell** lub **Windows Terminal** w rozpakowanym folderze (nie klikaj dwukrotnie pliku `.exe`, bo okno zamknie się po zakończeniu gry).
3. Uruchom: `.\roguelike.exe`

## Struktura projektu

```
.
├── app/
│   └── main.cpp                   # punkt wejścia
├── include/                       # nagłówki
│   ├── Entity.hpp
│   ├── Game.hpp
│   ├── Maze.hpp
│   ├── MazeGenerator.hpp
│   ├── Player.hpp
│   ├── Position.hpp
│   ├── Renderer.hpp
│   └── Terminal.hpp
├── src/                           # implementacje
│   ├── Game.cpp
│   ├── Maze.cpp
│   ├── MazeGenerator.cpp
│   ├── Player.cpp
│   ├── Renderer.cpp
│   └── Terminal.cpp
├── test/                          # testy jednostkowe (GoogleTest)
│   ├── MazeTestUtils.hpp          # pomocnicze funkcje (BFS, ścieżki)
│   ├── TestPrinters.hpp           # czytelne wypisywanie typów w błędach
│   ├── test_entity.cpp
│   ├── test_maze.cpp
│   ├── test_maze_generator.cpp
│   ├── test_player.cpp
│   └── test_position.cpp
├── .github/workflows/
│   ├── ci.yml                     # pipeline testowy (push do main)
│   └── release.yml                # pipeline wydania (tagi vX.Y.Z)
├── CMakeLists.txt
├── CMakePresets.json
└── README.md
```

| Klasa | Warstwa | Rola |
|---|---|---|
| `Position` | domena | współrzędne `{x, y}` |
| `Maze` | domena | siatka kafelków (`Wall`, `Floor`, `Exit`), sprawdzanie przechodniości pól |
| `MazeGenerator` | domena | losowe generowanie labiryntu |
| `Entity` | domena | bazowa klasa obiektów na planszy |
| `Player` | domena | postać gracza i jej ruch po labiryncie |
| `Terminal` | interfejs | obsługa terminala (tryb raw, odczyt klawiszy), RAII |
| `Renderer` | interfejs | rysowanie planszy i interfejsu |
| `Game` | interfejs | pętla gry, przechodzenie między poziomami |

Klasy domenowe tworzą bibliotekę `roguelike_core`, z którą linkują zarówno gra, jak i testy.

## Jak działa generator labiryntu

1. Plansza o nieparzystych wymiarach jest cała wypełniona ścianami.
2. Algorytm startuje z pola `(1, 1)` i w pętli losuje nieodwiedzonego sąsiada oddalonego o 2 pola, przebijając ścianę pomiędzy nimi.
3. Gdy nie ma już nieodwiedzonych sąsiadów, wraca po stosie do poprzedniego pola.
4. Opcjonalnie część ścian oddzielających dwa korytarze jest usuwana (`loopChance`), co tworzy pętle.
5. Wyjście ustawiane jest w prawym dolnym rogu.

Wymiary są zaokrąglane do nieparzystych i podnoszone do minimum 5x5, a `loopChance` musi należeć do przedziału `[0, 1]` (inaczej generator rzuca `std::invalid_argument`). Generator przyjmuje opcjonalny seed, więc można odtwarzać te same plansze:

```cpp
MazeGenerator gen(12345);
Maze maze = gen.generate(21, 11);
```

## Pomysły na rozwój

- potwory (`Monster : Entity`) z prostym AI, np. BFS w stronę gracza
- mgła wojny (widoczne tylko pola w promieniu gracza)
- generator pokoi i korytarzy za wspólnym interfejsem `IMapGenerator`
- statystyki gracza (HP, atak), przedmioty i ekwipunek
- zapis stanu gry

## Wykorzystanie AI

Przy tworzeniu projektu korzystano z asystenta AI. Poniższa tabela opisuje, które fragmenty powstały z jego pomocą i jak zostały zweryfikowane.

| Plik / fragment | Narzędzie | Do czego użyto i jak zweryfikowano |
|---|---|---|
| `include/Position.hpp`, `include/Entity.hpp` | Claude | wygenerowane klasy bazowe (współrzędne, encja); zweryfikowano testami `test_position.cpp` i `test_entity.cpp` (równość, dodawanie, wartości graniczne `int`, wirtualny destruktor) |
| `include/Maze.hpp`, `src/Maze.cpp` | Claude | wygenerowana klasa planszy; dodano walidację wymiarów (`std::invalid_argument` dla wartości `<= 0`); zweryfikowano testami `test_maze.cpp` (granice, odczyt i zapis poza planszą, błędne wymiary, poprawność indeksowania) |
| `src/MazeGenerator.cpp`, `generate()` | Claude | wygenerowany generator labiryntu (*recursive backtracker*) z opcjonalnymi pętlami; dodano walidację `loopChance` (przedział `[0, 1]`, odrzucane także `NaN`); zweryfikowano testami `test_maze_generator.cpp` (osiągalność wyjścia dla 150 seedów, idealny labirynt jako drzewo, powtarzalność seeda, błędne dane) |
| `src/Player.cpp`, `tryMove()` | Claude | wygenerowany ruch postaci i licznik kroków; zweryfikowano testami `test_player.cpp`, w tym testem integracyjnym, który przechodzi wygenerowany labirynt od startu do wyjścia |
| `src/Terminal.cpp`, `src/Renderer.cpp`, `src/Game.cpp` | Claude | wygenerowana obsługa terminala (tryb raw dla Linuksa/macOS i Windows), rysowanie planszy i pętla gry; bez testów jednostkowych (zależność od terminala), zweryfikowano kompilacją bez ostrzeżeń (g++) |
| `test/*.cpp` (70 testów) | Claude | wygenerowane testy jednostkowe w GoogleTest dla klas domenowych; zweryfikowano uruchomieniem całego zestawu (wszystkie przechodzą) oraz kontrolnym wprowadzeniem błędów do kodu (zły indeks planszy, liczenie nieudanych kroków, brak walidacji), po których testy zgłaszały niepowodzenia |
| `CMakeLists.txt`, `CMakePresets.json` | Claude | wygenerowana konfiguracja budowania i pobierania GoogleTest; zweryfikowano uruchomieniem `cmake --workflow --preset test` |
| `.github/workflows/ci.yml` | Claude | wygenerowany pipeline CI uruchamiający testy dla gałęzi `main`; korzysta z tego samego polecenia, które zweryfikowano lokalnie |
| `.github/workflows/release.yml` | Claude | wygenerowany pipeline wydania (tag `vX.Y.Z` → budowanie dla Windowsa, testy, paczka `.zip` z wersją w nazwie, publikacja w GitHub Releases); składnię sprawdzono parserem YAML, kod zbudowano z tymi samymi flagami (Release, `-static`) i uruchomiono testy na Linuksie, a wersję dla Windowsa skompilowano kompilatorem MinGW |
| `README.md`, `.gitignore` | Claude | wygenerowana dokumentacja i lista ignorowanych plików; polecenia z README sprawdzono, uruchamiając je po kolei |

## Licencja

Dodaj wybraną licencję (np. MIT) w pliku `LICENSE`.
