# C1. Эмулятор температуры

Первый каркас программы workshop на C++17. Он читает строки до конца ввода и выводит каждую с префиксом `RAW`. Файл из пяти строк даёт итог `LINES=5`.

```sh
cmake -S . -B build
cmake --build build
./build/workshop < data/C1.txt
(cd build && ctest --output-on-failure)
```

## Материалы команды ПИЖ-б-о-26-2

- [ЛР №1. Постановка задачи](docs/lab01_report.md)
- [ЛР №2. Требования](docs/lab02_report.md)
- [ЛР №3. Сборка и проверка](https://github.com/artemm25/MPP-1-C1/blob/feature/input-prefix/docs/lab03_report.md)
- [ЛР №4. Индивидуальные подзадачи ](docs/lab04_report.md)
- [ЛР №5. Анализ процесса](docs/lab05_report.md)
- [ЛР №6. Техническое задание](docs/lab06_report.md)
- [ЛР №7. Проектирование архитектуры (часть 1)](docs/lab07_report.md)
- [ЛР №8. Проектирование архитектуры (часть 2). WBS и риски](docs/lab08_report.md)
- [ЛР №9. Итоговый отчёт по 1 семестру](docs/lab09_report.md)
