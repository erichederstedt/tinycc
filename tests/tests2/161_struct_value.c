#include <stdio.h>

#define Arr(type, n) struct { type data[n]; int length; }

typedef struct { int x; } Point;
struct Pair { Point p[2]; };

static Point second(struct Pair pair)
{
    struct { int x; } result = pair.p[1];
    return result;
}

static struct Pair *set_first(struct Pair *pair)
{
    struct { Point p[2]; } *view = pair;
    view->p[0].x = 5;
    return view;
}

static int pointer_expr(int pick)
{
    struct Pair pairs[3] = {0};
    struct Pair *first = pairs;
    struct { Point p[2]; } *last = &pairs[2];

    (pick ? first : last)->p[0].x = 7;
    return first == last || last != &pairs[2] || first >= last
        || last - first != 2 || first - last != -2
        || pairs[pick ? 0 : 2].p[0].x != 7;
}

int main(void)
{
    Arr(int, 5) a = {{5}, 1};
    Arr(int, 5) b = a;
    struct { struct { int x; } p[2]; } pair = {{{1}, {2}}};
    struct Pair pairs[] = {pair};
    Point p = second(pair);

    a.data[0] = 0;
    printf("%d %d %d %d\n", b.data[0], b.length, p.x, pairs[0].p[0].x);
    printf("%d\n", __builtin_types_compatible_p(typeof(a), typeof(b)));
    set_first(&pair)->p[1].x = 6;
    printf("%d %d\n", pair.p[0].x, pair.p[1].x);
    printf("%d %d\n", pointer_expr(0), pointer_expr(1));
    return 0;
}
