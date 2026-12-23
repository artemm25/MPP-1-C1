# B-03. Заменить RAW на INPUT в выводе workshop

**Ветка-источник** — `feature/input-prefix`. **Назначение** — `develop`. **Основа** — `7c52d74`. **Изменение кода** — `92abc8d`. **Предлагаемый проверяющий** — Ярослав Сафонов.

Открыт [PR №1](https://github.com/artemm25/MPP-1-C1/pull/1). Ждём независимой проверки.

## Что изменено

Префикс каждой считанной строки изменён с `RAW` на `INPUT`. Для тестов обновлено ожидание. Счётчик, порядок записей и содержимое входных строк сохранены. Новые правила проверки температуры не вводились.

## Как повторить проверку независимо

Выполните команды в Bash в новой папке.

```sh
git clone -b feature/input-prefix https://github.com/artemm25/MPP-1-C1.git review-cpp
cd review-cpp
git branch -a
git log --oneline --decorate --all --graph
git diff origin/develop...HEAD -- main.cpp CMakeLists.txt
cmake -S . -B build
cmake --build build
./build/workshop < data/C1.txt
(cd build && ctest --output-on-failure)
git status --short
```

Ожидаются пять строк с `INPUT`, затем `LINES=5`, пять пройденных проверок и пустой вывод `git status --short`. Для Windows используйте соответствующий раздел [README](../README.md).

### Сравнение с исходной версией без изменения рабочей папки

```sh
git worktree add --detach ../review-raw 7c52d74
cmake -S ../review-raw -B ../review-raw/build
cmake --build ../review-raw/build
../review-raw/build/workshop < data/C1.txt
```

В старом выводе у каждой записи префикс `RAW`. Последняя строка в обеих версиях одинакова. [Фактическое сравнение](evidence/prefix.diff) получено на Linux.

## Протокол коллеги

Заполняется проверяющим после воспроизведения. Автоматический прогон в чистом каталоге приложен [отдельно](evidence/build-clean.log).

| Поле | Запись проверяющего |
|---|---|
| Имя, дата, ОС | |
| Проверенная ревизия (`git rev-parse --short HEAD`) | |
| Фактический вывод, число пройденных тестов | |
| Замечание или подтверждение результата | |
| Решение о слиянии | |
| Ссылка на MR и комментарий в общем репозитории | |

