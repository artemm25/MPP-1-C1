# Диаграмма классов C1

Версия: 0.7-draft. Это предлагаемая модель, а не описание уже реализованных классов.

```mermaid
classDiagram
    class Application {
        +run(istream input, ostream output) int
    }
    class Parser {
        +parse(string line) ParseResult
    }
    class ParsedNumber {
        +int value
        +bool outOfIntRange
    }
    class ParseResult {
        +variant~ParsedNumber, ErrorCode~ data
    }
    class Validator {
        -int MIN_TEMP = -40
        -int MAX_TEMP = 85
        +validate(ParsedNumber number) Result
    }
    class Result {
        +variant~int, ErrorCode~ data
    }
    class ErrorCode {
        <<enumeration>>
        EMPTY
        FORMAT
        COMMAND
        NUMBER
        RANGE
    }
    class ResultWriter {
        +write(ostream output, Result result) void
        +writeTotal(ostream output, size_t count) void
    }
    Application --> Parser : вызывает
    Application --> Validator : вызывает
    Application --> ResultWriter : вызывает
    Parser ..> ParseResult : возвращает
    ParseResult ..> ParsedNumber : успех
    ParseResult ..> ErrorCode : отказ
    Validator ..> ParsedNumber : принимает
    Validator ..> Result : возвращает
    Result ..> ErrorCode : отказ
    ResultWriter ..> Result : принимает
```

В C++ ссылки на потоки передаются как `std::istream&` и `std::ostream&`; строка разбора — `std::string_view`. `ParsedNumber.value` используется только при `outOfIntRange == false`. В `Result` хранится либо число, либо один код ошибки, поэтому невозможно одновременно сообщить успех и отказ.

## Владельцы модулей (предлагаемое распределение)

| Модуль | Владелец по роли | Обязанность |
|---|---|---|
| Application, границы системы | Координатор / аналитик | Вход, выход, счётчик, бэклог |
| Validator, Result | Разработчик 1 / автор модели | Правило диапазона, архитектура |
| Parser, ResultWriter, интерфейсы | Разработчик 2 / интегратор | Согласование типов и диаграмма |
| Контракты и проверка | QA / документатор (совмещает координатор при трёх участниках) | Прогнозы, трассировка, протокол |

Имена владельцев и смену ролей относительно предыдущего этапа необходимо утвердить командой. Владение означает ответственность за согласование изменений, а не запрет другим участникам работать с модулем.
