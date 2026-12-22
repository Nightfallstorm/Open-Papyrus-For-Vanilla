# Math

### abs

`float abs(float afValue) global native`.

What it does: Returns the number without its sign.

Tied to framerate? **No.** It finishes inside the call and does not wait for, or queue anything on, a frame.

Tied to game loop? **No.** It reads and writes no game state

Requires single-threaded execution? **No.** Only registers and constants are read, nothing outside is written

### acos

`float acos(float afValue) global native`.

What it does: Returns the arccosine of a number, in degrees. Below -1 or above 1 it logs an error and returns 0.

Tied to framerate? **No.** It finishes inside the call and does not wait for, or queue anything on, a frame.

Tied to game loop? **Yes.** Only when the number is below -1 or above 1: it then writes an error with the script's stack to the Papyrus log, and building that text reads the form the script is attached to. In every other case it reads and writes no game state

Requires single-threaded execution? **Unknown.** The normal path is safe: only registers, the stack and `acosf` of the C runtime, which keeps its state per thread. The error path takes locks for the stack list, the error counts and the file writes, but it reads the form after the first lock is released, and it creates the log file on the first message without a lock. It is not worked out if that is safe from several threads

Candidate for a faster replacement: only the error message touches anything outside the call.

### asin

`float asin(float afValue) global native`.

What it does: Returns the arcsine of a number, in degrees. Below -1 or above 1 it logs an error and returns 0.

Tied to framerate? **No.** It finishes inside the call and does not wait for, or queue anything on, a frame.

Tied to game loop? **Yes.** Only when the number is below -1 or above 1: it then writes an error with the script's stack to the Papyrus log, and building that text reads the form the script is attached to. In every other case it reads and writes no game state

Requires single-threaded execution? **Unknown.** The normal path is safe: only registers, the stack and `asinf` of the C runtime, which keeps its state per thread. The error path takes locks for the stack list, the error counts and the file writes, but it reads the form after the first lock is released, and it creates the log file on the first message without a lock. It is not worked out if that is safe from several threads

Candidate for a faster replacement: only the error message touches anything outside the call.

### atan

`float atan(float afValue) global native`.

What it does: Returns the arctangent of a number, in degrees. Every number is accepted, and there is no error message.

Tied to framerate? **No.** It finishes inside the call and does not wait for, or queue anything on, a frame.

Tied to game loop? **No.** It reads and writes no game state

Requires single-threaded execution? **No.** Only registers, the stack and constants are used, and `atanf` of the C runtime, which writes no shared data and takes no lock

### Ceiling

`int Ceiling(float afValue) global native`.

What it does: Rounds a decimal number up to the nearest whole number (toward positive infinity), and returns it as an Int.

Tied to framerate? **No.** It finishes inside the call and does not wait for, or queue anything on, a frame.

Tied to game loop? **No.** It reads and writes no game state

Requires single-threaded execution? **No.** Only registers and constants are read, nothing outside is written

### cos

`float cos(float afValue) global native`.

What it does: Returns the cosine of an angle given in degrees. From about 15,069 degrees up, in either direction, it logs an error and returns 0.

Tied to framerate? **No.** It finishes inside the call and does not wait for, or queue anything on, a frame.

Tied to game loop? **Yes.** Only when the angle is about 15,069 degrees (263 radians) or more, in either direction: it then writes an error with the script's stack to the Papyrus log, and building that text reads the form the script is attached to. In every other case it reads and writes no game state

Requires single-threaded execution? **Unknown.** The normal path is safe: only registers, the stack and `cosf` of the C runtime, which keeps its state per thread. The error path takes locks for the stack list, the error counts and the file writes, but it reads the form after the first lock is released, and it creates the log file on the first message without a lock. It is not worked out if that is safe from several threads

Candidate for a faster replacement: only the error message touches anything outside the call.

### DegreesToRadians

`float DegreesToRadians(float afDegrees) global native`.

What it does: Converts degrees to radians, by multiplying with a constant.

Tied to framerate? **No.** It finishes inside the call and does not wait for, or queue anything on, a frame.

Tied to game loop? **No.** It reads and writes no game state

Requires single-threaded execution? **No.** Only registers and constants are read, nothing outside is written

### Floor

`int Floor(float afValue) global native`.

What it does: Rounds a decimal number down to the nearest whole number (toward negative infinity), and returns it as an Int.

Tied to framerate? **No.** It finishes inside the call and does not wait for, or queue anything on, a frame.

Tied to game loop? **No.** It reads and writes no game state

Requires single-threaded execution? **No.** Only pure local registers are accessed, no outside global data

### pow

`float pow(float x, float y) global native`.

What it does: Returns x raised to the power of y. When x is closer to 0 than 0.0001 and y is negative, it logs an error and returns 0.

Tied to framerate? **No.** It finishes inside the call and does not wait for, or queue anything on, a frame.

Tied to game loop? **Yes.** Only when x is closer to 0 than 0.0001 and y is negative: it then writes an error with the script's stack to the Papyrus log, and building that text reads the form the script is attached to. In every other case it reads and writes no game state

Requires single-threaded execution? **Unknown.** The normal path is safe: only registers, the stack and `powf` of the C runtime, which keeps its state per thread. The error path takes locks for the stack list, the error counts and the file writes, but it reads the form after the first lock is released, and it creates the log file on the first message without a lock. It is not worked out if that is safe from several threads

Candidate for a faster replacement: only the error message touches anything outside the call.

### RadiansToDegrees

`float RadiansToDegrees(float afRadians) global native`.

What it does: Converts radians to degrees, by multiplying with a constant.

Tied to framerate? **No.** It finishes inside the call and does not wait for, or queue anything on, a frame.

Tied to game loop? **No.** It reads and writes no game state

Requires single-threaded execution? **No.** Only registers and constants are read, nothing outside is written

### sin

`float sin(float afValue) global native`.

What it does: Returns the sine of an angle given in degrees. From about 15,069 degrees up, in either direction, it logs an error (the text says `cos`) and returns 0.

Tied to framerate? **No.** It finishes inside the call and does not wait for, or queue anything on, a frame.

Tied to game loop? **Yes.** Only when the angle is about 15,069 degrees (263 radians) or more, in either direction: it then writes an error with the script's stack to the Papyrus log, and building that text reads the form the script is attached to. In every other case it reads and writes no game state

Requires single-threaded execution? **Unknown.** The normal path is safe: only registers, the stack and `sinf` of the C runtime, which keeps its state per thread. The error path takes locks for the stack list, the error counts and the file writes, but it reads the form after the first lock is released, and it creates the log file on the first message without a lock. It is not worked out if that is safe from several threads

Candidate for a faster replacement: only the error message touches anything outside the call.

### sqrt

`float sqrt(float afValue) global native`.

What it does: Returns the square root of a number. A negative number gives NaN, with no error message.

Tied to framerate? **No.** It finishes inside the call and does not wait for, or queue anything on, a frame.

Tied to game loop? **No.** It reads and writes no game state

Requires single-threaded execution? **No.** Only registers and constants are read, nothing outside is written

### tan

`float tan(float afValue) global native`.

What it does: Returns the tangent of an angle given in degrees. From about 15,069 degrees up, in either direction, it logs an error (the text says `cos`) and returns 0.

Tied to framerate? **No.** It finishes inside the call and does not wait for, or queue anything on, a frame.

Tied to game loop? **Yes.** Only when the angle is about 15,069 degrees (263 radians) or more, in either direction: it then writes an error with the script's stack to the Papyrus log, and building that text reads the form the script is attached to. In every other case it reads and writes no game state

Requires single-threaded execution? **Unknown.** The normal path is safe: only registers, the stack and `tanf` of the C runtime, which keeps its state per thread. The error path takes locks for the stack list, the error counts and the file writes, but it reads the form after the first lock is released, and it creates the log file on the first message without a lock. It is not worked out if that is safe from several threads

Candidate for a faster replacement: only the error message touches anything outside the call.
