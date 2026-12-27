# Universe Sim

A browser universe sandbox written in one C file, compiled to a single HTML page with Emscripten and drawn with WebGL.
Matter starts at a point, spreads into a cosmic web, clumps, heats up and forms stars and black holes.

It is a visual toy model, not a physically accurate simulation. [CHECKLIST.md](versions/v4/CHECKLIST.md) lists what is done, partial and missing.

![Overview](docs/screenshots/v3v4-overview.png)

## Run

Open `versions/v4/index.html` (or any other version) in a browser with WebGL. No server or install is needed.

## Build

Needs the [Emscripten SDK](https://emscripten.org/docs/getting_started/downloads.html).

```sh
cd versions/v4
emcc universe.c -O3 -sSINGLE_FILE=1 -o index.html
```

## Controls

- **Big Bang** restarts the universe. **Pause**, **Speed** (1x to 32x) and **Reset view** do what they say.
- **Black hole**, **White hole**, **Wormhole** toggle each object. Drag an object to move it.
- **Particle ejector** lets you paint new matter (v2 onwards).
- Scroll to zoom. The **☰** button hides the menu (v3 onwards).

## Versions

Each version has its own folder and a matching git tag.

| Folder | Main change |
|------|-------------|
| [`v1`](versions/v1) | Flat 2D cosmic web with 120k parcels |
| [`v2`](versions/v2) | Particle ejector and parcel-count selector (up to 1.2M) |
| [`v3`](versions/v3) | New menu, stars, planets and collisions |
| [`v4`](versions/v4) | Simpler merge-or-bounce collisions, new counters for mergers and reborn stars (experimental) |

## Screenshots

### v3 / v4

| | |
|---|---|
| ![Stars and black holes](docs/screenshots/v3v4-stars.png) | ![Star with planets](docs/screenshots/v3v4-planets.png) |
| ![Black hole](docs/screenshots/v3v4-blackhole.png) | ![Wormhole](docs/screenshots/v3v4-wormhole.png) |

### v2

| | |
|---|---|
| ![Cosmic web](docs/screenshots/v2-web.png) | ![Black and white holes](docs/screenshots/v2-holes.png) |
| ![Star clusters](docs/screenshots/v2-clusters.png) | ![Stars](docs/screenshots/v2-stars.png) |

### v1

| | |
|---|---|
| ![Cosmic web](docs/screenshots/v1-web.png) | ![Halos](docs/screenshots/v1-halos.png) |
| ![Wormhole](docs/screenshots/v1-wormhole.png) | |
