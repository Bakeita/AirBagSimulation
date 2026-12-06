# Airbag System QoS Simulation

A Python-based simulation of an automotive airbag control system
evaluated against Quality of Service (QoS) criteria described in
*Real-time Systems' Quality of Service* by Gumzej and Halang.

The program simulates crash events, processes sensor signals, injects
selected faults, evaluates timing and operating constraints, and
produces a QoS certification-style report.

> **Disclaimer:** This is an educational software simulation. It is not
> a real airbag controller, a validated automotive safety system, or
> suitable for use in a vehicle. The timing, sensor behavior, fault
> rates, and reliability figures are simulated and must not be
> interpreted as real-world measurements or safety certification.

## Features

The simulation models the following criteria:

  -----------------------------------------------------------------------
  Criterion               Description             What the program
                                                  evaluates
  ----------------------- ----------------------- -----------------------
  **X0 -- Timeliness**    The system must respond Deployment timing and
                          within its allowed time missed deadlines
                          window.                 

  **X1 -- Functional      The system should make  False positives and
  correctness**           the correct deployment  false negatives
                          decision.               

  **X2 -- Permanent       The system should       Degraded-mode state
  readiness**             remain operational.     

  **X3 -- Physical        The system must operate Temperature and voltage
  constraints**           within environmental    
                          and electrical limits.  

  **G2 -- Reliability**   Reliability is          MTBF estimate
                          estimated from          
                          operation outcomes.     

  **G3 -- Safety**        The system should move  Safe shutdown and
                          toward a safe condition degraded mode
                          when faults occur.      

  **Q0.2 -- Response      Response latency should Minimum, maximum, and
  time**                  remain within the       mean response time
                          target range.           

  **Q0.3 -- Error         Sensor faults should be Simulated
  detection time**        detected quickly.       fault-detection latency

  **Q1 -- Noise           The controller should   Signal-to-noise ratio
  suppression**           tolerate noisy sensor   (SNR)
                          signals.                

  **Q2 -- Capacity        Processing capacity     Simulated CPU
  reserves**              should remain           utilization and
                          available.              capacity margin
  -----------------------------------------------------------------------

Other implemented elements include:

-   Crash-event data structures containing severity, duration, vehicle
    speed, impact angle, and noise level.
-   Sensor fault injection: `stuck_at_zero`, `stuck_at_max`,
    `random_noise`, and `no_signal`.
-   A safety shell with state and timing checks.
-   Multiple test modes for changing the simulated failure
    probabilities.
-   A test suite that generates normal and edge-case crash scenarios.
-   A final report containing criterion statuses, violation counts,
    response-time metrics, SNR, CPU margin, and an MTBF estimate.

## Requirements

-   Python 3.9 or later
-   NumPy

Install the dependency:

``` bash
python -m pip install numpy
```

All other imported modules are part of Python's standard library.

## Run the simulation

Clone the repository:

``` bash
git clone https://github.com/<your-username>/<your-repository>.git
cd <your-repository>
```

Run the script:

``` bash
python airbag_simulation.py
```

The script's entry point runs **200 test scenarios** by default:

``` python
if __name__ == "__main__":
    results = run_qos_simulation(num_tests=200)
```

You can change `num_tests` to run a different number of scenarios.

## Project structure

``` text
.
├── airbag_simulation.py   # Airbag controller, crash simulator, QoS metrics and test runner
└── README.md
```

## Main components

### `CrashEvent`

Represents one simulated crash scenario. It stores crash severity, event
duration, vehicle speed, impact angle, and sensor noise level.

### `SensorFaultInjector`

Injects temporary sensor faults and corrupts the signal supplied to the
controller. Faults are cleared after the requested duration.

### `QoSMetrics`

Stores the measurements and violation counters collected during the
simulation. Its `mtbf_estimate()` method calculates an MTBF estimate
from the ratio of successful operations to total operations.

### `AirbagController`

Implements the simulated deployment decision logic and QoS checks. Its
main method is:

``` python
process_crash_signal(
    acceleration_g,
    crash_event,
    temperature_c=25.0,
    voltage_v=12.0
)
```

Possible decisions are:

-   `FIRE` -- initiate simulated airbag deployment.
-   `NO_FIRE` -- do not deploy.
-   `SAFE_SHUTDOWN` -- enter a safe shutdown outcome when a check fails.
-   `DEGRADED_MODE` -- defined as an outcome in the decision enum; the
    current processing flow primarily records degraded state and returns
    other decisions.

The controller can also produce a QoS report through
`get_qos_certification_report()`.

### `CrashSimulator`

Runs individual crash tests or a batch QoS test suite.
`run_qos_test_suite()` generates scenarios and returns the final report
and test summary.

## Configuration

The controller can be initialized with a safety-shell setting and a test
mode:

``` python
controller = AirbagController(
    enable_safety_shell=True,
    test_mode="high_reliability"
)
```

Available test modes in the current implementation:

  -----------------------------------------------------------------------------
  Mode                            Failure          Edge-case            Success
                              probability        probability  probability field
  -------------------- ------------------ ------------------ ------------------
  `high_reliability`                   5%                 5%                90%

  `optimistic`                        10%                10%                80%

  `balanced`                          30%                20%                50%

  `strict` (fallback                  45%                20%                35%
  mode)                                                      
  -----------------------------------------------------------------------------

The probabilities are simulation settings, not measured failure rates.
In the current code, `failure_probability` is used for injected
functional decision errors. The `edge_case_probability` and
`success_probability` values are stored, but do not directly control the
test-suite edge-case generation or the final pass rate.

## Output

When the script runs, it prints:

1.  The number of simulated test scenarios.
2.  The test-suite pass/fail and edge-case rates.
3.  Counts of QoS violations.
4.  The final QoS criterion report.
5.  A final `ACCEPT` or `REJECT` verdict based on the exclusive criteria
    X0--X3.

The returned report is a Python dictionary and includes fields such as:

-   `overall_status`
-   `test_summary`
-   `pass_rate` and `fail_rate`
-   `G2_Reliability_MTBF_hours`
-   `Q0.2_min_response_ms`, `Q0.2_max_response_ms`, and
    `Q0.2_mean_response_ms`
-   `Q1_SNR_dB`
-   `Q2_CPU_capacity_margin_pct` (reported as `Q2_capacity_margin_pct`)

## Important implementation notes

-   The simulation uses random values to generate crash scenarios,
    response times, CPU processing measurements, and selected faults.
    Results can vary between runs.
-   The response-time and CPU measurements are simulated values; they
    are not measurements of actual real-time execution on the host
    computer.
-   The certification report is an illustrative implementation of the
    selected criteria, not a formal certification process.
-   The test-suite pass/fail count is based on the controller's
    cumulative report after each scenario. It should not be interpreted
    as an independent per-scenario classification.
-   The current implementation defines `DEGRADED_MODE` in
    `DeploymentDecision`, but does not return that enum value from the
    main crash-processing path.
-   Some report fields use fallback or capped values when no
    measurements exist. Review the implementation before using the
    report for quantitative research conclusions.

## Possible future improvements

-   Add deterministic random seeds so test runs can be reproduced.
-   Separate per-scenario results from cumulative controller metrics.
-   Calculate the mean response time from all recorded response-time
    samples.
-   Add unit tests for each QoS criterion and each fault type.
-   Validate thresholds and formulas against the exact reference
    material.
-   Export test results to CSV or JSON for analysis.
-   Clearly distinguish simulated execution-time estimates from measured
    execution times.

## Reference

Gumzej, R., & Halang, W. A., *Real-time Systems' Quality of Service*.

The script comments associate the QoS criteria and thresholds with this
reference. Consult the original publication to verify the exact
definitions and threshold values.

## License

No license is specified in the source file. Add a license before
distributing or reusing this project publicly.
