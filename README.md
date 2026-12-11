# Лабораторные работы по АиП

- [№ 1. EnvironmentTest](EnvironmentTest) — вариант 1, информация о сборке. [Задание](https://github.com/dd-thomas/aip/blob/main/EnvironmentTest/manual/environment.md)
- [№ 2. BasicUT](BasicUT) — вариант 2, конвертер температуры и модульные тесты. [Задание](https://github.com/dd-thomas/aip/blob/main/BasicUT/manual/basic_ut.md)
- [№ 3. Benchmark](Benchmark) — вариант 1, сравнение сортировок на случайных, отсортированных, обратных и почти отсортированных данных. [Задание](https://github.com/dd-thomas/aip/blob/main/Benchmark/manual/benchmark.md)

Каждый проект собирается отдельно. Нужны компилятор с поддержкой C++17 и CMake.

~~~sh
cmake -S BasicUT -B BasicUT/build
cmake --build BasicUT/build --config Debug
ctest --test-dir BasicUT/build -C Debug --output-on-failure

cmake -S Benchmark -B Benchmark/build -DCMAKE_BUILD_TYPE=Release
cmake --build Benchmark/build --config Release
ctest --test-dir Benchmark/build -C Release --output-on-failure
~~~

Для замеров запустите Benchmark из Release-сборки.
