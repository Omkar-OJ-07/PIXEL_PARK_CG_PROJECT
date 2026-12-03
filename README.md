# PIXEL PARK — Interactive Pixelated Amusement Park

A single integrated C++11 mini-project for a second-year Computer Engineering Computer Graphics practical. It uses fixed-function OpenGL and the classic GLUT callback API (also supported by FreeGLUT), with a 320×180 logical pixel canvas rendered inside a 1280×720 window.

## 1. Overview

PIXEL PARK combines an animated amusement-park overview, three persistent rides, two playable mini-games, a menu, an instruction screen, a clipping laboratory, and a shared collection of graphics algorithms.

- **Rides:** Magic Wheel, Crazy Train, Swinging Boat.
- **Games:** Balloon Pop, Magnet Catch.
- **Graphics:** DDA, all-octant Bresenham, Midpoint circle, filled circle, scan-line polygon fill, iterative 4-connected flood fill, cubic Bezier, Cohen–Sutherland line clipping, and Sutherland–Hodgman polygon clipping.
- **Transforms:** 3×3 homogeneous translation, rotation, scaling, reflection, shear, and composite pivot rotation. Ride vertices are transformed in CPU code before being rasterized.
- **Rendering:** integer logical coordinates, RGB palette, square pixels, rectangle spans, double buffering, and aspect-preserving letterboxing.
- **Animation:** a 16 ms GLUT timer, elapsed-time delta, 0.05 s maximum update step, and no busy loop.

All park rides use the same module state in the overview and their detail screens. A ride is updated only while the overview or that ride's detail screen is active. Balloon Pop and Magnet Catch reset to READY when the player leaves their screen; each game's session-best score remains until the application closes.

**Source check status:** the full source set passed a C++11 syntax check and a symbol/link check against a temporary GLUT API stub. This verifies source-level consistency, not a real FreeGLUT/OpenGL link or runtime render. The current execution environment does not contain GLUT headers/libraries, so target-machine visual and input tests remain manual.

## 2. Final file tree

```text
PIXEL_PARK/
|-- config.h
|-- transform.h
|-- transform.cpp
|-- gfx.h
|-- gfx.cpp
|-- clip.h
|-- clip.cpp
|-- ui.h
|-- ui.cpp
|-- park.h
|-- park.cpp
|-- wheel.h
|-- wheel.cpp
|-- train.h
|-- train.cpp
|-- boat.h
|-- boat.cpp
|-- balloon.h
|-- balloon.cpp
|-- magnet.h
|-- magnet.cpp
|-- app.h
|-- app.cpp
|-- main.cpp
`-- README.md
```

There are no source-image, audio, shader, engine, network, or paid-API dependencies.

## 3. Controls

| Context | Key | Action |
|---|---|---|
| Menu | Up / Down | Move selection |
| Menu | Enter | Open selected item |
| Menu | `0` | Park Overview |
| Menu | `1` | Magic Wheel |
| Menu | `2` | Crazy Train |
| Menu | `3` | Swinging Boat |
| Menu | `4` | Balloon Pop |
| Menu | `5` | Magnet Catch |
| Menu | `I` | Instructions |
| Menu | Esc | Exit application |
| Global | Esc | Return to menu from any non-menu screen |
| Global | `H` | Toggle help overlay |
| Global | `N` | Toggle day/night palette |
| Park | `S` | Start all stopped rides; when any ride is moving, request stop for running rides |
| Park | `P` | Pause/resume active rides and toggle scenery pause |
| Park | `A` | Toggle scenery animation |
| Park | `D` | Reverse Wheel and Train |
| Park | `+` / `=` / `-` | Increase/decrease all ride speed levels |
| Park | `R` | Reset all three rides |
| Park / ride detail | `C` | Toggle clipping laboratory |
| Ride detail | `S` | Start or request a stop |
| Ride detail | `P` | Pause/resume while preserving the prior running/stopping state |
| Ride detail | `+` / `=` / `-` | Change speed level, 1–5 |
| Ride detail | `R` | Restore default pose, speed, direction, and STOPPED state |
| Wheel / Train | `D` | Reverse direction; reversal eases through a station/docking stop |
| Balloon Pop | Enter | Start 60-second game |
| Balloon Pop | Left / Right arrows | Move launcher |
| Balloon Pop | Space | Fire; 0.25 s cooldown, at most five active darts |
| Balloon Pop | `P` / `R` | Pause/resume / restart to READY |
| Magnet Catch | Enter | Start 60-second game |
| Magnet Catch | Arrow keys | Move magnet/crane in four directions |
| Magnet Catch | Space | Toggle magnetic field (minimum 10 energy to switch ON) |
| Magnet Catch | `P` / `R` | Pause/resume / restart to READY |

### GLUT keyboard compatibility note

Classic GLUT specifies keyboard-down and special-key callbacks, but does not provide a portable keyboard-release callback. This project therefore avoids FreeGLUT-only `glutKeyboardUpFunc` / `glutSpecialUpFunc` calls. It keeps key-state arrays for dispatch, clears those latches after each key event, and debounces repeated callbacks. Arrow controls are discrete key taps rather than guaranteed continuous key holds. True continuous hold-and-release input would require a non-portable platform input layer or FreeGLUT extension, which would violate the stated portability constraint.

## 4. Build and run

### 4.1 Windows — Code::Blocks + MinGW

1. Install Code::Blocks with a MinGW compiler. Use a MinGW toolchain that matches the architecture of the FreeGLUT binaries (32-bit with 32-bit, or 64-bit with 64-bit).
2. Install a FreeGLUT development package containing `GL/glut.h`, the FreeGLUT import library, and the runtime DLL. FreeGLUT is used as a GLUT-compatible implementation; the source calls only classic GLUT APIs.
3. Create a new **Empty Project** in Code::Blocks. Add every `.cpp` file from the tree and keep all `.h` files in the same project directory. Do not create one project per module.
4. Open **Project → Build options → Compiler settings → Other compiler options** and add:

   ```text
   -std=c++11
   ```

5. Under **Search directories → Compiler**, add the directory that contains the `GL` include folder. For example:

   ```text
   C:\freeglut\include
   ```

6. Under **Search directories → Linker**, add the directory containing the matching import libraries. For example:

   ```text
   C:\freeglut\lib
   ```

7. Under **Linker settings → Link libraries**, add libraries in this order:

   ```text
   freeglut
   opengl32
   glu32
   ```

   If the package uses a differently named import library, select its actual file (commonly `libfreeglut.a` or `freeglut.lib`) rather than inventing a name.
8. Copy the matching `freeglut.dll` next to the generated `.exe`, or place it in a directory already on the Windows `PATH`.
9. Build and run. Keep the application `.cpp` files together in one target so the shared algorithms and module definitions are linked exactly once.

**Common Windows errors**

| Error | Likely cause | Fix |
|---|---|---|
| `GL/glut.h: No such file` | Include path points to the wrong directory | Add the parent directory that contains the `GL` folder |
| `cannot find -lfreeglut` | Linker path/name mismatch | Point to the correct import library and use its actual library name |
| `undefined reference to glut...` | GLUT library is not linked, or link order is wrong | Add `freeglut`, then `opengl32`, then `glu32` |
| `freeglut.dll was not found` | Runtime DLL is not beside the executable or on `PATH` | Copy the matching DLL beside the `.exe` |
| `wrong architecture` / `file format not recognized` | 32/64-bit compiler and library mismatch | Install the matching architecture for both compiler and FreeGLUT |
| `undefined reference to gluOrtho2D` | GLU library is missing | Add `glu32` after `opengl32` |
| Window opens but is blank | Callback setup or runtime graphics issue | Check the build log, confirm the display callback is registered, and test a basic GLUT window |

### 4.2 Linux — g++

Install the compiler and development packages for GLUT, OpenGL, and GLU, then run from the project directory:

```bash
g++ -std=c++11 -Wall -Wextra -pedantic \
  main.cpp app.cpp transform.cpp gfx.cpp clip.cpp ui.cpp park.cpp \
  wheel.cpp train.cpp boat.cpp balloon.cpp magnet.cpp \
  -o pixel_park -lglut -lGL -lGLU
./pixel_park
```

On a distribution that uses FreeGLUT as its GLUT implementation, install the matching FreeGLUT development package. The program still calls only the classic GLUT API.

## 5. Testing checklist

Mark Pass/Fail after running the application on the target machine. Visual behaviour, timing, and input must be manually tested against the real GLUT implementation.

| Feature / test | Steps | Expected result | Pass / Fail |
|---|---|---|---|
| Menu screen | Launch application | Menu, park preview, eight selectable entries, footer hints appear | [ ] |
| Menu number keys | Press `0`, `1`, `2`, `3`, `4`, `5` separately | Correct target screen opens | [ ] |
| Menu navigation | Use Up/Down, then Enter | Highlight moves and selected item opens | [ ] |
| Menu instructions | Press `I` | Instructions and algorithm/transform mini-lab appear | [ ] |
| Menu exit | Press Esc while on menu | Application closes | [ ] |
| Global return | Open every non-menu screen and press Esc | Menu returns; game screens reset to READY | [ ] |
| Help | Press `H` twice on each screen type | Help overlay opens and closes without changing screen | [ ] |
| Day/night | Press `N` repeatedly | Sky, ground, objects, lights and text palette change | [ ] |
| Park scenery | Observe clouds, birds, visitors and fountain | Items move smoothly while scenery animation is enabled | [ ] |
| Scenery toggle | Park: press `A` twice | Scenery motion freezes and resumes | [ ] |
| Park all rides | Park: press `S` | Three stopped rides start; pressing again requests their stop | [ ] |
| Park pause | Park: press `P` while rides run, then again | Ride motion and scenery pause; prior ride motion resumes | [ ] |
| Park speed | Park: press `+`, `-` repeatedly | All speed levels stay within 1–5 | [ ] |
| Park reverse | Park: press `D` | Wheel and Train reverse after easing to a stop; Boat is unchanged | [ ] |
| Park reset | Park: press `R` | All rides return to default pose, speed 2, forward direction, STOPPED | [ ] |
| Wheel start | Wheel screen: press `S` | Rim, spokes and upright cabins rotate | [ ] |
| Wheel stop | Press `S` while running | Wheel eases to a 45-degree docking alignment without a visible jump | [ ] |
| Wheel pause | Pause while running or stopping; resume | Angle and motion state freeze exactly, then continue | [ ] |
| Wheel reverse | Press `D` while running | Wheel eases to docking point, then reverses direction | [ ] |
| Wheel speed/reset | Change levels 1–5 and press `R` | Speed changes smoothly; reset restores level 2 and default pose | [ ] |
| Train path | Observe Crazy Train | Closed joined cubic track, supports and station appear | [ ] |
| Train coaches | Start Train | Engine plus three coaches follow the track with even arc-length spacing | [ ] |
| Train orientation | Observe cars on upper/lower slopes and reverse | Cars rotate along tangent and are never upside down | [ ] |
| Train terrain | Compare uphill and downhill motion | Uphill is slower; downhill is faster; RUNNING never reaches zero speed | [ ] |
| Train stop | Press `S` while running | Train continues along track and eases to station | [ ] |
| Train reverse | Press `D` while running | Train stops at station and accelerates in reverse | [ ] |
| Train pause/reset | Pause/resume and press `R` | Exact pause is preserved; reset returns to station and STOPPED | [ ] |
| Boat start | Boat screen: press `S` | Pendulum amplitude grows gradually and swings | [ ] |
| Boat stop | Press `S` while swinging | Amplitude decays smoothly to the centre | [ ] |
| Boat safe angle | Run speed levels 1–5 | Swing remains within the configured safe angle | [ ] |
| Boat pause/reset | Pause/resume; press `R` | Swing freezes exactly; reset returns to centre and STOPPED | [ ] |
| Balloon READY | Open Balloon Pop | Rules, scoring and Enter prompt appear; timer is frozen | [ ] |
| Balloon start/timer | Press Enter and wait | 60-second timer decreases only while PLAYING | [ ] |
| Balloon movement | Press Left/Right | Launcher moves and remains inside horizontal bounds | [ ] |
| Dart cooldown | Hold/tap Space rapidly | Maximum five darts; no more than one new dart per 0.25 s | [ ] |
| Balloon scoring | Hit red, blue, gold and black balloons | +10, +15, +30 and −20 respectively; score never below zero | [ ] |
| Balloon collision | Fire through a fast/small balloon | Swept segment collision still registers a hit | [ ] |
| Balloon burst | Pop a balloon | Short burst feedback appears; one dart pops at most one balloon | [ ] |
| Balloon pause | Press `P`, wait, press `P` again | Timer, balloons and darts freeze and resume | [ ] |
| Balloon restart | Press `R` from each state | READY, 60 seconds, score 0, fresh objects | [ ] |
| Balloon game over | Allow timer to reach zero | GAMEOVER result appears and session best updates | [ ] |
| Magnet READY | Open Magnet Catch | Rules, energy, lives and Enter prompt appear | [ ] |
| Magnet movement | Use all four arrows | Magnet moves in x/y and stays within bounds | [ ] |
| Magnet field | Press Space with at least 10 energy | Field ring animates; eligible metal items are attracted | [ ] |
| Magnet energy drain | Keep field ON | Energy drains at 25 units/s and auto-switches OFF at zero | [ ] |
| Magnet recharge | Keep field OFF | Energy recharges at 15 units/s up to 100 | [ ] |
| Magnet threshold | Try switching ON below 10 energy | Field does not switch ON | [ ] |
| Magnet wood | Leave field ON near wood | Wood is not attracted or captured | [ ] |
| Magnet scoring | Capture nut, gear and steel star | +5, +10 and +25 respectively | [ ] |
| Magnet bomb | Capture iron bomb | One life is lost; score is not awarded | [ ] |
| Magnet ground | Let items fall to ground | Items are removed when they reach the ground | [ ] |
| Magnet pause | Press `P`, wait, resume | Timer, energy, items and field freeze/resume | [ ] |
| Magnet restart | Press `R` | READY, 60 seconds, 100 energy, 3 lives, score 0 | [ ] |
| Magnet game over | Lose all lives or run out of time | GAMEOVER appears and session best updates | [ ] |
| Cohen–Sutherland | Park or ride screen: press `C` | Clip rectangle appears; dim original lines and bright accepted segments are visible | [ ] |
| Line reject | Inspect the far-away short line in clipping lab | Fully outside line is rejected | [ ] |
| Line partial clip | Inspect lines crossing each window side | Intersections are computed and visible segment stays within window | [ ] |
| Sutherland–Hodgman | Inspect polygon in clipping lab | Dim original polygon and bright clipped polygon are visible | [ ] |
| Day/night clip | Toggle `N` while clipping lab is open | Clip window and results remain visible in both palettes | [ ] |
| Pixel algorithms | Open Instructions | Transform icons and iterative flood-fill sprite are visible | [ ] |
| DDA / Bresenham octants | Inspect bird strokes and use line examples in clipping lab; add test segments in `gfx` when extending | Positive, negative, steep, shallow, vertical and horizontal lines remain connected | [ ] |
| Midpoint circle symmetry | Inspect Wheel rim and round game objects | Eight-way symmetry is visible without smoothing | [ ] |
| Scan-line polygon edges | Inspect hills, boat and clipped polygon | Filled regions have no missing scanline bands | [ ] |
| Bezier track joins | Inspect all four Crazy Train joins while moving | Track is closed and tangent direction has no visible corner | [ ] |
| Resize wide | Resize window to a wide rectangle | 16:9 logical canvas remains proportional with side letterboxing | [ ] |
| Resize tall | Resize window to a tall rectangle | Canvas remains proportional with top/bottom letterboxing | [ ] |
| Resize tiny | Resize to a small non-zero window | No divide-by-zero; logical view remains proportional | [ ] |
| Input repeat | Hold a key briefly, then tap it again | Fast repeated callbacks are debounced; separate taps work | [ ] |
| Screen persistence | Start each ride, leave to menu, return | Ride state is preserved because rides are not reset on screen change | [ ] |
| Game leave reset | Start each game, leave to menu, re-enter | Game is READY with reset timer/score; session best remains | [ ] |

## 6. Algorithm map

| Algorithm / concept | File | Function | Where visible |
|---|---|---|---|
| DDA line | `gfx.cpp` | `lineDDA` | Birds, Bezier segments, polygon outline option |
| Bresenham all octants | `gfx.cpp` | `lineBresenham` | Ride supports, track rails, objects and clipping lines |
| Midpoint circle outline | `gfx.cpp` | `circleMidpoint` | Wheel rim, clipping window details, magnet field |
| Midpoint filled circle | `gfx.cpp` | `fillCircle` | Balloons, wheel hub, sun/moon and riders |
| Scan-line polygon fill | `gfx.cpp` | `scanlineFill` | Hills, clipped polygon, transform lab, train cars, boat |
| Iterative 4-connected flood fill | `gfx.cpp` | `floodFillSpriteDemo` | Instructions screen, small in-memory sprite grid |
| Cubic Bezier | `train.cpp` | `cubicPoint`, `segment`, `buildTrack` | Crazy Train's closed track and arc-length lookup |
| Homogeneous matrix operations | `transform.cpp` | `translation`, `rotation`, `scaling`, `reflection`, `shear`, `multiply`, `apply` | Instructions transform lab and ride geometry |
| Composite pivot rotation | `transform.cpp` | `pivotRotation` | Wheel spokes/cabins and Swinging Boat |
| Cohen–Sutherland line clipping | `clip.cpp` | `cohenSutherland` | `C` clipping laboratory |
| Sutherland–Hodgman polygon clipping | `clip.cpp` | `sutherlandHodgman` | `C` clipping laboratory |
| RGB day/night palette | `config.h` | `color` | All park, ride, game and UI rendering |
| Aspect-preserving viewport | `gfx.cpp` | `reshape` | All screens during window resize |
| Fixed-step timer update | `app.cpp` | `timer` | All animated rides, scenery and games |

## 7. Viva notes

### 7.1 Program flow

1. `main.cpp` initializes GLUT and creates a double-buffered RGB window.
2. `app::init()` initializes the park, ride states, games, and elapsed-time clock.
3. GLUT calls `app::display()` whenever redraw is needed. The active screen is selected from the `Screen` enum.
4. `gfx` maps a fixed 320×180 logical coordinate space to the current window viewport. The projection never changes, so resize only recalculates the letterboxed viewport.
5. `app::timer()` calculates `dt = (now - previousTime) / 1000`. It clamps `dt` to 0.05 seconds and updates only the active ride/game. It schedules the next callback with `glutTimerFunc(16, ...)`.
6. Keyboard and special-key callbacks dispatch commands to the active screen/module. Ride state is owned by each ride module; games own their score, timer, energy/lives, and object arrays.
7. `glutSwapBuffers()` displays the completed frame.

### 7.2 Raster algorithms

**DDA line:**

\[
steps=\max(|x_2-x_1|,|y_2-y_1|),\quad
x_{inc}=\frac{dx}{steps},\quad y_{inc}=\frac{dy}{steps}
\]

Start at the first point, add increments, round each coordinate, and plot one logical pixel. Using the maximum delta handles steep, shallow, positive, negative, and vertical lines.

**Bresenham line:**

Use integer error accumulation. Let `dx = abs(x2-x1)`, `dy = -abs(y2-y1)`, and signed x/y steps. At each point, compare `2*error` with `dy` and `dx` to decide which coordinate advances. No floating-point slope is required, and the signed-step version supports all octants.

**Midpoint circle:**

Start at `(x,y)=(0,r)` with decision value `d=1-r`. Increment x. If `d<0`, update `d += 2x+1`; otherwise decrement y and update `d += 2(x-y)+1`. Plot the eight symmetric points. For a filled circle, draw horizontal spans between symmetric x-extents.

**Scan-line polygon fill:**

For every integer y scanline, find intersections with edges that cross the scanline using a half-open edge rule. Sort the x-intersections and fill pairs `[x0,x1]`, `[x2,x3]`, etc. Horizontal edges are excluded from intersection counting to avoid double hits at vertices.

**Flood fill:**

The demo uses a small integer sprite grid. A vector acts as a queue; each popped cell is tested, recoloured, and its left/right/up/down neighbours are enqueued. There is no recursion, so stack overflow is avoided. Only cells with the target value are changed.

**Cubic Bezier:**

\[
B(t)=(1-t)^3P_0+3(1-t)^2tP_1+3(1-t)t^2P_2+t^3P_3,
\quad 0\leq t\leq1
\]

Crazy Train samples joined cubic segments. At each anchor, the previous segment's endpoint derivative equals the next segment's start derivative because both use the same tangent vector. The lookup table stores cumulative sample distance; cars query positions at fixed distance offsets, giving approximately even spacing.

### 7.3 Transformations

A 2D point is represented in homogeneous form as `[x, y, 1]^T`. A 3×3 matrix multiplies it to produce the transformed point.

- Translation adds `tx` and `ty` using the last column.
- Rotation uses `cos(θ)` and `sin(θ)`.
- Scaling multiplies x and y by separate factors.
- Reflection changes the sign of one axis.
- Shear adds a proportion of one coordinate to the other.
- Pivot rotation is `T(px,py) × R(θ) × T(-px,-py)`: move pivot to origin, rotate, then move it back.

The code transforms object vertices on the CPU and passes those final vertices to the raster/fill algorithms. It does not use `glTranslate`, `glRotate`, or `glScale`.

### 7.4 Clipping

**Cohen–Sutherland:** assign each endpoint an outcode (left, right, bottom, top). If both outcodes are zero, accept. If their bitwise AND is non-zero, reject. Otherwise intersect the line with one boundary indicated by the outside endpoint and repeat.

**Sutherland–Hodgman:** clip a polygon successively against left, right, bottom, and top boundaries. For every edge, compare previous/current inside states and append an intersection when the edge crosses a boundary. Append current vertices only when inside.

### 7.5 Animation and state machines

- Ride motion has `STOPPED`, `RUNNING`, `STOPPING`, and `PAUSED` states.
- A speed level selects a target speed. The current speed approaches the target using a delta-time-based easing step.
- Pause stores the prior motion state and does not update angle, distance, phase, speed, or amplitude; resume restores that exact state.
- Wheel stop chooses the next cabin docking angle. Train stop chooses the next station along its direction. Boat stop decays swing amplitude to the centre.
- Game state uses `READY`, `PLAYING`, `GAME_PAUSED`, and `GAMEOVER`. The 60-second timer is decremented only during `PLAYING`.

### 7.6 Likely viva questions

**Q1. Why use a logical 320×180 canvas?**  
It keeps pixel coordinates and object geometry simple. A viewport with the same aspect ratio scales the scene without stretching; leftover window area becomes letterboxing.

**Q2. Why double buffering?**  
The program draws a complete frame into the back buffer and swaps it to the screen. This avoids showing partially rendered frames.

**Q3. Why is Bresenham efficient?**  
It uses integer error updates rather than repeatedly evaluating a floating-point line equation.

**Q4. Why use eight-way symmetry in a circle algorithm?**  
A circle is symmetric across its axes and diagonals. One calculated point yields eight equivalent points.

**Q5. What is the difference between flood fill and boundary fill?**  
Flood fill replaces a connected region matching a target interior colour. Boundary fill expands until a specified boundary colour is reached. This project implements the requested iterative 4-connected flood fill.

**Q6. Why use homogeneous coordinates?**  
They allow translation, rotation, scaling, reflection, and shear to be represented by 3×3 matrices and composed with matrix multiplication.

**Q7. Why is pivot rotation a composite transform?**  
A standard rotation is around the origin. To rotate around an arbitrary pivot, translate the pivot to the origin, rotate, then translate back.

**Q8. What does C1 continuity mean for the train track?**  
The first derivatives at the join are equal. The curve position and tangent direction are continuous at the segment boundary, so the train does not make a sharp tangent change there.

**Q9. Why use an arc-length lookup table for coaches?**  
Equal parameter differences on a Bezier curve do not correspond to equal physical distances. Cumulative arc length gives more uniform coach spacing.

**Q10. What prevents balloon tunnelling?**  
The dart's previous and current tip positions form a swept segment. The code finds the closest point on that segment to the balloon centre and checks its distance against the combined radius.

**Q11. Why clamp delta time?**  
A long pause or a delayed frame could otherwise produce a huge movement step. Clamping limits sudden jumps after a stall.

**Q12. Why is the magnet field energy-based?**  
The field drains energy while ON and recharges while OFF. The minimum activation threshold and auto-OFF condition make the resource rule explicit and testable.

**Q13. Why does leaving a game reset its run?**  
A new visit starts from READY with a clean timer and score, while session-best is stored separately and remains available.

**Q14. Why are GLUT keyboard arrows discrete taps?**  
Classic GLUT has no portable keyboard-release callback. To avoid using FreeGLUT-only functions, this project dispatches debounced key-down events as movement impulses. Continuous key-held semantics need an extension or platform-specific input layer.

## 8. Acceptance audit

This is a source-level audit. “Implemented” means the code path and function are present; “Needs manual test” means behaviour must still be observed on the target OpenGL/GLUT installation. The audit does not claim a runtime test was performed.

| Requirement group | File / function | Status |
|---|---|---|
| C++11, fixed-function OpenGL, GLUT core callbacks | `main.cpp`, all `.cpp` modules | Implemented; needs manual test |
| No engines, external assets, shaders or APIs | Entire project tree | Implemented |
| Include order (`cstdlib` before `GL/glut.h`) | `main.cpp`, `gfx.cpp`, `app.cpp` | Implemented |
| Logical 320×180 canvas and 1280×720 window | `config.h`, `main.cpp` | Implemented |
| Double buffering and `gluOrtho2D` | `main.cpp`, `gfx.cpp::reshape` | Implemented |
| Aspect-preserving letterboxing | `gfx.cpp::reshape` | Implemented; needs resize test |
| Square pixel, filled rectangles and scanline spans | `gfx.cpp::putPixel`, `fillRect`, `scanlineFill` | Implemented |
| DDA and all-octant Bresenham | `gfx.cpp::lineDDA`, `lineBresenham` | Implemented |
| Midpoint outline/filled circles | `gfx.cpp::circleMidpoint`, `fillCircle` | Implemented |
| Scan-line polygon fill | `gfx.cpp::scanlineFill` | Implemented |
| Iterative 4-connected flood fill | `gfx.cpp::floodFillSpriteDemo` | Implemented; visible in Instructions |
| 3×3 transformations | `transform.cpp` | Implemented; visible in Instructions and rides |
| CPU vertex transforms before rasterization | `wheel.cpp`, `train.cpp`, `boat.cpp` | Implemented |
| Cohen–Sutherland and Sutherland–Hodgman | `clip.cpp` | Implemented; needs visual test |
| Cubic Bezier and C1 train joins | `train.cpp::segment`, `cubicPoint` | Implemented; needs visual test |
| RGB day/night palette | `config.h::color` | Implemented; needs visual test |
| All required application screens | `app.cpp::display` | Implemented; needs manual navigation test |
| Menu number and arrow navigation | `app.cpp::keyboard`, `special` | Implemented; needs manual test |
| Help, day/night, escape behaviour | `app.cpp::keyboard` | Implemented; needs manual test |
| Frame-rate-independent timer and clamped dt | `app.cpp::timer` | Implemented; needs timing test |
| Key-repeat debounce and screen key reset | `app.cpp::acceptKey`, `clearKeys` | Implemented; key-up limitation documented |
| Persistent Wheel state and docking stop | `wheel.cpp` | Implemented; needs motion test |
| Train arc-length spacing, tangent rotation, station stop | `train.cpp` | Implemented; needs motion test |
| Swinging Boat amplitude build/decay | `boat.cpp` | Implemented; needs motion test |
| Game READY/PLAYING/PAUSED/GAMEOVER state | `balloon.cpp`, `magnet.cpp` | Implemented; needs game test |
| Balloon values, cooldown, five-dart cap, swept hit | `balloon.cpp` | Implemented; needs collision/scoring test |
| Magnet energy, item rules, lives and capture | `magnet.cpp` | Implemented; needs resource/collision test |
| Game reset on leave; best score retained | `app.cpp::changeScreen`, game `leave` | Implemented; needs navigation test |
| Header/source declaration and definition consistency | All module `.h` / `.cpp` pairs; project stub-link check | Implemented at source/link level |
| Required include ordering | All files that include `GL/glut.h` | Implemented (`cstdlib` precedes GLUT) |
| No TODOs, stubs, placeholders or omitted source | All `.h` / `.cpp` files | Implemented; source scan clear |
| Key dispatch conflicts | `app.cpp::keyboard`, `special` | No conflicting action assignments identified; needs manual input test |
| All requested project files delivered | Project tree and `SOURCE_LISTING.md` | Implemented |
| README setup, controls, algorithm map, viva notes | `README.md` | Implemented |
| Build and visual runtime on target machine | Actual FreeGLUT/OpenGL/GLU installation | Needs manual test |
