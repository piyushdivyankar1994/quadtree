#include <stdio.h>
#include <stdlib.h>

typedef struct {
  float x;
  float y;
} Point;

typedef struct {
  Point pos;
  int data;
} Node;

typedef struct Quad Quad;

struct Quad {
  Point topLeft;
  Point bottomRight;

  Node *node;

  Quad *topLeftTree;
  Quad *topRightTree;
  Quad *bottomLeftTree;
  Quad *bottomRightTree;
};

Point create_point(int x, int y) {
  Point new = {x, y};
  return new;
}

Quad *quad_create(float tLx, float tLy, float tRx, float tRy) {
  Quad *r = malloc(sizeof(Quad));
  *r = (Quad){.topLeft = {tLx, tLy},
              .bottomRight = {tRx, tRy},
              .topLeftTree = NULL,
              .topRightTree = NULL,
              .bottomRightTree = NULL,
              .bottomLeftTree = NULL};
  return r;
}

void quad_insert(Quad *quad, Node *node);
Node *quad_search(Quad *quad, Point p);
int quad_in_boundary(Quad *quad, Point p); // 0 if false;
//

static void insert_into_subtree(Quad *quad, Node *node, float vert,
                                float horz) {
  if (node->pos.x <= vert) {
    if (node->pos.y <= horz) {
      if (quad->topLeftTree == NULL)
        quad->topLeftTree =
            quad_create(quad->topLeft.x, quad->topLeft.y, vert, horz);
      quad_insert(quad->topLeftTree, node);
    } else {
      if (quad->bottomLeftTree == NULL)
        quad->bottomLeftTree =
            quad_create(quad->topLeft.x, horz, vert, quad->bottomRight.y);
      quad_insert(quad->bottomLeftTree, node);
    }
  } else {
    if (node->pos.y <= horz) {
      if (quad->topRightTree == NULL)
        quad->topRightTree =
            quad_create(vert, quad->topLeft.y, quad->bottomRight.x, horz);
      quad_insert(quad->topRightTree, node);
    } else {
      if (quad->bottomRightTree == NULL)
        quad->bottomRightTree =
            quad_create(vert, horz, quad->bottomRight.x, quad->bottomRight.y);
      quad_insert(quad->bottomRightTree, node);
    }
  }
}

void quad_insert(Quad *quad, Node *node) {
  if (node == NULL)
    return;
  if (quad_in_boundary(quad, node->pos) == 0)
    return;

  if (quad->node == NULL && quad->topLeftTree == NULL) {
    quad->node = node;
    return;
  }
  if (quad->node != NULL && quad->node->pos.x == node->pos.x &&
      quad->node->pos.y == node->pos.y) {
    quad->node = node;
    return;
  }

  float vert = (quad->bottomRight.x + quad->topLeft.x) / 2;
  float horz = (quad->bottomRight.y + quad->topLeft.y) / 2;

  if (quad->node != NULL) {
    Node *existing = quad->node;
    quad->node = NULL;
    insert_into_subtree(quad, existing, vert, horz);
  }
  insert_into_subtree(quad, node, vert, horz);
};

int quad_in_boundary(Quad *quad, Point p) {
  if (quad->topLeft.x <= p.x && quad->bottomRight.x >= p.x &&
      quad->topLeft.y <= p.y && quad->bottomRight.y >= p.y)
    return 1;
  return 0;
};
