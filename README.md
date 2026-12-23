# Игра - Лабиринт

Разработка/порт игры «Лабиринт» для macOS 12.7.6 (Intel x86_64).

## Стек

- C++20
- CMake >= 3.20
- SDL3 (Homebrew)

## Сборка

Команды для сборки из терминала:

    mkdir -p build && cd build
    cmake -DCMAKE_BUILD_TYPE=Release ..
    cmake --build .
    ./lab

## Лицензия

© Nordic Division · CC BY-NC-SA 4.0 · Non-commercial

## Versioning & Git policy

- Version scheme: `0.N.M` until ready for `1.0.0`.
  - `0.10.0`, `0.11.0`, ..., `0.99.0` — feature releases.
  - `0.N.1`, `0.N.2`, ... — patch-fixes.
  - `1.0.0` — ready game.
- **Every release is committed and tagged**:
  `git add -A && git commit -m "vX.Y.Z: ..." && git tag vX.Y.Z && git push --follow-tags`.
- Tags are used to locate regressions (`git checkout vX.Y.Z`, `git bisect`).
- Local player data is not tracked: `saves/`, `top10.txt`, `*.SAV`.
