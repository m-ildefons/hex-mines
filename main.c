#include "raylib.h"

#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>


const int width = 800;
const int height = 640;
const int size = 7;
const int scale = 24;
const int mine_percentage = 20;
int mines = 0;
int flags = 0;
bool lost = false;
bool win = false;

typedef struct {
  int q;
  int r;
  int s;
} coords;

typedef struct {
  bool mine;
  bool open;
  bool flag;
} state;

typedef struct {
  Vector2 pos;
  state s;
  coords c;
  int n;
} cell;

Color n_to_c(int n) {
  switch (n) {
    case 1: return LIME;
    case 2: return GREEN;
    case 3: return YELLOW;
    case 4: return GOLD;
    case 5: return ORANGE;
    case 6: return PINK;
    default: return LIGHTGRAY;
  }
}

void draw_cell(cell *c, int s) {
  if (lost) {
    if (c->s.mine) {
      DrawPoly(c->pos, 6, scale, 30, RED);
      DrawText(TextFormat("M"), c->pos.x - scale / 4, c->pos.y - scale / 4, scale / 2, BLACK);
    } else if (c->s.open) {
      DrawPoly(c->pos, 6, scale, 30, n_to_c(c->n));
      DrawText(TextFormat("%d", c->n), c->pos.x - scale / 4, c->pos.y - scale / 4, scale / 2, BLACK);
    } else if (c->s.flag) {
      if(c->s.mine) {
        DrawPoly(c->pos, 6, scale, 30, GRAY);
        DrawText(TextFormat("F"), c->pos.x - scale / 4, c->pos.y - scale / 4, scale / 2, BLACK);
      } else {
        DrawPoly(c->pos, 6, scale, 30, GRAY);
        DrawText(TextFormat("X"), c->pos.x - scale / 4, c->pos.y - scale / 4, scale / 2, BLACK);
      }
    } else {
      DrawPoly(c->pos, 6, scale, 30, GRAY);
    }
    return;
  }

  if (c->s.flag) {
    DrawPoly(c->pos, 6, scale, 30, GRAY);
    DrawText(TextFormat("F"), c->pos.x - scale / 4, c->pos.y - scale / 4, scale / 2, BLACK);
    return;
  }

  if (c->s.open) {
    DrawPoly(c->pos, 6, scale, 30, c->s.mine ? RED : n_to_c(c->n));
    c->s.mine
      ? DrawText(TextFormat("M"), c->pos.x - scale / 4, c->pos.y - scale / 4, scale / 2, BLACK)
      : DrawText(TextFormat("%d", c->n), c->pos.x - scale / 4, c->pos.y - scale / 4, scale / 2, BLACK);
    return;
  }

  DrawPoly(c->pos, 6, scale, 30, GRAY);
  // DrawText(TextFormat("%d", c->s.mine), c->pos.x - scale / 4, c->pos.y - scale / 4, scale / 2, BLACK);
}

int to_idx(int q, int r) {
  int s = -q -r;
  if (s >= -size && s <= size) {
    int Q = q + size;
    int R = q < 0 ? r + size + q : r + size;
    int idx = Q * (2 * size + 1 ) + R;
    return idx;
  }
  return -1;
}

int closest_idx(cell *board, Vector2 pos) {
  for (int q = -size; q <= size; q++) {
    for (int r = -size; r <= size; r++) {
      int idx = to_idx(q, r);
      if (idx >= 0) {
        float dx = board[idx].pos.x - pos.x;
        float dy = board[idx].pos.y - pos.y;
        float d = sqrt(dx * dx + dy * dy);
        if (d < scale) {
          return idx;
        }
      }
    }
  }
  return -1;
}

void open_cell(cell *board, int idx) {
  if (idx >= 0) {
    if (!board[idx].s.flag) {
      board[idx].s.open = true;
    }
    if (board[idx].s.mine) {
      return;
    }

    // count neighboring mines and number of flagged neighboring mines
    int n = 0;
    int flagged = 0;
    for (int dq = -1; dq <= 1; dq++) {
      for (int dr = -1; dr <= 1; dr++) {
        if (dq == 0 && dr == 0) {
          continue;
        }

        int ds = -dq -dr;
        if (ds < -1 || ds > 1) {
          continue;
        }

        int nq = board[idx].c.q + dq;
        int nr = board[idx].c.r + dr;
        if (nq < -size || nq > size || nr < -size || nq > size) {
          continue;
        }

        int nidx = to_idx(nq, nr);
        if (nidx >= 0) {
          if (board[nidx].s.mine) {
            n++;
            if (board[nidx].s.flag) {
              flagged++;
            }
          }
        }
      }
    }

    // if all neighoring mines are flagged, open all remaining neighbors too.
    if (n == flagged) {
      for (int dq = -1; dq <= 1; dq++) {
        for (int dr = -1; dr <= 1; dr++) {
          if (dq == 0 && dr == 0) {
            continue;
          }

          int ds = -dq -dr;
          if (ds < -1 || ds > 1) {
            continue;
          }

          int nq = board[idx].c.q + dq;
          int nr = board[idx].c.r + dr;
          if (nq < -size || nq > size || nr < -size || nq > size) {
            continue;
          }

          int nidx = to_idx(nq, nr);
          if (nidx >= 0 && !board[nidx].s.open) {
            open_cell(board, nidx);
          }
        }
      }
    }

    board[idx].n = n;
  }
}

void init_board(cell *board) {
  lost = false;
  win = false;
  mines = 0;
  flags = 0;

  for (int q = -size; q <= size; q++) {
    for (int r = -size; r <= size; r++) {
      int s = -q -r;
      bool mine = false;
      int idx = to_idx(q, r);
      if (idx >= 0) {
        if ((rand() % (100 / mine_percentage)) == 1) {
          mine = true;
          mines++;
        }
        board[idx] = (cell) {
          (Vector2) {width / 2 - s * scale + q * scale, height / 2  - q * scale - s * scale + r * 0.7 * scale},
          (state) {mine, false, false},
          (coords) {q, r, s},
          idx
        };
      }
    }
  }
}

void draw_board(cell *board) {
  for (int q = -size; q <= size; q++) {
    for (int r = -size; r <= size; r++) {
      int idx = to_idx(q, r);
      if (idx >= 0) {
        draw_cell(&board[idx], scale);
        // DrawText(TextFormat("%d", board[idx].c.q), board[idx].pos.x - 12, board[idx].pos.y - 24, 15, DARKGREEN);
        // DrawText(TextFormat("%d", board[idx].c.r), board[idx].pos.x + 18, board[idx].pos.y - 6, 15, DARKBLUE);
        // DrawText(TextFormat("%d", board[idx].c.s), board[idx].pos.x - 12, board[idx].pos.y + 12, 15, MAROON);
      }
    }
  }
}

void check_win(cell *board) {
  win = true;
  for (int q = -size; q <= size; q++) {
    for (int r = -size; r <= size; r++) {
      int idx = to_idx(q, r);
      if (idx >= 0) {
        if (!board[idx].s.flag && !board[idx].s.open) {
          win = false;
        }
      }
    }
  }
}

void toggle_flag(cell *board, int idx) {
  if (idx >= 0) {
    if (board[idx].s.flag) {
      board[idx].s.flag = false;
      flags--;
    } else if (flags < mines) {
      board[idx].s.flag = true;
      flags++;
    }
  }
}

int main(void) {
  srand(time(NULL));

  Vector2 pos;

  cell *board = (cell *) calloc((2 * size + 1) * (2 * size + 1), sizeof(cell));
  init_board(board);

  InitWindow(width, height, "raylib [core] example - basic window");
  SetTargetFPS(60);

  while (!WindowShouldClose()) {
    BeginDrawing();
      ClearBackground(RAYWHITE);

      if (lost) {
        if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
          init_board(board);
        }
      } else {
        if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
          pos = GetMousePosition();
          int idx = closest_idx(board, pos);
          if (idx >= 0) {
            if (!board[idx].s.flag) {
              if (board[idx].s.mine) {
                lost = true;
              }
              open_cell(board, idx);
            }
          }
        } else if (IsMouseButtonPressed(MOUSE_BUTTON_RIGHT)) {
          pos = GetMousePosition();
          int idx = closest_idx(board, pos);
          if (idx >= 0 && !board[idx].s.open) {
            toggle_flag(board, idx);
          }
        }
      }

      check_win(board);
      draw_board(board);
      DrawText(TextFormat("%d / %d mines", flags, mines), 20, 20, 20, DARKGREEN);
      if (lost) {
        DrawText(TextFormat("GAME OVER"), width / 2 - 280, height / 2 - 50, 100, MAROON);
      } else if (win) {
        DrawText(TextFormat("GAME WON"), width / 2 - 280, height / 2 - 50, 100, DARKGREEN);
      }
    EndDrawing();
  }

  CloseWindow();

  return 0;
}
