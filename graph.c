#include "quad.c"
#include "raylib.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void draw_quad(Quad *quad) {
  if (quad == NULL)
    return;

  int width = quad->bottomRight.x - quad->topLeft.x;
  int height = quad->bottomRight.y - quad->topLeft.y;
  DrawRectangleLines(quad->topLeft.x, quad->topLeft.y, width, height, BLACK);

  if (quad->node != NULL)
    DrawCircle(quad->node->pos.x, quad->node->pos.y, 4, RED);
  draw_quad(quad->topLeftTree);
  draw_quad(quad->topRightTree);
  draw_quad(quad->bottomLeftTree);
  draw_quad(quad->bottomRightTree);
}

int main() {
  InitWindow(800, 600, "Quad Tree Visualizer");
  int w = 800, h = 600;
  Quad *quad = quad_create(0, 0, w, h);
  while (!WindowShouldClose()) {
    if (IsKeyPressed(KEY_R)) {
    }
    if (IsMouseButtonPressed(MOUSE_LEFT_BUTTON)) {
      Vector2 pos = GetMousePosition();
      Node *new_node = malloc(sizeof(Node));
      new_node->pos = (Point){pos.x, pos.y};
      quad_insert(quad, new_node);
    }
    BeginDrawing();
    ClearBackground(RAYWHITE);
    draw_quad(quad);
    EndDrawing();
  }

  CloseWindow();
  return 0;
}
