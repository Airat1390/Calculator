# CMake CLI Calculator (OOP & JSON)

Консольный калькулятор в парадигме ООП с передачей входных данных в формате JSON, логированием (Singleton на базе `spdlog`) и покрытием unit-тестами (`Google Test`).

## Зависимости

```bash
sudo apt update && sudo apt install -y cmake g++ gdb clang-format clang-tidy
```
*(Библиотеки `libmath`, `nlohmann_json`, `spdlog` и `googletest` загружаются автоматически через `CMake FetchContent`).*

## Сборка, форматирование и тесты

```bash
# Сборка проекта (в режиме Debug для отладки или стандартная)
cmake -B build -DCMAKE_BUILD_TYPE=Debug
cmake --build build -j\$(nproc)

# Запуск unit-тестов
ctest --test-dir build --output-on-failure
# или напрямую: ./build/calculator_tests

# Автоматическое форматирование кода
cmake --build build --target format
```

## Установка и запуск

```bash
# Глобальная установка в систему
sudo cmake --build build --target install

# Справка
calculator --help

# Примеры вычислений (JSON-ввод)
calculator '{"firstValue": 5, "secondValue": 2, "operation": "+"}'
calculator '{"firstValue": 5, "operation": "!"}'
calculator '{"firstValue": 10, "secondValue": 0, "operation": "/"}'
```

Результаты вычислений и ошибки дублируются в лог-файл `calculator.log`.

