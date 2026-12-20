# How slash recognition works today (Wii input to game rules)

Written for issue #18 ("VR design: sword, gun and camera with tracked controllers"). It describes, from the
decompiled source at commit 7caf992, how a Wii Remote swing becomes a slash, a stab or a parry posture, who uses
the result, and what a VR input layer would have to supply. Nothing here was run: it is a reading of the source.

How to read the citations:

- `P0425:1264` means line 1264 of the file in `src/Ai2CppWiiFinal/` whose name starts with `P0425_`. Full file
  names are in section 11. Where two files share a prefix, the class is named in brackets.
- A function is exact (it compiles to the original bytes) unless a percentage follows its name. A percentage is
  the score from its `// NONMATCHING: NN%` comment: such a function is an approximation.
- `m_initVars+0x264` style offsets are raw members of a script object (see `docs/AGENT_GUIDE.md`). Many
  thresholds live in those members and are filled from game data, not from code: they are listed as "data,
  value unknown".
- "(interp.)" marks an interpretation of mine. Everything else is what the code does.

## 1. Summary

1. The engine reads up to 16 KPAD samples per frame and exposes the newest one through `IO_Joystick*_C` natives.
2. `RS2_Input_Wiimote` keeps a 12-entry history, one entry per script tick: MotionPlus orientation, angular
   rates, a 2D projection of the orientation, and the acceleration norm.
3. A slash starts when the largest acceleration of the last 6 ticks exceeds 1.5 and the remote's axis has turned
   enough over the last 5 ticks (dot product below a data threshold).
4. It is reported when that 5-tick sweep stops growing, so the event fires at the end of the swing.
5. The direction is one of four codes (two horizontal, two vertical), taken from a 2D line fitted to the last
   6 projections.
6. "Strong" needs a high acceleration peak (3.0 or 4.8 depending on the slash mode setting) and a wide swing.
7. A stab is an acceleration pattern along one accelerometer axis (below -1.6, then above 1.8, within 0.3 s).
8. After a slash the recogniser is blind for 0.2 s. Parry is a button; only its posture comes from motion.
9. The player controller turns the event into an action; the pawn turns direction and strength into damage,
   animation and a camera kick. Hits come from a camera-attached volume and plane, not from the blade.
10. The view is steered by the pointer and the aim is the pointer seen through the camera, so head pose and aim
    are coupled through the camera object.

## 2. Data flow

```
KPADRead, up to 16 samples per frame      src/LyN/IO/IO_80027C64.cpp:286   fn_80028138 (91%)
   |  IO_Joystick*_C natives              src/LyN/IO/IO_8007*.cpp, IO_8008*.cpp
   v
RS2_Input_Wiimote   _tck_ValidSignal      P0242:351   connection, 12-entry history, pointer
   v
RS2_InputManager    _InputManager_Loop    P0427:322   reset flags, buttons, slash / stab / shake detection
   v
RS2_PlayerController  _tck_Loop           P0394:681   pointer -> aim, flags -> action transitions
   v
RS2_Action_* (PowerSlash, Stab, Parry, ParadeSlash)  ->  RS2_Pawn_Player (damage, animation), RS2_Cam_FPS
```

The order in which these three scripts tick inside one frame was not determined.

### 2.1 Engine sampling

`fn_80028138` (91%, `src/LyN/IO/IO_80027C64.cpp:286`) runs once per main-loop iteration through `IO_Update`
(`src/LyN/IO/IO_80025CDC.cpp:372`). For each of the 4 pad slots it calls `KPADRead` for up to 16 samples, copies
sample 0 into a "current record", ORs the button bits of all samples, and takes the pointer fields from the
sample with the best IR validity (lines 312-330). It also runs the extension and MotionPlus state machine.
No engine code sets KPAD filter parameters with literal values; the script does it through
`IO_JoystickWiimoteSensibilitySet_C` (P0242:301-304, values from data).

`TIME_GetDT_C` is the previous frame's measured duration, clamped to [0.001 s, 0.04 s by default] and multiplied
by the time factor (`fn_80024EBC`, `src/LyN/IO/IO_800249D0.cpp:239`). The step is variable. The frame rate the
game actually runs at was not determined from the code.

### 2.2 What the script layer can read each tick

| Signal | Native | What the engine returns | Units and convention |
|---|---|---|---|
| Orientation | `IO_JoystickMotionPlusRotationGetM44_C` (`src/LyN/IO/IO_800800A0.cpp:69`) | KPAD `mpls.dir` of the newest sample with four elements negated; identity when MotionPlus is not running (`fn_80029ED0`, `IO_80029ED0.cpp:53`) | Rows are the object axes Horizon, Sight, Banking (`src/LyN/OBJ/OBJ_801181DC.cpp:110-136`). Banking = (-Zx, -Zy, Zz) of KPAD `dir.Z` |
| Angular rate | `IO_JoystickMotionPlusSpeedsGet_C` (`IO_800800A0.cpp:53`) | Mean of `mpls.mpls` over the 16-slot sample buffer (`fn_80027F60`, 91%, `IO_80027C64.cpp:175`) | (interp., from the reference KMPLS source) 1.0 = one turn per second, about the remote's X, Y, Z |
| Acceleration | `IO_JoystickAccelGet_C(pad, 0 or 1)` (`src/LyN/IO/IO_8007F18C.cpp:136`) | `acc` (Remote) or `fs.acc` (Nunchuk) of the current record, unscaled (`fn_80028E18`, `IO_80028C14.cpp:108`) | (interp.) g. At rest the script expects `acc.y` near +1 (`Wiimote_IsStable`, P0238:259) |
| IR pointer | `IO_JoystickPointerSampleGet_C`, `IO_JoystickSampleNumberGet_C`, `IO_JoystickDPDValidGet_C` | Per-sample (x, y + sensor-bar bias, distance); validity 2 is the good state (P0242:369-370) | The script rescales to 0..1 screen coordinates, default (0.5, 0.5) (P0425:902) |
| Fallback pointer | `IO_JoystickExtPointerGet_C` | IR pointer dead-reckoned from the MotionPlus Z axis while IR is lost (`IO_JOystickWiimoteComputeExtensivePointer`, 90%, `IO_80027090.cpp:124`) | z < 0 means invalid (P0241:664) |
| Buttons, stick | `IO_JoystickButtonPressed_C` / `JustPressed_C` / `JustReleased_C`, `IO_JoystickStickGet_C` | Remapped bit mask; Nunchuk stick | 1 = A, 2 = B, 0x40 = Z, 0x80 = C, d-pad 0x8000 / 0x2000 / 0x4000 / 0x1000 = left / right / down / up (`IO_80027090.cpp:414-426`) |
| MotionPlus state | `IO_JoystickMotionPlusStateGet_C` | 0 off, 1 MotionPlus, 2 MotionPlus with Nunchuk (`IO_80027C64.cpp:165`) | Any non-zero value means "active" to the script (P0238:253) |

(interp.) In the reference KPAD source `dir.Z` is the axis the remote points along, so the Banking axis is the
pointing direction, and (0, 0, 1) is the neutral "pointing at the screen" direction. The script code is
consistent with that: it measures every angle of Banking against (0, 0, 1). This document calls that axis **B**.

### 2.3 The history buffer

`Wiimote_UpdateWMPBuffer` (P0240:775) runs once per tick from `_tck_ValidSignal` (P0242:360). It shifts seven
12-entry arrays by one and writes entry 0. Index 0 is the newest sample.

| `RS2_Input_Wiimote` member | Content | Written from |
|---|---|---|
| `m_initVars+0x170` (0x40 each) | Corrected orientation | `Wiimote_UpdateWiiMotionPlusOrientation` (P0239:343): raw matrix times a yaw-resync matrix (+0xee4), or raw when +0xf30 is set |
| `+0x770` | Raw orientation | `Wiimote_GetWiiMotionPlusOrientationRaw` (P0238:352) |
| `+0xb90` (12 each) | Angular rates | `Wiimote_GetWiiMotionPlusSpeeds` (P0239:328) |
| `+0xa70` | 2D "slash" projection | `Wiimote_Compute2DProjection` (P0240:386) |
| `+0xb00` | 2D "power" projection | `Wiimote_Compute2DPowerProjection` (P0240:448) |
| `+0xd40` | Angle difference | `Wiimote_UpdateWiiMotionPlusDiffBuffer` (P0240:519) |
| `+0xdd0` (4 each) | Norm of the Remote acceleration | `Wiimote_UpdateAccelBuffer` (P0240:745); the pad index is hard-coded to 0 |

Two details matter later:

- `Wiimote_GetWiiMotionPlusOrientation(flag)` (P0239:316) returns entry 0 when `flag` is 0 and **entry 5** for
  any other value. Every "(1)" call in the game code therefore reads the orientation of 5 ticks ago.
- The 2D projection is `x = (90 + side angle in degrees) / 180` and `y = (90 - elevation angle) / 180`, both
  clamped to 0..1 (P0240:395-397). The angles come from two Euler decompositions of B (P0239:383 and :491).
  So (0.5, 0.5) is the neutral direction and each axis covers 90 degrees either way. When B points into the
  rear half-space the projection is frozen at its last value (P0240:391, flag set at P0239:406).

The same function also corrects yaw drift. When the IR pointer has been valid for 0.1 s it resets the yaw offset
and the resync matrix and clears the counter "slashes since the pointer was last seen" (+0xf2c) (P0240:799-813).
Without IR it nudges a yaw offset in steps (P0240:681 and :716). A VR layer with drift-free poses does not need
this part, but the counter is read by the recogniser (section 3.1, step 4).

## 3. Recognition

Each tick `_InputManager_Loop` (P0427:322) calls `InputManager_ResetInputs` (P0423:1136), which clears every
per-tick flag, then the update function of the current input context. In the game context that is
`InputManager_UpdateInput_Game` (P0423:1204), which maps buttons and ends by calling
`InputManager_UpdateSlashValues` (P0425:1030). With a Wii Remote connected that function:

1. stores the Remote and Nunchuk accelerations (lines 1084-1085);
2. if MotionPlus is active: returns at once while the refractory timer runs (line 1091); runs
   `InputManager_SpecialPowerDetection` instead of the next two when the player action is 0x12 (line 1105);
   otherwise runs `InputManager_SlashDetection` and `InputManager_StabDetection` (lines 1111-1112);
3. tests the Nunchuk shake and the counter (lines 1115-1123);
4. handles the debug "cross-key slashes" mode (lines 1126-1165).

Without MotionPlus no motion slash is ever produced: step 2 is skipped as a whole.

`P0421`, `P0425` and `P0426` are recorded as fully matched (`docs/DISCOVERIES.md:870`, `:1044`), so the
constants below come from exact functions unless stated.

### 3.1 Slash (`InputManager_SlashDetection`, P0425:1264)

Inputs: `dot` = B now times B five ticks ago (lines 1266-1275), so the cosine of the angle swept in 5 ticks;
`fMax` = largest of the 6 newest acceleration norms (`Wiimote_GetSlashMaxAccel`, P0240:761).

1. **Start** (lines 1277-1282). Nothing happens unless a slash is already in progress (`m_initVars+0x214`) or
   `fMax > 1.5` and `dot < m_initVars+0x208`. That threshold is data, value unknown; its setter
   `InputManager_SetWMPSlashDotProdThreshold` (P0421:429) has no caller in the decompiled scripts.
2. **First tick only** (lines 1283-1307). A provisional 2D segment and direction are computed (section 3.2).
   The slash is refused depending on where the projection was 6 ticks ago (`Wiimote_GetSlashPos(6)`):
   direction -1 if `x < +0x244`, +1 if `x > +0x248`, -2 if `y < +0x23c`, +2 if `y > +0x240`. The four limits
   are data, values unknown. (interp.) A swing towards one side is refused when the remote was already on that
   side six ticks earlier.
3. **Wait for the end of the swing** (lines 1310-1316). While `dot` is smaller than on the previous tick and
   above 0.3, the new `dot` is stored (+0x210) and the function returns. The slash completes on the first tick
   where `dot` stops decreasing or reaches 0.3 (a sweep of about 72 degrees in 5 ticks). The start condition is
   not re-tested while waiting.
4. **Rear rejection** (lines 1318-1322). Refused if `B.z` of 5 ticks ago is below `-min(0.2, 0.01 * n)`, n being
   the +0xf2c counter of section 2.3.
5. **Measures** (lines 1325-1326). `fAmp` = largest angle between B and (0, 0, 1) over the 12 entries, in
   radians (`Wiimote_GetWMPMaxAmplitude`, P0240:328). `fAvg` = mean of the x-y angular-rate magnitude over the
   peak entry and the older entries, stopping at one that is not below the peak
   (`Wiimote_GetWMPAverageSpeed`, **97%**, P0240:270).
6. **Vertical guard** (lines 1327-1337). While the mean of B now and B five ticks ago is within about 32 degrees
   of the (0, 1, 0) axis (absolute dot above 0.85), the buffered orientations are extrapolated from the angular
   rates (`Wiimote_ComputeExtrapolatedOrientation`, P0240:482). The loop runs inside one call and stops after
   `0.5 / dt` iterations.
7. **Commit** (line 1338). `Wiimote_NotifySlash` (P0240:956) recomputes the segment, fails if the fitted
   direction is null, switches off KPAD's direction revision and increments +0xf2c.
8. **Door rule** (lines 1342-1348). If a bash door is active and the direction is not the one it asks for, the
   slash is dropped unless `fMax >= 4.9`.
9. **Outputs** (lines 1350-1356 and 1418-1429): see sections 3.3 and 4.

### 3.2 Direction

`Wiimote_ComputeSlashSegment` (P0240:907) re-projects the 6 newest orientations around the mean direction of
step 6, then computes a weighted centroid `S` and a weighted sum `V` of the differences between successive
points (newer minus older). The weights come from a curve (+0x120, data) of the distance to (0.5, 0.5). `V` is
normalised and doubled, `S` is passed through two curves (+0xc8, +0xcc, data), and
`SegmentBVIntersection(S - V, S + V, unit square)` writes the start and end points (+0x144, +0x150). That helper
was not read; by its arguments it clips the line to the square (interp.).

`InputManager_GetSlashDir` (P0421:394) quantises `end - start`:

| Condition | Raw value (+0x3a4) | Code from `InputManager_GetSpecialMoveDirection` (P0425:807) | Fallback line used without MotionPlus (P0203:1525-1543) |
|---|---|---|---|
| abs(x) > abs(y), x < 0 | -1 | 1 | (1, 0.5) to (0, 0.5) |
| abs(x) > abs(y), x > 0 | +1 | 2 | (0, 0.5) to (1, 0.5) |
| otherwise, y < 0 | -2 | 4 | none (uses the code 2 line) |
| otherwise, y > 0 | +2 | 8 | (0.5, 0) to (0.5, 1) |
| null vector | +1 | 2 | |

(interp.) With the usual screen convention (x to the right, y down) code 1 is a cut to the left, 2 to the right,
8 downwards and 4 upwards. The sign conventions were not verified end to end through the axis mirroring.

### 3.3 Normal or strong

Thresholds depend on the "slash WMP mode" (`m_initVars+0x21c`, copied from the universe settings at P0426:415
and set by the options menu through `InputManager_SetSlashWMPMode`, P0425:852, caller P0314:588). They are
rewritten at every detection (P0425:1357-1372):

| Mode | T left | T right | T code 8 | T code 4 | Margin | Rate | Acceleration |
|---|---|---|---|---|---|---|---|
| 0 | 1.0 | 1.0 | 1.0 | 0.0 | 0.2 | 1.6 | 3.0 |
| 1 | 1.6 | 1.5 | 1.7 | 0.0 | 0.2 | 1.6 | 4.8 |
| 2 | 2.2 | 2.1 | 2.3 | 0.0 | 0.1 | 1.5 | 4.8 |

T, margin: radians of `fAmp`. Rate: units of `fAvg`. Acceleration: units of `fMax`. What the three modes are
called in the menu was not determined.

A slash is **strong** when `fMax > Acceleration` and one of (lines 1382-1417):

- `fAmp > T`;
- `fAmp > T - Margin` and `fAvg > Rate`;
- horizontal only: the flag +0x4e4 is set. A strong horizontal slash sets it; it is cleared 0.4 s later
  (P0427:322) or by a strong vertical slash. (interp.) Chained horizontal strong slashes need no wide swing.

T is 0.0 for code 4 in every mode, so that direction is strong on acceleration alone.

Results: power class (+0x4d8) 0 normal or 2 strong, read through `InputManager_GetSlashPower` (P0425:783) as
2 or 4; intensity (+0x4dc) = `(min(1, fAmp / 1.3) + min(1, fMax / 3.0)) / 2` for a normal slash and the mean of
two `MTH_FloatRatioGet_C` ramps (acceleration from the threshold to 5.5, amplitude from T to 3.0, or to 2.3 for
code 4) for a strong one. `MTH_FloatRatioGet_C` was not read.

### 3.4 Stab (`InputManager_StabDetection`, P0425:953)

It uses only the Remote acceleration vector `acc`:

1. Arm when `acc.z < -1.6` and `acc.x < 1.8` (lines 975-981).
2. While armed, time spent with `acc.z < -2.5` accumulates; above 0.065 s the stab will be strong (985-990).
3. Disarm 0.3 s after arming (line 997).
4. Fire when armed and `acc.z > 1.8` (line 1004): stab flag +0x2b0, power class 2 if strong else 0, pointer
   invalid for 0.1 s (lines 1008-1022).

The two limits become -1.0 and 1.0 when the locked enemy is in stance type 0, an unnamed virtual call on it
returns non-zero, the player action is 0x13 and the dodge direction is 2 or 3 (lines 958-973). The modifier key
for that lookup is the static written by `InputManager_SlashFunctions_StaticInit` (P0425:858). (interp.) `acc.z`
is the axis along the remote. Which sign is "forwards" was not determined.

### 3.5 Other gestures and paths

| Path | Where | Rule |
|---|---|---|
| Special power gesture | `InputManager_SpecialPowerDetection` (P0425:1173), only while the player action is 0x12 | Same start test with a fixed dot threshold 0.9; waits while the sweep grows or the angular rate norm is above 1.0; aborts if rate y < -3.0; strong if `fMax > 4.8` and `fAmp > 1.6`; stores an angle in +0x3a8 (`InputManager_GetPowerAngle`) |
| Nunchuk shake | P0425:1115-1117 | Change of the Nunchuk acceleration between two ticks larger than 1.7 sets +0x268 |
| Counter | P0425:1118-1122 | Shake, plus Remote acceleration norm above +0x540 (data, unknown), while the player action is 0x1e or 0x22: sets +0x26c |
| Other pads | P0425:1036-1080 | A second and third input object (non-Wii pads) produce the same flags from d-pad or right stick |
| Cross-key mode | P0425:1126-1165 | Debug option (set only from P0295): Z held plus d-pad gives a slash, power class 1 or 2 |

### 3.6 Timing and resets

| What | Value | Where |
|---|---|---|
| Acceleration window | 6 ticks | P0240:765 |
| Sweep baseline | 5 ticks | P0239:321 |
| Amplitude and rate window | 12 ticks | P0240:275, :331 |
| Refractory timer after a slash (+0x498) | 0.2 s; while it runs no slash, stab or shake is detected | P0425:1352, :1091, :727 |
| Pointer forced invalid | 0.2 s after a slash, 0.1 s after a stab | P0425:1429, :1022, P0241:535 |
| Strong-chain window | 0.4 s | P0427:322 |
| Stab window, strong-stab time | 0.3 s, 0.065 s | P0425:997, :989 |
| Per-tick flags | cleared every tick | P0423:1136 |

The windows of the first three rows are counted in ticks, the others in seconds of real time
(`SlowMotion_GetRealDT`). The tick-based windows therefore change length with the frame rate.

## 4. Outputs

All members of `RS2_InputManager` (`m_initVars`).

| Output | Member | Accessor | Lifetime |
|---|---|---|---|
| Motion slash this tick | +0x264 | `InputManager_SpecialMoveDetected` (P0421:453) | one tick |
| Direction | +0x3a4 | `InputManager_GetSpecialMoveDirection` (P0425:807) | until the next slash |
| Power class, intensity | +0x4d8, +0x4dc | `InputManager_GetSlashPower`, `InputManager_GetSlashPowerIntensity` (P0425:783, :795) | until the next slash or stab |
| 2D cut line | +0x4c0, +0x4cc | `InputManager_GetWMPSlashStartPos` / `EndPos` (P0421:375, :381) | until the next slash |
| Stab this tick | +0x2b0 | `InputManager_StabDetected` (P0422:437) | one tick |
| Refractory | +0x498 | `InputManager_IsWiimoteBouncing` (P0425:739) | 0.2 s |
| Nunchuk shake, counter | +0x268, +0x26c | `InputManager_NunchukMoveDetected`, `InputManager_CounterDetected` (P0421:459, :471) | one tick |
| Parry button | +0x280 pressed, +0x27c held | `InputManager_DefenseStartDetected`, `InputManager_DefenseDetected` (P0422:417, :422; set at P0423:1250, :1258) | one tick |
| Live orientation | (in the Wiimote object) | `InputManager_GetWiiMotionPlusOrientation`, `...Angles*`, `InputManager_GetWMPPos` (P0424:454-512, P0421:369) | continuous |

Naming traps: the motion slash sets "SpecialMoveDetected". `InputManager_SlashDetected` (+0x260, P0421:447) is
only set by a button of the second pad (P0423:1436). `InputManager_ParryDirDetected` (+0x38c) is cleared
every tick and never set. `InputManager_GetStabDir` (+0x538) is always 1. The member +0x50c is set to 0.4 and
counted down but no reader was found.

`PC_KatCurReset`, `PC_CalcSlashDirection` (P0391:535, :545) and `PC_GetSlashDirection` (P0386:415) are not part
of the live path: the buffer they use is never filled (`PC_StoreWiimotePositions` is empty, P0391:745) and no
caller was found.

## 5. Consumers: the game rules that depend on the outputs

### 5.1 Player controller

`PC_UpdateInputs` (P0391:578) calls `PC_UpdateActions` (P0392:940), a state machine over action ids. Each action
script holds a table "transition id to next action id" (`Action_NotifyNewAction`, P0133:54). The action objects
are bound from data (P0394:601-661), so action ids have no names in the code. `PC_CheckNormalStates` (P0392:1335)
raises the transitions:

| Input | Conditions | Result |
|---|---|---|
| Slash (P0392:1540-1554) | katana active (`PC_GetSlashAbility`, P0387:390), ability flag +0x3f0, `PC_SpecMove_Authorised` (P0392:925) | stores direction code (+0xcc), power (+0xd0), intensity (+0xd4) |
| Spam rule (P0392:1548-1550) | the third most recent attack started less than 1.0 s ago (`PC_IsPlayerSpammingSlash`, P0392:901) | power forced to 1, intensity to 0.1 |
| Finisher (P0392:1556-1568) | locked enemy allows it, and stance type 1 with direction code 1 or 2, or stance type 3 with code 8 | transition 0x15 |
| Hidden move (P0392:1582, :1662) | `PC_GetHiddenMoveAvailable(transition 6, direction)` | transition 0x16 |
| Plain slash (P0392:1665) | otherwise | transition 6 |
| Stab (P0392:1352-1394) | katana active | transitions 0x15, 0x16 or 0x17 |
| Counter (P0392:1672-1677) | special power 3 owned, guard not broken, 1.2 s since the last one | transition 0x13 |

While the current action is 0x1e a slash is only authorised with no locked target (P0392:925-936). (interp.)
From how they are used, action 0x1e is the parry stance, 0x12 the special-power charge and 0x1f the idle state.

### 5.2 Pawn: damage, animation, camera

`PawnPlr_SlashStart` (P0203:1504; only caller `RS2_Action_PowerSlash_libs::Action_OnEnter`, P0265 [PowerSlash]:138):

- copies direction code, power and intensity into the outgoing damage context (lines 1510-1513);
- writes a float into that context by power: 1 gives 1, 2 gives 29, 4 gives 49, anything else 20, each times
  a katana upgrade factor (lines 1554-1569). (interp.) It is the damage amount;
- converts the 2D cut line to a 3D direction **through the camera** (`CAM_View2Dto3D_C`, line 1574);
- starts a camera kick along the 2D line (`CamFPS_StartProceduralSlash`, line 1588, P0262:367);
- tells the enemy manager the direction and power (`EnemyManager_NotifyPlayerPowerSlash`, line 1622), and
  starts an automatic approach when the target is within its snap distance plus 3.6 (lines 1623-1640).

The slash action then lasts at least 0.5 s for power 1 or 2 and 0.75 s for power 4 (P0265 [PowerSlash]:166-183).

Hits are decided in `PawnPlr_ApplyPowerSlashDamages` (**93.2%**, P0202:1466), called every tick of the slash
(P0203:1211). It takes the enemies overlapping a volume attached to the camera (`CamFPS_GetSlashZDE`, P0262:434)
that are within 0.2 plus a per-enemy distance of the pawn. It keeps the hit areas within 1.0 of the plane
through the camera that contains the camera sight and the 3D slash direction (interp. of the projection helper,
P0202:1471, :1505-1506), and inside an angular window whose lower edge is -35 degrees and whose upper edge
moves from -35 to +35 degrees as the slash animation advances (P0203:1204-1210). The orientation of the remote
during the swing plays no part in it.

`PawnPlr_StabStart` (P0203:1270) does the same for the stab with direction code 0x100 and damage 29 or 49.
`PawnPlr_StabUpdate` (P0203:1226) hits enemies in the same camera volume that are within 0.2 plus snap distance
and inside a cone around the pawn sight (dot at least 0.95).

### 5.3 Parry

Parry is a button (section 4). Motion only selects the posture, in `PawnPlr_ParryWithKatanaUpdate` (**97.9%**,
P0202:1929): one Euler angle of the 5-tick-old orientation is mapped to 0..1 (0.5 = neutral), and the
"horizontal parry" flag (`m_initVars+0xA6C` of the pawn) is 1 when that value is at least 0.8 or at most 0.2,
about 54 degrees either way (lines 1932-1941 and 1992-1997). `PawnPlr_CanParryDir(dir)` (P0207:1389) is true
while the button is held and `dir` is 0 with the flag set, or 1 with the flag clear. Enemy scripts ask it before
their attacks (P0151:1023, P0192:1363, P0229:1571, P0362:658), and `PawnPlr_UpdateAbilityToParryAttack`
(P0201:1818) combines the flag with attack fields whose meaning was not determined. A slash out of the parry
stance goes through `PawnPlr_ParadeSlashStart` (P0204:1161), which clamps the cut angle to within 0.5 rad of the
axis of the detected direction, or 0.2 rad when the intensity is above 0.75 (lines 1221-1251).

### 5.4 The visible sword, and the rest

- The idle sword is not the tracked pose. `PawnPlr_WMPUpdateBlend` (P0205:1712) reduces the 5-tick-old angles
  to two scalars in 0..1 and `PawnPlr_UpdateWMPArms` (P0199:1452) uses them to scrub and mix four animations.
  `PawnPlr_WaitWithKatanaUpdate` (P0202:1690) derives a quadrant state with a 0.2 s hysteresis and a two-valued
  side flag from the same projection; what they select was not determined.
- Scripted conditions test the outputs: `TTest_DetectSlash`, `TTest_SlashLightPowerDown` and others
  (P0426:545-698), the HUD and tutorials (`PC_GetSlashPower() >= 3`, P0110:388, P0220:237), bash doors
  (P0084 [BashDoor]:701).
- The Slash2, Slash4, Slash5, Slash6, Slash_Parried, SlashSpam and Dash_Slash action classes were not read.

## 6. Camera and aim

This part rests on a survey of P0260-P0264, P0390, P0391, P0153, P0154 and P0010; the main points were
spot-checked.

- **Who owns the view.** `RS2_Cam_FPS`. `_tck_NormalCam` (P0264 [Cam_FPS.cpp]:168) calls
  `CamFPS_SetOrientation` (**99.4%**, P0262:780). Yaw is written to the player pawn (`OBJ_SightSet_C`,
  P0262:1169), pitch to a skeleton bone. `CamFPS_ApplyTransformations` (**99.7%**, P0261:517) then copies the
  camera position and orientation from a skeleton channel and `CAM_ViewMatrixSet_C` publishes it
  (P0264 [Cam_FPS.cpp]:204).
- **What the pointer does to the view.** `PC_UpdateCamPosAndSight` (P0390:562) passes the pointer to the camera.
  Horizontally it is a rate control with a dead zone: no turn near the centre, faster towards the edge
  (P0262:897-948). Vertically it selects a target pitch (P0262:1023-1138). The stick only moves the pawn
  (`PC_ComputeMovement`, P0391:613).
- **What the aim is.** `PC_ComputePointedDirection` (P0391:565) rotates the **camera** sight by the cursor
  angles (`PC_GetCursorXAngle` / `YAngle`, P0390:641, :651). `RS2_Weapon_libs::WeaponShoot` (**98.1%**,
  P0010:338) casts the shot from the camera position through the assisted pointer, not from the gun. The gun
  arm is animation driven by the cursor (`PawnPlr_UpdateWaitGun`, P0204:1287).
- **Pointer loss.** After `m_initVars+0x50` seconds without a valid pointer the input object blocks camera
  steering (`CamFPS_BlockingBlock(1, 0.0f)`, P0242:428); `CamFPS_NotifyPointerBack` (P0263:1021) ramps it back.
- **Lock-on.** `_tck_LockedCam` (P0264 [Cam_FPS.cpp]:227) turns the view towards the target
  (`CamFPS_LookLockedTarget`, P0263:797); the aim still comes from the pointer.

So the aim, the shot ray, targeting, the slash direction (section 5.2) and the slash hit volume all hang off the
camera object. If a headset pose is applied to the camera, all of them follow the head unless they are rebuilt
from another reference (interp.). The one place shared by all camera states is `CamFPS_ApplyTransformations`.

## 7. What a VR input layer has to provide

### 7.1 Option A: feed tracked controller poses into the existing layer

Signals to synthesise once per script tick, at the natives of section 2.2 or one level up in
`RS2_Input_Wiimote_libs`:

| Signal | Requirement |
|---|---|
| Orientation matrix | Rows Horizon, Sight, Banking with Banking = pointing axis, identity = neutral forward, in the engine's mirrored convention (`IO_JoystickMotionPlusRotationGetM44_C`) |
| Angular rate | Same units as `mpls.mpls`; x and y drive `fAvg`, the special power test reads y and the norm |
| Acceleration vector, both hands | Including gravity, about +1 on y at rest; the slash uses its norm (1.5, 3.0, 4.8, 4.9), the stab uses z and x, the shake uses the Nunchuk difference (1.7) |
| MotionPlus state, extension | Non-zero state; `RS2_Input_Wiimote` runs a connection state machine (`Wiimote_CheckAndRetry`, P0240:1016) |
| Pointer and validity | IR samples in KPAD coordinates with validity 2, or the 0..1 screen position one level up; a valid pointer also resets the drift logic |
| Buttons and stick | Parry, shoot, lock and the rest stay buttons |

Rate: the history is advanced once per tick and three windows are counted in ticks (section 3.6). Either advance
`Wiimote_UpdateWMPBuffer` at the tick rate the thresholds were tuned for, or rescale the 5, 6 and 12 tick
windows.

### 7.2 Option B: replace the recogniser with a tracked blade

The rest of the game needs these events and values, whatever produces them:

- slash event with a direction code (1, 2, 4, 8), a power (2 normal, 4 strong; 1 and 3 exist for spam and the
  debug mode), an intensity in 0..1 and a 2D cut line in camera screen space;
- stab event with a power; special-power gesture with its angle; off-hand shake and counter;
- the 0.2 s refractory state (`InputManager_IsWiimoteBouncing` is also used as an action duration, P0320:132);
- a horizontal or vertical parry posture flag while the parry button is held;
- two 0..1 pose scalars for the idle and parry sword animations, or a replacement for that animation path.

Rules that currently depend on them and would need a decision: damage steps by power (1, 20, 29, 49), finishers
keyed on direction and enemy stance, enemy reactions to direction and power, the spam penalty, the automatic
approach, hit tests made from the camera rather than from the blade, the camera kick, and the forced pointer
invalidity after each slash.

### 7.3 Open questions

1. What frame rate was the recogniser tuned at? The tick-based windows depend on it.
2. Values of the data-driven thresholds: the start dot threshold (+0x208), the four zone limits
   (+0x23c..+0x248), the counter threshold (+0x540), the default slash mode, and the curves at +0xc8, +0xcc,
   +0x120 of the Wiimote object. They are in the game data, not in the code.
3. Units and axis signs of the acceleration and angular rate were taken from the reference KPAD source in
   `src/sdk/kpad/`, which is not the game's own build. The Wii Remote's accelerometer range is not visible in
   this code, yet the 3.0 and 4.8 thresholds were tuned against it: synthesised accelerations may need the
   same clipping, or new thresholds.
4. Which reference frame should "neutral forward" use in VR: the head, the body, or the play space? On the Wii
   it is the calibration pose, re-anchored by the IR pointer.
5. Which screen side and which vertical sense the direction codes map to (section 3.2) should be confirmed in a
   running build.
6. Which action class each action id is bound to, and what the Slash2..Slash6 actions do.
7. Tick order of the input object, the input manager and the player controller within a frame.

## 8. Approximate functions and FOLLOWUPS notes

Approximate functions this document relies on:

| Function | Score | Used for |
|---|---|---|
| `Wiimote_GetWMPAverageSpeed` (P0240:270) | 97% | `fAvg` in the strong test |
| `PawnPlr_ApplyPowerSlashDamages` (P0202:1466) | 93.2% | hit test |
| `PawnPlr_ParryWithKatanaUpdate` (P0202:1929) | 97.9% | parry posture |
| `CamFPS_SetOrientation` (P0262:780), `CamFPS_ApplyTransformations` (P0261:517) | 99.4%, 99.7% | view ownership |
| `RS2_Weapon_libs::WeaponShoot` (P0010:338) | 98.1% | shot ray |
| `fn_80028138`, `fn_80027F60` (`src/LyN/IO/IO_80027C64.cpp:286`, `:175`) | 91% | sampling, rate average |
| `IO_JOystickWiimoteComputeExtensivePointer` (`src/LyN/IO/IO_80027090.cpp:124`) | 90% | fallback pointer |

Mentions in `docs/FOLLOWUPS.txt` of functions described here:

- line 24: the static read by `InputManager_StabDetection` is written by `SlashFunctions_StaticInit`.
- lines 26 and 184-185: `InputManager_SlashDetection` used to read an uninitialised float; it now compares
  `B.z` (step 4), and the direction test is a switch. `InputManager_SpecialPowerDetection` compares y.
- line 90: constants 0.4 and 1.6 in `InputManager_SlashDetection` were corrected from the binary.
- line 70: `PC_CalcSlashDirection` loop corrected (unused, section 4).
- lines 86 and 130: `PawnPlr_ParryWithKatanaUpdate` constant 2.0 and the 0.8 / 0.2 flag test.
- line 217: `PawnPlr_ApplyPowerSlashDamages` virtual slot corrected.
- lines 123 and 277: `Wiimote_UpdateWMPPointerValues` smoothing rate 0.05 and output members.
- lines 2-3: `PawnPlr_Play_StabAttack`, `PawnPlr_UpdateStabBlend` and `PawnPlr_ParadeSlashStart` are listed as
  "not attempted". The note is out of date: all three have bodies now (`PawnPlr_UpdateStabBlend` is 96.1%).
- lines 91 and 380: `TgtMgr_UpdatePointing` (pointer attraction, 99.5%) was rewritten after being listed as
  approximate.

## 9. Function index

| Function | File:line | Status |
|---|---|---|
| `fn_80028138` (per-frame KPAD poll) | `src/LyN/IO/IO_80027C64.cpp:286` | 91% |
| `IO_JoystickMotionPlusRotationGetM44_C` | `src/LyN/IO/IO_800800A0.cpp:69` | exact |
| `IO_JoystickMotionPlusSpeedsGet_C` / `fn_80027F60` | `IO_800800A0.cpp:53` / `IO_80027C64.cpp:175` | exact / 91% |
| `IO_JoystickAccelGet_C` / `fn_80028E18` | `src/LyN/IO/IO_8007F18C.cpp:136` / `IO_80028C14.cpp:108` | exact |
| `fn_80024EBC` (frame time) | `src/LyN/IO/IO_800249D0.cpp:239` | exact |
| `RS2_Input_Wiimote::_tck_ValidSignal` | P0242:351 | exact |
| `Wiimote_UpdateWMPBuffer` | P0240:775 | exact |
| `Wiimote_GetWiiMotionPlusOrientation` | P0239:316 | exact |
| `InputBase_GetWiiMotionPlusAnglesYXZ` / `XYZ` | P0239:383 / :491 | exact |
| `Wiimote_Compute2DProjection` | P0240:386 | exact |
| `Wiimote_GetSlashMaxAccel` | P0240:761 | exact |
| `Wiimote_GetWMPMaxAmplitude` | P0240:328 | exact |
| `Wiimote_GetWMPAverageSpeed` | P0240:270 | 97% |
| `Wiimote_ComputeSlashMedian` / `ComputeSlashSegment` / `NotifySlash` | P0240:880 / :907 / :956 | exact |
| `Wiimote_ComputeExtrapolatedOrientation` | P0240:482 | exact |
| `Wiimote_CheckAndRetry` | P0240:1016 | exact |
| `Wiimote_UpdateWMPPointerValues` | P0241:659 | exact |
| `Wiimote_RequestPointerInvalidity` | P0241:535 | exact |
| `RS2_InputManager::_InputManager_Loop` | P0427:322 | exact |
| `InputManager_ResetInputs` / `InputManager_UpdateInput_Game` | P0423:1136 / :1204 | exact |
| `InputManager_UpdateSlashValues` | P0425:1030 | exact |
| `InputManager_SlashDetection` | P0425:1264 | exact |
| `InputManager_StabDetection` | P0425:953 | exact |
| `InputManager_SpecialPowerDetection` | P0425:1173 | exact |
| `InputManager_SlashFunctions_StaticInit` | P0425:858 | exact |
| `InputManager_GetSlashDir` / `GetEarlySlashDir` | P0421:394 / :411 | exact |
| `InputManager_GetSlashPower` / `GetSpecialMoveDirection` | P0425:783 / :807 | exact |
| `TTest_DetectSlash` / `TTest_SlashLightPowerDown` | P0426:545 / :698 | exact |
| `PC_UpdateInputs` / `PC_ComputePointedDirection` | P0391:578 / :565 | exact |
| `PC_CalcSlashDirection` (unused) | P0391:545 | exact |
| `PC_UpdateActions` / `PC_CheckNormalStates` | P0392:940 / :1335 | exact |
| `PC_IsPlayerSpammingSlash` / `PC_SpecMove_Authorised` | P0392:901 / :925 | exact |
| `RS2_Action_Template_libs::Action_NotifyNewAction` | P0133:54 | exact |
| `RS2_Action_PowerSlash_libs::Action_OnEnter` / `Action_bUpdate` | P0265 [PowerSlash]:132 / :144 | exact |
| `RS2_Action_Parry_libs::Action_bUpdate` | P0289 [Parry]:165 | exact |
| `RS2_Action_ParadeSlash_libs::Action_bUpdate` | P0320:122 | exact |
| `RS2_Action_Stab_libs::Action_OnEnter` | P0394 [Action_Stab]:122 | exact |
| `PawnPlr_SlashStart` / `PawnPlr_SlashUpdate` | P0203:1504 / :1202 | exact |
| `PawnPlr_StabStart` / `PawnPlr_StabUpdate` | P0203:1270 / :1226 | exact |
| `PawnPlr_ApplyPowerSlashDamages` | P0202:1466 | 93.2% |
| `PawnPlr_ParadeSlashStart` | P0204:1161 | exact |
| `PawnPlr_ParryWithKatanaUpdate` | P0202:1929 | 97.9% |
| `PawnPlr_CanParryDir` / `PawnPlr_UpdateAbilityToParryAttack` | P0207:1389 / P0201:1818 | exact |
| `PawnPlr_WMPUpdateBlend` / `PawnPlr_UpdateWMPArms` | P0205:1712 / P0199:1452 | exact |
| `PawnPlr_WaitWithKatanaUpdate` | P0202:1690 | exact |
| `CamFPS_SetOrientation` | P0262:780 | 99.4% |
| `CamFPS_ApplyTransformations` | P0261:517 | 99.7% |
| `CamFPS_StartProceduralSlash` / `CamFPS_GetSlashZDE` | P0262:367 / :434 | exact |
| `CamFPS_BlockingBlock` / `CamFPS_NotifyPointerBack` | P0263:995 / :1021 | exact |
| `PC_UpdateCamPosAndSight` / `PC_GetCursorXAngle` | P0390:562 / :641 | exact |
| `RS2_Weapon_libs::WeaponShoot` | P0010:338 | 98.1% |

## 10. Not covered

The engine side of the pointer filters (KPAD itself), the enemy scripts that react to the slash direction and
power, the tutorials, the SwitchWMP and SliceVolume scripts, and the non-Wii pad classes.

## 11. File names behind the prefixes

| Prefix | File in `src/Ai2CppWiiFinal/` |
|---|---|
| P0010 | `P0010_RS2_Weapon_libs.cpp` |
| P0084 [BashDoor] | `P0084_RS2_BashDoor_libs.cpp` |
| P0110 | `P0110_RS2_Hud_libs.cpp` |
| P0133 | `P0133_RS2_Action_Template_libs.cpp` |
| P0151, P0192, P0229, P0362 | `P0151_RS2_EnemyNinjaTroop_libs.cpp`, `P0192_RS2_EnemyJackalTrooper_libs.cpp`, `P0229_RS2_EnemyNinjaTank_libs.cpp`, `P0362_GEEA_Mover_libs.cpp` |
| P0153, P0154 | `P0153_RS2_Targetting_Manager_libs.cpp`, `P0154_RS2_Targetting_Manager_libs.cpp` |
| P0199 to P0207 | `P0199_RS2_Pawn_Player_libs.cpp` ... `P0207_RS2_Pawn_Player_libs.cpp` |
| P0220 | `P0220_RS2_Tutorial_libs.cpp` |
| P0238 to P0241 | `P0238_RS2_Input_Wiimote_libs.cpp` ... `P0241_RS2_Input_Wiimote_libs.cpp` |
| P0242 | `P0242_RS2_Input_Wiimote.cpp` |
| P0260 to P0263 | `P0260_RS2_Cam_FPS_libs.cpp` ... `P0263_RS2_Cam_FPS_libs.cpp` |
| P0264 [Cam_FPS.cpp] | `P0264_RS2_Cam_FPS.cpp` |
| P0265 [PowerSlash] | `P0265_RS2_Action_PowerSlash_libs.cpp` |
| P0289 [Parry] | `P0289_RS2_Action_Parry_libs.cpp` |
| P0295, P0314 | `P0295_RS2_DebugMenu_libs.cpp`, `P0314_RS2_Menu_libs.cpp` |
| P0320 | `P0320_RS2_Action_ParadeSlash_libs.cpp` |
| P0386 to P0393 | `P0386_RS2_PlayerController_libs.cpp` ... `P0393_RS2_PlayerController_libs.cpp` |
| P0394 | `P0394_RS2_PlayerController.cpp` |
| P0394 [Action_Stab] | `P0394_RS2_Action_Stab_libs.cpp` |
| P0421 to P0426 | `P0421_RS2_InputManager_libs.cpp` ... `P0426_RS2_InputManager_libs.cpp` |
| P0427 | `P0427_RS2_InputManager.cpp` |
