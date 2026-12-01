# AntoVim

Prosty konsolowy edytor tekstu wzorowany na Vimie, napisany w C++ z użyciem biblioteki `ncurses` (Linux).

## Funkcjonalności

### Tryb NORMAL (domyślny)
* `h`, `j`, `k`, `l` – poruszanie kursorem (lewo, dół, góra, prawo)
* `d` – usunięcie bieżącej linii
* `i` – przejście do trybu INSERT
* `:` – przejście do wpisywania komend
* `/` – przejście do wyszukiwania tekstu

### Tryb INSERT
* wpisywanie znaków ASCII w miejscu kursora
* `Enter` – podział linii na dwie
* `Backspace` – usunięcie znaku przed kursorem
* `Esc` – powrót do trybu NORMAL

### Tryb COMMAND
* `:w` – zapisanie pliku
* `:q` – wyjście z programu
* `/<tekst>` – wyszukanie pierwszego wystąpienia frazy i przeniesienie kursora
* `Esc` – anulowanie i powrót do trybu NORMAL

## Kompilacja i uruchomienie

Wymagany jest kompilator `g++` oraz biblioteka `ncurses` (`libncurses-dev` na Ubuntu/Debianie).

```bash
g++ -Wall -Wextra TextBuffer.cpp EditorMode.cpp NormalMode.cpp InsertMode.cpp CommandMode.cpp AntoVim.cpp main.cpp -lncurses -o antovim
```

Uruchomienie z nowym plikiem (`untitled.txt`):
```bash
./antovim
```

Uruchomienie z konkretnym plikiem:
```bash
./antovim test.txt
```

## Schemat klas UML

```mermaid
classDiagram
    class TextBuffer {
        -vector~string~ lines
        -string filename
        -int cursorRow
        -int cursorCol
        -clampCursor() void
        +TextBuffer()
        +TextBuffer(file: string)
        +getFilename() string
        +getCursorRow() int
        +getCursorCol() int
        +setCursor(row: int, col: int) void
        +getLineCount() int
        +getLine(index: int) string
        +moveLeft() void
        +moveRight() void
        +moveUp() void
        +moveDown() void
        +insertChar(c: char) void
        +insertNewLine() void
        +backspace() void
        +deleteLine() void
        +findText(query: string, foundRow: int&, foundCol: int&) bool
        +loadFromFile() bool
        +saveToFile() bool
    }

    class EditorMode {
        <<abstract>>
        -string name
        +EditorMode(modeName: string)
        +~EditorMode()
        +getName() string
        +handleKey(key: int, buffer: TextBuffer&)* ModeAction
        +getStatusBarText()* string
    }

    class NormalMode {
        +NormalMode()
        +handleKey(key: int, buffer: TextBuffer&) ModeAction
        +getStatusBarText() string
    }

    class InsertMode {
        +InsertMode()
        +handleKey(key: int, buffer: TextBuffer&) ModeAction
        +getStatusBarText() string
    }

    class CommandMode {
        -char prefix
        -string input
        -executeCommand(cmd: string, buffer: TextBuffer&) ModeAction
        -executeSearch(query: string, buffer: TextBuffer&) void
        +CommandMode()
        +start(commandPrefix: char) void
        +handleKey(key: int, buffer: TextBuffer&) ModeAction
        +getStatusBarText() string
    }

    class AntoVim {
        -TextBuffer buffer
        -NormalMode normalMode
        -InsertMode insertMode
        -CommandMode commandMode
        -EditorMode* currentMode
        -bool running
        -initScreen() void
        -draw() void
        -handleAction(action: ModeAction) void
        +AntoVim()
        +AntoVim(filename: string)
        +~AntoVim()
        +run() void
    }

    EditorMode <|-- NormalMode
    EditorMode <|-- InsertMode
    EditorMode <|-- CommandMode
    AntoVim *-- TextBuffer
    AntoVim *-- NormalMode
    AntoVim *-- InsertMode
    AntoVim *-- CommandMode
    AntoVim --> EditorMode : currentMode
    EditorMode ..> TextBuffer : uses
```
