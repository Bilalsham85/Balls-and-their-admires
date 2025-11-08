#include "raylib.h"
#include <stdio.h>
#include <stdlib.h>
#include <sys/types.h>

#define WIDTH 400
#define HEIGHT 400
#define TITLE "Balls and their admirers"
#define BALL_COUNT 100
#define FPS 60
#define VEL_MAX 5
#define RADIUS_MAX 20
#define RADIUS_MIN 5

Color COLORS[] = {
    LIGHTGRAY, GRAY,   DARKGRAY, YELLOW,     GOLD,      ORANGE,  PINK,
    RED,       MAROON, GREEN,    LIME,       DARKGREEN, SKYBLUE, BLUE,
    DARKBLUE,  PURPLE, VIOLET,   DARKPURPLE, BEIGE,     BROWN,   DARKBROWN,
};

typedef struct Ball {
  int posx, posy;
  int velx, vely;
  int radius;
  Color color;
  struct Ball *follows; // who this ball follows
} Ball;

Ball balls[BALL_COUNT];

/* -------------------------------------------------------------------------- */
Ball *init_ball_random(Ball *p, size_t self_idx) {
  // Purpose: Return a uniformly distributed integer in the
  // closed range [loInclusive, hiInclusive].
  int colors_count = sizeof(COLORS) / sizeof(COLORS[0]);

  p->posx = rand() % WIDTH; // gives a remainder in [0, range-1]
  p->posy = rand() % HEIGHT;

  do { // ensure velocity is not (0,0)
    p->velx = (rand() % (2 * VEL_MAX + 1)) - VEL_MAX;
    // rand() % (2 * VEL_MAX + 1) gives a number between 0 and 2*VEL_MAX
    // inclusive. Subtracting VEL_MAX shifts that to the range [-VEL_MAX,
    // +VEL_MAX]
    p->vely = (rand() % (2 * VEL_MAX + 1)) - VEL_MAX;

  } while (
      p->velx == 0 &&
      p->vely ==
          0); // if That means if both velx and vely come out as zero (so the
              // ball wouldn’t move), it repeats until the ball has some motion.

  p->radius =
      RADIUS_MIN +
      rand() %
          (RADIUS_MAX - RADIUS_MIN +
           1); // Picks an integer radius uniformly from the inclusive range
  p->color = COLORS[rand() % colors_count]; // Chooses a random index in
                                            // COLORS[] and assigns that color.
  // Picks a random leader for this ball, but never itself.
  size_t leader_idx;
  do {
    leader_idx = rand() % BALL_COUNT;
  } while (leader_idx == self_idx); // to avoid that the ball follow it self
  p->follows = &balls[leader_idx]; // Sets p->follows to point at the chosen
                                   // ball inside the global balls[]

  return p;
}

/* -------------------------------------------------------------------------- */
// Generate all balls with random properties and with random leader
void init_balls_random() {
  for (size_t i = 0; i < BALL_COUNT; ++i)
    init_ball_random(&balls[i], i);
}

/* -------------------------------------------------------------------------- */
Ball *draw_ball(Ball *p) {
  DrawCircle(p->posx, p->posy, p->radius, p->color);
  return p;
}

/* -------------------------------------------------------------------------- */
Ball *update_pos(Ball *p) {
  p->posx = (WIDTH + p->posx + p->velx) % WIDTH;
  p->posy = (HEIGHT + p->posy + p->vely) % HEIGHT;
  return p;
}

/* -------------------------------------------------------------------------- */
Ball *update_vel_for_following(Ball *p) {
  int errx = p->follows->posx - p->posx;
  int erry = p->follows->posy - p->posy;
  p->velx = errx > 0 ? 1 : -1;
  p->vely = erry > 0 ? 1 : -1;
  return p;
}

/* -------------------------------------------------------------------------- */
void update_elements() {
  for (size_t i = 0; i < BALL_COUNT; ++i)
    draw_ball(update_pos(update_vel_for_following(&balls[i])));
}

/* -------------------------------------------------------------------------- */
int main() {
  InitWindow(WIDTH, HEIGHT, TITLE);
  SetTargetFPS(FPS);
  init_balls_random();

  while (!WindowShouldClose()) {
    BeginDrawing();
    ClearBackground(RAYWHITE);
    update_elements();
    EndDrawing();
  }
  CloseWindow();
  return 0;
}
