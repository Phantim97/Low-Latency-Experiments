# Low-Latency-Experiments
Low Latency programming practice

## Tests

```sh
cmake -S tests -B build-tests
cmake --build build-tests
ctest --test-dir build-tests --output-on-failure
```
