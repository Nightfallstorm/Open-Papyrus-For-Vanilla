# Math

### Floor

`int Floor(float afValue) global native`.

What it does: Rounds a decimal number down to the nearest whole number (toward negative infinity), and returns it as an Int.

Tied to framerate? **No.** It finishes inside the call and does not wait for, or queue anything on, a frame.

Tied to game loop? **No.** It reads and writes no game state

Requires single-threaded execution? **No.** Only pure local registers are accessed, no outside global data
