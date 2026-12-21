# EffectShader

### Play

`Function Play(ObjectReference akObject, float afDuration = -1.0) native`.

What it does: Starts this effect shader on a reference for the given number of seconds, or until it is stopped when the duration is negative. It only logs an error when the reference is not in a loaded cell or has no 3D.

Tied to framerate? **Yes.** It can queue the effect, which then joins the active effects later in the frame, and a `Stop` before that finds nothing to stop.

Tied to game loop? **Yes.** It reads the reference's cell and 3D, and adds to the game's list of active effects.

Requires single-threaded execution? **Yes.** It reads the reference's 3D without a lock, so it is not safe while another thread unloads that 3D.

### Stop

`Function Stop(ObjectReference akObject) native`.

What it does: Marks every active effect of this shader on the reference as finished, no matter what started it. The game then ends those effects in later frames.

Tied to framerate? **Yes.** It only finds effects that are already active, so scripts rely on a frame passing between `Play` and `Stop`.

Tied to game loop? **Yes.** It reads and writes the game's list of active effects.

Requires single-threaded execution? **Unknown.** It holds the lock of that list while it works, but it is not known if everything else that uses the effects does too.
