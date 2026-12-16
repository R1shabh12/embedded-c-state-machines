# Embedded C State Machines

**A desktop simulation of a pedestrian request, with no board needed.**

The example debounces a pushbutton, remembers a request and drives a timed state machine. All timing is expressed in 10 ms ticks. For this small exercise the button is sampled once per tick; three consecutive samples are required to accept a changed input.

```mermaid
stateDiagram-v2
    [*] --> Green
    Green --> Amber: request queued and minimum green met
    Amber --> Walk: 1 second
    Walk --> AllRed: 4 seconds
    AllRed --> Green: 1 second
```

## Build and run

Use a C11 compiler (GCC on Linux, WSL or MinGW is sufficient):

```sh
gcc -std=c11 -Wall -Wextra -Werror -pedantic crossing.c -o crossing
./crossing
```

On Windows with MinGW, the executable may be `crossing.exe`; run `./crossing.exe` from the terminal. Run without defining `NDEBUG` so the built-in assertions stay enabled.

| Time in the demo | State |
| ---: | --- |
| 0 ms | Green |
| 4,020 ms | Amber |
| 5,020 ms | Walk |
| 9,020 ms | All red |
| 10,020 ms | Green |

The checks cover pulse rejection, minimum green, amber, walk and all-red durations, and a held button not triggering a second sequence. This is desktop-only educational code. It does not implement real traffic control, hardware I/O, fault handling, or safety certification.
