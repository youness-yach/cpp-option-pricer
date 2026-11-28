# C++ option pricer: European and perpetual American options

An object-oriented option pricer in C++20. It prices European options under the generalised Black-Scholes model and perpetual American options in closed form, computes delta and gamma exactly and by finite differences, checks put-call parity both ways, and prices whole grids of options through mesh arrays and a matrix pricer. A single test program checks every result against reference values and prints `PASS` or `FAIL`. The current build passes all 58 checks.

This is my submission for **Level 9, Groups A and B** of the **QuantNet / Baruch C++ certificate** (Introductory Computational Finance). It was written in Visual Studio on Windows.

## What it computes

**European options (Group A).** Generalised Black-Scholes with a cost-of-carry term `b`, which covers several underlyings with one formula:

| Underlying | Cost of carry `b` |
|---|---|
| Stock (no dividend) | `b = r` |
| Index with dividend yield `q` | `b = r − q` |
| Future (Black-76) | `b = 0` |
| Currency with foreign rate `R` | `b = r − R` |

```
d1 = [ln(S/K) + (b + σ²/2)T] / (σ√T)        d2 = d1 − σ√T
C  = S·e^((b−r)T)·N(d1) − K·e^(−rT)·N(d2)
P  = K·e^(−rT)·N(−d2) − S·e^((b−r)T)·N(−d1)
```

- **Exact Greeks:** call delta `e^((b−r)T)·N(d1)`, put delta `e^((b−r)T)·(N(d1) − 1)`, gamma `n(d1)·e^((b−r)T) / (S·σ√T)`.
- **Put-call parity,** `C − P = S·e^((b−r)T) − K·e^(−rT)`, used both ways: to rebuild a put from a call (and the reverse), and to check that a given (call, put) pair is consistent within a relative tolerance.
- **Finite-difference Greeks,** for any option that can price itself:
  `Δ ≈ [V(S+h) − V(S−h)] / 2h` and `Γ ≈ [V(S+h) − 2V(S) + V(S−h)] / h²`.

**Perpetual American options (Group B).** Closed-form prices with no expiry:

```
y1 = 1/2 − b/σ² + √((b/σ² − 1/2)² + 2r/σ²)      C = K/(y1 − 1) · [((y1 − 1)/y1)·(S/K)]^y1
y2 = 1/2 − b/σ² − √((b/σ² − 1/2)² + 2r/σ²)      P = K/(1 − y2) · [((y2 − 1)/y2)·(S/K)]^y2
```

Beyond the exercise boundary `S* = y/(y − 1)·K` the price is the intrinsic value (`S − K` for the call, `K − S` for the put). I added this branch after the raw formula blew up for spots past the boundary.

**Grids of options.** `MeshArray(start, end, h)` builds evenly spaced vectors (spot, volatility, expiry, strike, finite-difference step). A matrix pricer takes one option per row (`T, K, σ, r, b, S` for European, `K, σ, r, b, S` for American) and returns call and put prices, or a delta or gamma matrix. A templated `SweepParam` varies one parameter around a base row.

## Results

All figures below come from the test program (`Main.cpp`), printed to 6 decimals. The tolerance against the reference values is `1e-4`; the reference values are given to about 5 decimals.

**European prices (Group A, part a)**

| Batch | T | K | σ | r | S | Call (computed / expected) | Put (computed / expected) |
|---|---|---|---|---|---|---|---|
| 1 | 0.25 | 65 | 0.30 | 0.08 | 60 | 2.133368 / 2.13337 | 5.846282 / 5.84628 |
| 2 | 1.0 | 100 | 0.20 | 0.00 | 100 | 7.965567 / 7.96557 | 7.965567 / 7.96557 |
| 3 | 1.0 | 10 | 0.50 | 0.12 | 5 | 0.204058 / 0.204058 | 4.073262 / 4.07326 |
| 4 | 30.0 | 100 | 0.30 | 0.08 | 100 | 92.175704 / 92.1757 | 1.247499 / 1.2475 |

**Put-call parity (part b).** For every batch, the put rebuilt from the given call and the call rebuilt from the given put match the references. The computed pairs satisfy parity, and a call off by 0.01 is correctly rejected. Parity also holds for a future (`b = 0`), an index (`b = r − q`) and a currency (`b = r − R`).

**Prices over a mesh of S (part c).** For a futures option (T = 10, K = 30, σ = 0.28, r = 0.10, b = 0) with S from 10 to 50 in steps of 1, the call rises from 0.272230 to 9.454928 and the put falls from 7.629818 to 2.097339. Both are monotone, and parity holds at every mesh point. At S = 30 the call and put are equal (3.774784): for a futures option parity reads `C − P = e^(−rT)(S − K)`, which is zero at the strike.

**Matrix pricer and sweeps (part d).** The four batches priced as a parameter matrix give the same eight prices. Sweeps around Batch 1:
- **Volatility 0.1 to 0.5:** the call goes from 0.173097 to 4.472438 and the put from 3.886010 to 8.185352.
- **Expiry 1 to 5 years:** the call rises from 7.152995 to 23.264961, while the put stays between 6.84 and 7.56.
- **Strike 60 to 70:** the call falls from 4.177105 to 0.974980 and the put rises from 2.989025 to 9.588887.

**Greeks (parts a to d)**
- **Exact delta and gamma.** On a futures option (T = 0.5, K = 100, σ = 0.36, r = 0.1, S = 105, b = 0), call delta is 0.594629 (reference 0.5946) and put delta −0.356601 (reference −0.3566); gamma is 0.013494.
- **Delta over a mesh of S from 10 to 50.** This range is far below the strike of 100, so the call delta is close to 0 and the put delta close to −0.951. The "Verification" column prints |Δcall| + |Δput|. It equals `e^((b−r)T) = e^(−0.05) = 0.951229` here, not 1, because a futures option has `b = 0 ≠ r`.
- **Gamma matrix for the four batches:** 0.042043, 0.019848, 0.106789 and 0.000180. Call and put gamma are equal by construction.
- **Finite differences against exact values.** With `h = 0.05`, the approximations match the exact delta and gamma to 6 decimals (0.594629, −0.356601, 0.013494). As `h` grows to 1.0 the error grows smoothly: call delta 0.594580, put delta −0.356649, gamma 0.013493.

**Perpetual American options (Group B)**
- **Test case** (K = 100, σ = 0.1, r = 0.1, b = 0.02, S = 110): call 18.503500 (reference 18.5035), put 3.031060 (reference 3.03106).
- **Over S from 10 to 50:** the call rises from 0.008262 to 1.464480. The put equals its intrinsic value `K − S` (90 down to 50), because every one of these spots is inside the put's early-exercise region.
- **Volatility sweep from 0.1 to 0.5:** the call goes from 18.503500 to 48.992927 and the put from 3.031060 to 33.930769.

**Input validation.** These invalid inputs are all rejected with a clear message:
- a non-positive strike, volatility or spot, and a non-finite rate or cost of carry;
- a non-positive expiry for European options;
- a matrix row with the wrong number of parameters;
- a gamma at spot 0, and an American price at spot −1.

## Design

```
ApproxGreek                 abstract: pure virtual CallPrice / PutPrice,
   │                        Price(U, type), DeltaFiniteDif, GammaFiniteDif
   ▼
Option (OptionBaseClass)    shared private data K, σ, r, b, S, type;
   │                        SetCommon, ValidateCommon, getters, toggle()
   ├──► EuropeanOption      adds T, d1/d2, exact prices, delta, gamma, parity
   └──► AmericanOption      perpetual prices (no T)
```

- **Shared contract through polymorphism.** `ApproxGreek` declares the pricing functions as pure virtual and implements the finite-difference Greeks on top of them. Any option that knows how to price itself gets numerical Greeks for free, resolved at run time.
- **One base class for the shared data.** `Option` holds the parameters both option types share, as private members with read-only getters. The derived classes add only what is specific to them: expiry, d1 and d2, exact Greeks and parity for European options.
- **Rule of zero in the derived classes.** The base class uses defaulted copy constructor, assignment and virtual destructor; the derived classes declare none.
- **Overloaded `init`.** European options take 5 arguments (`b = r`), 6 (explicit `b`), or an `AssetType` plus an optional dividend yield or foreign rate. American options take the same minus `T`. `OptParams` names each test parameter so values cannot be mixed up.
- **Enums instead of strings.** `OptionType`, `AssetType`, `Greek` and the column enums `Params` / `AmParams` are `enum class`. An invalid option type becomes a compile error. Strings like `"C"` and `"P"` had caused a bug earlier.
- **Templates for sweeps.** `SweepParam<ParamEnum>` and `PrintSweep<ParamEnum>` work for both option types despite their different parameter counts. Column indices are resolved at compile time.
- **Const and memory discipline:**
  - Every pricing and Greek method is `const`.
  - Parameters are passed by const reference.
  - Vectors are pre-sized with `reserve` and reused with `clear`.
  - Everything uses standard value types, with no manual `new` or `delete`.
- **Errors as exceptions, tests isolated.** Invalid inputs throw `std::invalid_argument`, and the matrix pricers rethrow with the offending row number. The checkers (`CheckValue`, `Throws`, `Report`) live in a `Test` namespace in `Tester.h`, apart from the pricing code.
- **Trade-off.** The templates live in headers, in exchange for no code duplication and no run-time cost. A new option model only needs to derive from `Option` and implement its two prices to work with the matrix pricer and the finite-difference Greeks.

## Repository structure

```
Group A&B/
├── Group A&B.slnx                 Visual Studio solution
└── Group A&B/
    ├── Group A&B.vcxproj          project file (C++20, toolset v145)
    ├── Group A&B.vcxproj.filters
    ├── Group A&B.vcxproj.user
    ├── ApproxGreek.h              abstract pricing contract, finite-difference Greeks
    ├── OptionBaseClass.h/.cpp     Option: shared data, validation, toggle
    ├── EuropeanOption.h/.cpp      generalised Black-Scholes, exact Greeks, parity
    ├── AmericanOption.h/.cpp      perpetual American call and put
    ├── AssetType.h/.cpp           asset types and cost of carry b
    ├── OptType.h                  OptionType enum (Call, Put)
    ├── OptParams.h                named parameter struct for the test batches
    ├── Mesh.h/.cpp                MeshArray
    ├── OptMatrix.h/.cpp           matrix pricers, Greek matrix, sweeps, monotonicity check
    ├── Tester.h                   Test::CheckValue, Throws, Report
    └── Main.cpp                   test program: every part of the exercise, PASS/FAIL
```

The code is published exactly as submitted. Ten header files and seven source files, about 1,750 lines in total.

## Build and run

**Requirements:** a C++20 compiler and the [Boost](https://www.boost.org/) headers. Only header-only Boost.Math is used, for the standard normal pdf and cdf, so nothing needs to be compiled or linked. I used Boost 1.92.0.

### Visual Studio (Windows), as the project was built

1. Open `Group A&B/Group A&B.slnx`. The project uses platform toolset `v145`; if your Visual Studio has an older toolset, accept the retarget prompt.
2. Point the project at your Boost folder. **The project file contains the absolute Boost path from the machine it was built on:**
   ```
   C:\Users\HP-Miray\Downloads\boost_1_92_0\boost_1_92_0
   ```
   It appears twice, both for the **Debug | x64** configuration:
   - under *Project → Properties → VC++ Directories → Include Directories*;
   - under *C/C++ → General → Additional Include Directories*.

   Replace it with the folder on your machine that contains the `boost/` directory. The other configurations (Release, Win32) have no Boost path, so either build Debug | x64 or add the path there too.
3. Build and run (Ctrl+F5). The console prints each section and ends with `ALL CHECKS PASSED`.

### Command line (Linux or macOS)

The code is standard C++ and also builds outside Visual Studio. I rebuilt it with g++ on Linux: 58 checks passed, 0 failed, and every figure matches the output recorded on Windows.

```bash
# with Boost installed system-wide (e.g. apt install libboost-dev, or brew install boost)
cd "Group A&B/Group A&B"
g++ -std=c++20 -O2 *.cpp -o option_pricer
./option_pricer
```

If you only have the standalone Boost.Math headers (github.com/boostorg/math), add `-DBOOST_MATH_STANDALONE -I/path/to/math/include`.

## Notes and limitations

- **The perpetual American formulas compare `y1` and `y2` with exact floating-point equality** (`1.0 == y1`, `0.0 == y2`) for their degenerate cases. That only triggers on an exact hit, and no test case reaches it.
- **The delta-or-gamma matrix is chosen by a variable in `Main.cpp`** (`chosenGrk`), not at run time.
- **Finite-difference Greeks use a fixed step per call.** The table shows the error growing with `h`, but there is no automatic step selection.
- **Scope is the exercise:** European options with the exact formula and perpetual American options. Finite-expiry American options (lattice or PDE methods) and Monte Carlo are later parts of the course.
