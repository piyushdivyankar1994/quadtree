# Quadtree Visualizer

A quadtree data structure implementation in C with an interactive visual renderer built using Raylib.

![Language](https://img.shields.io/badge/language-C11-blue)
![Graphics](https://img.shields.io/badge/graphics-Raylib-green)

## What is a Quadtree?

A quadtree is a spatial partitioning data structure that recursively divides 2D space into four equal quadrants. It is commonly used for collision detection, spatial indexing, and range queries.

## Project Structure

```
├── quad.c                 Core quadtree data structure
├── graph.c                Interactive visualizer using Raylib
└── compile_flags.txt      Compiler flags for LSP/build
```

## Features

- **Insert** points into a 2D space and watch it subdivide in real time
- **Interactive visualization** — click anywhere in the window to add points
- Recursive spatial partitioning into four quadrants

## Prerequisites

- GCC (or any C11-compatible compiler)
- [Raylib](https://www.raylib.com/) — install via Homebrew:
  ```bash
  brew install raylib
  ```

## Build & Run

```bash
gcc -std=c11 \
  -I/opt/homebrew/opt/raylib/include \
  -L/opt/homebrew/opt/raylib/lib \
  graph.c -o graph -lraylib

./graph
```

## Usage

- **Left Click** — Insert a point at the mouse position
- The quadtree subdivides automatically as more points are added

## API

| Function | Description |
|---|---|
| `quad_create(tLx, tLy, bRx, bRy)` | Create a quadtree with given boundaries |
| `quad_insert(quad, node)` | Insert a node into the quadtree |
| `quad_in_boundary(quad, point)` | Check if a point lies within a quadrant |
