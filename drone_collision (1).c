#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <float.h>

typedef struct { int id; float x, y, z; } Drone;

#define GET(base, i) ((base) + (i))

float dist(Drone *a, Drone *b) {
    float dx = a->x - b->x, dy = a->y - b->y, dz = a->z - b->z;
    return sqrtf(dx*dx + dy*dy + dz*dz);
}

int cmp_x(const void *a, const void *b) {
    return (((Drone*)a)->x > ((Drone*)b)->x) - (((Drone*)a)->x < ((Drone*)b)->x);
}
int cmp_y(const void *a, const void *b) {
    return (*(Drone**)a)->y > (*(Drone**)b)->y ? 1 : -1;
}

float  best_dist;
Drone *best_a, *best_b;

void brute(Drone *base, int n) {
    for (int i = 0; i < n-1; i++)
        for (int j = i+1; j < n; j++) {
            float d = dist(GET(base,i), GET(base,j));
            if (d < best_dist) { best_dist = d; best_a = GET(base,i); best_b = GET(base,j); }
        }
}

void closest(Drone *base, int n) {
    if (n <= 8) { brute(base, n); return; }

    int   mid   = n / 2;
    float x_mid = GET(base, mid)->x;

    closest(base,           mid    );
    closest(GET(base, mid), n - mid);

    float delta = best_dist;
    Drone **bande = malloc(n * sizeof(Drone*));
    int nb = 0;

    for (int i = 0; i < n; i++) {
        Drone *d = GET(base, i);
        if (fabsf(d->x - x_mid) < delta)
            *(GET(bande, nb++)) = d;
    }
    qsort(bande, nb, sizeof(Drone*), cmp_y);

    for (int i = 0; i < nb-1; i++) {
        Drone *di = *(GET(bande, i));
        for (int j = i+1; j < nb; j++) {
            Drone *dj = *(GET(bande, j));
            if (dj->y - di->y >= delta) break;
            float d = dist(di, dj);
            if (d < best_dist) { best_dist = d; best_a = di; best_b = dj; }
        }
    }
    free(bande);
}

int main(void) {
    const int N = 10000;
    Drone *essaim = malloc(N * sizeof(Drone));
    srand(42);
    for (int i = 0; i < N; i++) {
        Drone *d = GET(essaim, i);
        d->id = i+1;
        d->x = (float)(rand() % 100000) / 100.0f;
        d->y = (float)(rand() % 100000) / 100.0f;
        d->z = (float)(rand() %  50000) / 100.0f;
    }

    qsort(essaim, N, sizeof(Drone), cmp_x);
    best_dist = FLT_MAX;
    closest(essaim, N);

    printf("Drone %d et Drone %d — distance : %.4f m\n", best_a->id, best_b->id, best_dist);
    free(essaim);
    return 0;
}
