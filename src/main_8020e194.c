#include <common.h>

extern "C" {

typedef struct Vec {
    f32 x, y, z;
} Vec;

s32 func_8020e194(const Vec *tri, const Vec *pt, s32 useX, s32 useY, s32 useZ);

s32 func_8020e194(const Vec *tri, const Vec *pt, s32 useX, s32 useY, s32 useZ) {
    if ((!useX && !useY) || (!useX && !useZ) || (!useY && !useZ) || (!useX && !useY && !useZ)) {
        return 0;
    }

    f32 x1, y1, x2, y2, x3, y3, px, py;
    s32 count;
    if (!useX) {
        x1 = tri[0].y; y1 = tri[0].z;
        x2 = tri[1].y; y2 = tri[1].z;
        x3 = tri[2].y; y3 = tri[2].z;
        px = pt->y; py = pt->z;
        count = 0;
    } else if (!useY) {
        x1 = tri[0].x; y1 = tri[0].z;
        x2 = tri[1].x; y2 = tri[1].z;
        x3 = tri[2].x; y3 = tri[2].z;
        px = pt->x; py = pt->z;
        count = 0;
    } else if (!useZ) {
        x1 = tri[0].x; y1 = tri[0].y;
        x2 = tri[1].x; y2 = tri[1].y;
        x3 = tri[2].x; y3 = tri[2].y;
        px = pt->x; py = pt->y;
        count = 0;
    }

    s32 v1 = 0, v2 = 0, v3 = 0;
    f32 a1, b1, a2, b2, a3, b3;

    if (x2 - x1 != 0.0f) {
        a1 = (y2 - y1) / (x2 - x1);
        b1 = y1 - a1 * x1;
    } else if (x2 - x1 == 0.0f) {
        v1 = 1;
    }

    if (x3 - x2 != 0.0f) {
        a2 = (y3 - y2) / (x3 - x2);
        b2 = y2 - a2 * x2;
    } else if (x3 - x2 == 0.0f) {
        v2 = 1;
    }

    if (x1 - x3 != 0.0f) {
        a3 = (y1 - y3) / (x1 - x3);
        b3 = y3 - a3 * x3;
    } else if (x1 - x3 == 0.0f) {
        v3 = 1;
    }

    f32 cx = (x1 + x2 + x3) / 3.0f;
    f32 cy = (y1 + y2 + y3) / 3.0f;

    s32 side = (a1 * cx + b1 >= cy) ? 0 : 1;
    if (v1) {
        if (x1 < px && x1 < cx) {
            count++;
        } else if (x1 > px && x1 > cx) {
            count++;
        }
    } else if (side == 0) {
        if (py <= a1 * px + b1) {
            count++;
        }
    } else if (side == 1) {
        if (py >= a1 * px + b1) {
            count++;
        }
    }

    side = (a2 * cx + b2 >= cy) ? 0 : 1;
    if (v2) {
        if (x2 < px && x2 < cx) {
            count++;
        } else if (x2 > px && x2 > cx) {
            count++;
        }
    } else if (side == 0) {
        if (py <= a2 * px + b2) {
            count++;
        }
    } else if (side == 1) {
        if (py >= a2 * px + b2) {
            count++;
        }
    }

    side = (a3 * cx + b3 >= cy) ? 0 : 1;
    if (v3) {
        if (x3 < px && x3 < cx) {
            count++;
        } else if (x3 > px && x3 > cx) {
            count++;
        }
    } else if (side == 0) {
        if (py <= a3 * px + b3) {
            count++;
        }
    } else if (side == 1) {
        if (py >= a3 * px + b3) {
            count++;
        }
    }

    return count == 3;
}

}
