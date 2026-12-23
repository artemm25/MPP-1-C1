# Эмулятор температуры C1

Один проект для лабораторных работ №1–3 по C++17. Участники команды — Ярослав Сафонов, Артем Мирзаханян и Кирилл Дрищев.

| Работа | Отчёт | Материалы |
|---|---|---|
| №1 | [Команда и постановка задачи](docs/lab01_report.md) | [Паспорт](docs/passport.md), [договор](docs/team.md), [истории](docs/stories.md) |
| №2 | [Сбор и анализ требований](docs/lab02_report.md) | [Требования](docs/requirements.md), [Use Case](docs/use_case/README.md), [матрица](docs/trace.md) |
| №3 | [Среда разработки и Git](docs/lab03_report.md) | [Каркас](main.cpp), [конфигурация](CMakeLists.txt), [запрос на слияние](docs/mr.md) |

## Что делает workshop

Программа читает стандартный ввод до EOF и печатает `INPUT`, один пробел и содержимое каждой прочитанной строки. В конце выводит `LINES=N`. Пустая строка учитывается. Пустой файл даёт `LINES=0`. Входной файл [data/C1.txt](data/C1.txt) содержит пять записей. Проверка температуры по R-01–R-06 запланирована после ЛР №3. Поэтому в текущем выводе сохраняются и `TEMP;86`, и `TEMP;abc`.

## Сборка и запуск

Нужны CMake 3.16 или новее, компилятор с поддержкой C++17 и инструмент сборки выбранного генератора CMake. В тестах используется CTest из комплекта CMake. Начните в каталоге, содержащем `CMakeLists.txt`.

### Linux, Bash и одноконфигурационный генератор

```sh
g++ --version
cmake --version
cmake -S . -B build
cmake --build build
./build/workshop < data/C1.txt
(cd build && ctest --output-on-failure)
```

### Windows, командная строка cmd.exe и Visual Studio

```bat
cmake --version
cmake -S . -B build
cmake --build build --config Debug
build\Debug\workshop.exe < data\C1.txt
cd build
ctest -C Debug --output-on-failure
cd ..
```

Если выбран одноконфигурационный генератор для Windows, программа обычно лежит в `build\workshop.exe`. В PowerShell для перенаправления ввода можно вызвать `cmd /c "build\Debug\workshop.exe < data\C1.txt"`.

## Контрольный вывод ветки feature/input-prefix

```text
INPUT TEMP;24
INPUT TEMP;85
INPUT TEMP;86
INPUT TEMP;-40
INPUT TEMP;abc
LINES=5
```

Если виден `RAW`, проверьте текущую ветку и путь к исполняемому файлу, затем повторите сборку. При переходе между ревизиями удобнее использовать разные каталоги сборки. Запускать `main.cpp` напрямую не нужно.

## История и проверка

| Метка в локальном архиве | Результат |
|---|---|
| `lab01-v0.1` | Паспорт, договор, четыре истории и отчёт №1 |
| `lab02-v0.2` | Требования, диаграмма, матрица и отчёт №2 |
| `lab03-v0.3.0` | Начальный каркас с префиксом `RAW` |
| `lab03-v0.3.1` | Пересобранный каркас с префиксом `INPUT` |
| `lab03-report` | Комплект отчётов, протоколы и инструкция для проверяющего |

Ветки `main` и `develop` содержат исходный вариант RAW. Изменения INPUT переданы через [PR №1](https://github.com/artemm25/MPP-1-C1/pull/1). [Инструкция для проверки](docs/mr.md).

Фактические результаты сохранены в [журнале RAW](docs/evidence/build-raw.log), [журнале INPUT](docs/evidence/build-input.log) и [журнале чистой сборки](docs/evidence/build-clean.log). [Сравнение](docs/evidence/prefix.diff) показывает пять замен и неизменный итог. Испытана среда Linux. Команды для Visual Studio приведены для повторения на Windows.
