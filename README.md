# Make Acceptance Scan

author: yghuang

version: Homogenous 3.0

date: 28.11.2025

## Quick Guid

1. Compile the executable with `make`;

2. Run `./scan`, and you can then find something like `output/stat.cent0.y.root`.

## Patch Note

28.11.2025 by yghuang (homo3.0):

1. Support RSL homogenous factorial cumulants version;

2. Only do accumulative rapidity scan.

08.10.2024 by yghuang (v2.0):

1. The arglist is changed: `./scan path tag cent mode scan order`, for details see the guide

2. The CBWC methods for ratios are changed, define `ALTER=1` to activate

03.10.2024 by yghuang (v1.1):

> Add differential rapidity scan (use mode code: 2)
> Add one more argument `order`

02.07.2024 by yghuang (v1.0):

> First version
