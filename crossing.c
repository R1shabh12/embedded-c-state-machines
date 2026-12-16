/* Desktop-only crossing simulation. One tick represents 10 ms. */
#include <assert.h>
#include <stdio.h>
#include <stdbool.h>

enum state { GREEN, AMBER, WALK, ALL_RED };
typedef struct { enum state state; unsigned elapsed, stable; bool down, pending; } Crossing;

static const unsigned duration[] = {300, 100, 400, 100};

static void tick(Crossing *c, bool raw)
{
    if (raw == c->down) c->stable = 0;
    else if (++c->stable == 3) {
        c->stable = 0;
        c->down = raw;
        if (raw) c->pending = true;
    }
    ++c->elapsed;
    if (c->elapsed < duration[c->state]) return;
    if (c->state == GREEN && !c->pending) {
        c->elapsed = duration[GREEN];
        return;
    }
    if (c->state == GREEN) c->pending = false;
    c->state = (enum state)((c->state + 1) % 4);
    c->elapsed = 0;
}

static void ticks(Crossing *c, unsigned count, bool raw)
{
    for (unsigned i = 0; i < count; ++i) tick(c, raw);
}

static void check(void)
{
    Crossing c = {0};
    ticks(&c, 400, false);
    assert(c.state == GREEN);
    ticks(&c, 2, true); tick(&c, false);
    assert(!c.pending && c.state == GREEN);
    ticks(&c, 3, true);
    assert(c.state == AMBER);
    ticks(&c, 99, true); assert(c.state == AMBER);
    tick(&c, true); assert(c.state == WALK);
    ticks(&c, 400, true); assert(c.state == ALL_RED);
    ticks(&c, 100, true); assert(c.state == GREEN);
    ticks(&c, 900, true); assert(c.state == GREEN && !c.pending);
}

int main(void)
{
    static const char *names[] = {"GREEN", "AMBER", "WALK", "ALL_RED"};
    Crossing c = {0};
    check();
    puts("Debounce, state timing and held-button checks passed.");
    printf("%5d ms  %s\n", 0, names[c.state]);
    for (unsigned step = 1; step <= 1200; ++step) {
        enum state previous = c.state;
        tick(&c, step >= 400 && step < 430);
        if (previous != c.state) printf("%5u ms  %s\n", step*10, names[c.state]);
    }
}
