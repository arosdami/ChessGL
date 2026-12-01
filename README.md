<div align="center">
  <img src="screenshots/logo.png" alt="ChessGL logo" width="800" />
</div>

<div align="center">
  <a href="https://github.com/arosdami/ChessGL"><img src="https://img.shields.io/badge/GitHub-Repo-181717?style=for-the-badge&logo=github" alt="GitHub repository" /></a>
  <a href="https://github.com/arosdami/ChessGL/releases"><img src="https://img.shields.io/badge/Release-Download-2ea44f?style=for-the-badge" alt="Download release" /></a>
  <a href="#build-and-run"><img src="https://img.shields.io/badge/Build-Run-0A66C2?style=for-the-badge" alt="Build and run" /></a>
  <a href="#gameplay"><img src="https://img.shields.io/badge/How_to_Play-FFB000?style=for-the-badge" alt="How to play" /></a>
</div>

<p align="center">
  A chess program written in strict <strong>ISO C11</strong> (<code>ISO/IEC 9899:2011</code>), featuring <strong>OpenGL 3.3 Core Profile</strong> rendering,
  external configuration, local two-player gameplay, and a Minimax + alpha-beta AI opponent.
</p>

## Features

- Local two-player mode with alternating turns
- Single-player mode against AI with three difficulty levels (**Easy**, **Normal**, **Hard** — Minimax with alpha-beta pruning)
- Full chess rule set: piece movement, captures, pawn promotion, castling, *en passant*, check, checkmate, and stalemate
- Visual highlighting of selected pieces and valid destination squares
- Dark-themed main menu, AI difficulty menu, About screen, and in-game HUD
- 2D chess pieces loaded from a sprite sheet and built-in 5×7 ASCII bitmap font
- External configuration file (`resources/config.cfg`) for window settings, colors, UI dimensions, asset paths, and AI weights
- Fullscreen mode toggled with `F11` and embedded Windows application icon

![Gameplay screenshot](screenshots/sakk.png)

## Technologies

- **Language:** ISO C11 (`ISO/IEC 9899:2011` / [WG14 N1570](https://www.open-std.org/jtc1/sc22/wg14/www/docs/n1570.pdf))
- **Graphics:** OpenGL 3.3 Core Profile + custom GLSL 3.30 shaders
- **Window management and input:** GLFW 3.x
- **OpenGL function loading:** GLAD
- **Image loading:** `stb_image.h`
- **Compiler:** GCC / MinGW-w64 (MSYS2 UCRT64)

## Build and Run

### Prebuilt Binary (Windows)

Download the ready-to-run `ChessGL.exe` from the [GitHub Releases](https://github.com/arosdami/ChessGL/releases) page.

### Manual Compilation

The GLFW static libraries, GLAD, and `stb_image.h` are included in the repository, so no external package manager is required.

From the project root directory in the MSYS2 UCRT64 environment:

```bat
windres resources\ikon.rc -O coff -o resources\ikon.o

gcc -fsyntax-only -std=c11 -pedantic-errors -Wall -Wextra -Iinclude -Isrc ^
    src\main.c src\jatek_rajz.c src\tabla.c src\rajz.c src\menu.c src\ai.c src\babu.c src\config.c

gcc -mwindows -Wall -Wextra -std=c11 -Iinclude -Isrc ^
    src\main.c src\jatek_rajz.c src\tabla.c src\rajz.c src\menu.c src\ai.c src\babu.c src\config.c src\glad.c src\stb_impl.c ^
    resources\ikon.o ^
    -o ChessGL.exe ^
    -Llib -lglfw3 -lopengl32 -lgdi32 -lm
```

To launch the application:

```bat
ChessGL.exe
```

*(If you want to build without the Windows icon, omit `windres` and `resources\ikon.o`.)*

## Controls

| Key / Input | Action |
|---|---|
| Left mouse button | Select a piece, then select its destination square |
| `ESC` | Return to the main menu (or exit from the main menu) |
| `R` | Restart the current game mode |
| `F11` | Toggle fullscreen mode |

## Gameplay

1. Launch the application and select **Uj jatek** (local two-player mode) or **AiChess** (play against the computer).
2. In AI mode, choose a difficulty level: **Konnyu** (Easy), **Normal**, or **Eros** (Hard).
3. Click a piece to highlight all legal destination squares.
4. Click a highlighted square to make the move.
5. Press `ESC` to return to the menu; choose **Folytatas** (Continue) to resume the current game.
6. The game ends automatically on checkmate (`MATT!`) or stalemate (`PATT!`).

## Project Structure

Generated binaries (`ChessGL.exe`, `*.o`), local build scripts, workspace files, and private study docs are excluded via `.gitignore`.

```text
ChessGL/
├── .gitignore
├── LICENSE
├── README.md
├── include/
│   ├── glad/
│   │   └── glad.h
│   ├── GLFW/
│   │   ├── glfw3.h
│   │   └── glfw3native.h
│   ├── KHR/
│   │   └── khrplatform.h
│   └── stb_image.h
├── lib/
│   ├── libglfw3.a
│   └── libglfw3dll.a
├── resources/
│   ├── config.cfg
│   ├── babuk.png
│   ├── babuk.svg
│   ├── creator.png
│   ├── icon.png
│   ├── ikon.rc
│   └── sakk.ico
├── screenshots/
│   ├── logo.png
│   ├── mainmenu.png
│   └── sakk.png
├── shaders/
│   ├── fragment.glsl
│   └── vertex.glsl
└── src/
    ├── main.c
    ├── tabla.h / tabla.c
    ├── ai.h / ai.c
    ├── rajz.h / rajz.c
    ├── babu.h / babu.c
    ├── config.h / config.c
    ├── menu.h / menu.c
    ├── jatek_rajz.h / jatek_rajz.c
    ├── glad.c
    └── stb_impl.c
```

## Implementation Details

- All project source files compile cleanly under strict `gcc -std=c11 -pedantic-errors -Wall -Wextra` with inline ISO/IEC 9899:2011 (N1570) section references.
- All colors, UI dimensions, asset paths, and AI piece weights are loaded at runtime from `resources/config.cfg`.
- Rendering uses a 2D sprite sheet and custom GLSL 3.30 vertex/fragment shaders (including a circular alpha mask for the profile photo).
- The computer opponent uses Minimax with alpha-beta pruning and full chess move semantics (including castling, *en passant*, promotion, checkmate, and stalemate detection).

## Author and Course

- **Author:** Aros Damján
- **Course:** 3D Modeling and Game Development
- **Instructor:** Dr. Péter Mileff

## Repository

- GitHub: [arosdami/ChessGL](https://github.com/arosdami/ChessGL)
- XERJ Reference Corpus: [arosdami](https://hub.xerj.org/contributors/arosdami)

## License

This project is distributed under the terms of the [MIT License](LICENSE).
