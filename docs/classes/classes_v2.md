# Уточнённая диаграмма классов C1

Версия `0.8-draft`, 29.12.2026. Развитие [модели ЛР7](classes.md); исходная схема сохраняется для истории. Проектная модель, не готовая реализация.

```mermaid
classDiagram
    class Application {
        +run(istream input, ostream output) int
    }
    class Parser {
        +parse(string_view line) ParseResult
    }
    class Validator {
        -int MIN_TEMP = -40
        -int MAX_TEMP = 85
        +validate(ParsedNumber number) Result
    }
    class ResultWriter {
        +write(ostream output, Result result) void
        +writeTotal(ostream output, size_t count) void
    }
    class ParsedNumber {
        +int value
        +bool outOfIntRange
    }
    class ParseResult {
        +variant data
    }
    class Result {
        +variant data
    }
    class ErrorCode {
        <<enumeration>>
        EMPTY
        FORMAT
        COMMAND
        NUMBER
        RANGE
    }
    class InputStream
    class OutputStream
    Application "1" *-- "1" Parser : владеет
    Application "1" *-- "1" Validator : владеет
    Application "1" *-- "1" ResultWriter : владеет
    Application ..> InputStream : временная ссылка
    Application ..> OutputStream : временная ссылка
    Parser ..> ParseResult : возвращает
    ParseResult "1" *-- "0..1" ParsedNumber : альтернатива успеха
    ParseResult ..> ErrorCode : альтернатива отказа
    Validator ..> ParsedNumber : принимает
    Validator ..> Result : возвращает
    Result ..> ErrorCode : альтернатива отказа
    ResultWriter ..> Result : принимает
    ResultWriter ..> OutputStream : временная ссылка
```

| Связь | Кратность / время жизни | Обоснование |
|---|---|---|
| Application — Parser, Validator, ResultWriter | 1:1 с каждым, композиция | Три объекта создаются вместе с Application и уничтожаются вместе с ним; предлагаются поля по значению. |
| Application — вход/выход | По одному на вызов run; не владеет | `std::istream&`, `std::ostream&` передаются извне и существуют дольше вызова. InputStream/OutputStream на схеме обозначают эти стандартные потоки. |
| Parser — ParseResult | 1 результат на вызов, зависимость | Возврат по значению, результат живёт не дольше обработки записи. |
| ParseResult — ParsedNumber | 0..1, альтернативное владение | `std::variant<ParsedNumber, ErrorCode>`: либо число, либо ровно одна ошибка. |
| Validator — Result | 1 результат на вызов, зависимость | `std::variant<int, ErrorCode>`; ошибка разбора не направляется в Validator. |
| ResultWriter — Result | 1 на вызов write, зависимость | Использует результат без хранения; writeTotal принимает счётчик. |

Счётчик и строка — локальные переменные `run`, живут до конца вызова. `string_view` Parser не сохраняет: он заимствует строку только во время parse. `ErrorCode` — перечисление по значению, не самостоятельный объект с отдельным владельцем. При ошибке разбора Application создаёт Result с этим кодом. Наследование не требуется.

Владельцы по ролям остаются предлагаемыми: Application — координатор, Validator — разработчик 1, Parser и ResultWriter — разработчик 2, проверка контрактов — QA (совмещается координатором при трёх участниках). Имена и смена ролей требуют согласования.
