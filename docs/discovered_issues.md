# Discovered Issues

This file records non-obvious failure modes found during development, how they were diagnosed, and what was done about them. It is intended as a short operational reference for future maintenance.

## `SampleFunction` construction can hang before configuration is initialized

**Symptom:** The test run appeared to stop at `ValidationTest.SampleFunctionDefaultsOutputNameFromDatasetStem`. It did not reach fixture teardown.

**How it was found:** Running `./manage.sh all` in the project container showed the last started test was the one constructing a `SampleFunction`. The application loads `config.ini` before constructing that class, while this test constructed it directly. With an uninitialized `Configuration`, both `angleStep` and `maxAngle` read as zero. `SampleFunctionBase::initializeConstants()` then loops from zero through `maxAngle` while incrementing by `angleStep`; because the increment is zero, the loop never terminates.

**Resolution:** The test now calls `Configuration::instance().setDefaultValues()` before constructing `SampleFunction`. The complete container command then passed all 36 tests.

**Maintenance note:** Any code that constructs `SampleFunction` must first load configuration or initialize its defaults. The underlying angle loop also assumes a positive `angleStep`; if configuration loading or constructor behavior changes, validate that assumption to prevent another non-terminating loop.
