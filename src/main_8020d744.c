#include <common.h>
#include <wii/mtx.h>

extern "C" {

typedef struct Tri8020D744 {
    Vec3 v[3];
    Vec3 normal;
    f32 d;
} Tri8020D744;

extern Vec3 func_8020e068(Vec3 * p0, Vec3 * p1, Tri8020D744 * tri);
extern s32 func_8020e194(Tri8020D744 * tri, Vec3 * hitPt, s32 a, s32 b, s32 c);

static inline s32 segPlaneIntersect8020D744(Vec3 * p0, Vec3 * p1, Tri8020D744 * tri, Vec3 * outHit) {
    f32 zero = 0.0f;
    f32 num = zero;
    f32 den = zero;
    f32 t;
    f32 negX;
    f32 negY;
    f32 negZ;
    f32 dotP1;
    f32 dotNegP1;
    f32 dotP0;
    s32 ok;

    dotP1 = tri->normal.x * p1->x + tri->normal.y * p1->y + tri->normal.z * p1->z;
    negX = -1.0f * p1->x;
    negY = -1.0f * p1->y;
    negZ = -1.0f * p1->z;
    dotNegP1 = tri->normal.x * negX + tri->normal.y * negY + tri->normal.z * negZ;
    dotP0 = tri->normal.x * p0->x + tri->normal.y * p0->y + tri->normal.z * p0->z;

    num += tri->d + dotP1;
    den += dotNegP1;
    den += dotP0;
    t = -num / den;

    if (t >= 0.0f && t <= 1.0f) {
        outHit->x = p1->x + t * (p0->x - p1->x);
        outHit->y = p1->y + t * (p0->y - p1->y);
        outHit->z = p1->z + t * (p0->z - p1->z);
        ok = 1;
    } else {
        ok = 0;
    }
    return ok;
}

s32 func_8020d744(Tri8020D744 * triA, Tri8020D744 * triB, Vec3 * outHit);

s32 func_8020d744(Tri8020D744 * triA, Tri8020D744 * triB, Vec3 * outHit) {
    Vec3 e1;
    Vec3 e2;
    Vec3 n;
    Vec3 hitPt;
    s32 hit = 0;

    e1.x = triA->v[1].x - triA->v[0].x;
    e1.y = triA->v[1].y - triA->v[0].y;
    e1.z = triA->v[1].z - triA->v[0].z;

    e2.x = triA->v[2].x - triA->v[0].x;
    e2.y = triA->v[2].y - triA->v[0].y;
    e2.z = triA->v[2].z - triA->v[0].z;

    n.x = e2.y * e1.z - e2.z * e1.y;
    n.y = -(e2.x * e1.z - e2.z * e1.x);
    n.z = e2.x * e1.y - e2.y * e1.x;

    triA->normal = n;
    triA->d = (-triA->v[0].x * n.x + triA->d) + (-triA->v[0].y * n.y) + (-triA->v[0].z * n.z);

    // Edge 0-1
    hitPt = func_8020e068(&triB->v[0], &triB->v[1], triA);
    if ((f32)__fabs(triA->normal.x) >= (f32)__fabs(triA->normal.y) &&
        (f32)__fabs(triA->normal.x) >= (f32)__fabs(triA->normal.z)) {
        hit = func_8020e194(triA, &hitPt, 0, 1, 1);
    } else if ((f32)__fabs(triA->normal.y) >= (f32)__fabs(triA->normal.x) &&
               (f32)__fabs(triA->normal.y) >= (f32)__fabs(triA->normal.z)) {
        hit = func_8020e194(triA, &hitPt, 1, 0, 1);
    } else if ((f32)__fabs(triA->normal.z) >= (f32)__fabs(triA->normal.x) &&
               (f32)__fabs(triA->normal.z) >= (f32)__fabs(triA->normal.y)) {
        hit = func_8020e194(triA, &hitPt, 1, 1, 0);
    }
    if (hit != 0) {
        if (triB->v[0].x == triB->v[1].x && triB->v[0].z == triB->v[1].z &&
            ((triB->v[0].y <= hitPt.y && hitPt.y <= triB->v[1].y) ||
             (triB->v[1].y <= hitPt.y && hitPt.y <= triB->v[0].y))) {
            outHit->x = triB->v[0].x;
            outHit->y = hitPt.y;
            outHit->z = triB->v[0].z;
            return 1;
        }
        if (segPlaneIntersect8020D744(&triB->v[0], &triB->v[1], triA, outHit) != 0) {
            return 1;
        }
        return 0;
    }

    // Edge 1-2
    hitPt = func_8020e068(&triB->v[1], &triB->v[2], triA);
    if ((f32)__fabs(triA->normal.x) >= (f32)__fabs(triA->normal.y) &&
        (f32)__fabs(triA->normal.x) >= (f32)__fabs(triA->normal.z)) {
        hit = func_8020e194(triA, &hitPt, 0, 1, 1);
    } else if ((f32)__fabs(triA->normal.y) >= (f32)__fabs(triA->normal.x) &&
               (f32)__fabs(triA->normal.y) >= (f32)__fabs(triA->normal.z)) {
        hit = func_8020e194(triA, &hitPt, 1, 0, 1);
    } else if ((f32)__fabs(triA->normal.z) >= (f32)__fabs(triA->normal.x) &&
               (f32)__fabs(triA->normal.z) >= (f32)__fabs(triA->normal.y)) {
        hit = func_8020e194(triA, &hitPt, 1, 1, 0);
    }
    if (hit != 0) {
        if (triB->v[1].x == triB->v[2].x && triB->v[1].z == triB->v[2].z &&
            ((triB->v[1].y <= hitPt.y && hitPt.y <= triB->v[2].y) ||
             (triB->v[2].y <= hitPt.y && hitPt.y <= triB->v[1].y))) {
            outHit->x = triB->v[1].x;
            outHit->y = hitPt.y;
            outHit->z = triB->v[1].z;
            return 1;
        }
        if (segPlaneIntersect8020D744(&triB->v[1], &triB->v[2], triA, outHit) != 0) {
            return 1;
        }
        return 0;
    }

    // Edge 2-0
    hitPt = func_8020e068(&triB->v[2], &triB->v[0], triA);
    if ((f32)__fabs(triA->normal.x) >= (f32)__fabs(triA->normal.y) &&
        (f32)__fabs(triA->normal.x) >= (f32)__fabs(triA->normal.z)) {
        hit = func_8020e194(triA, &hitPt, 0, 1, 1);
    } else if ((f32)__fabs(triA->normal.y) >= (f32)__fabs(triA->normal.x) &&
               (f32)__fabs(triA->normal.y) >= (f32)__fabs(triA->normal.z)) {
        hit = func_8020e194(triA, &hitPt, 1, 0, 1);
    } else if ((f32)__fabs(triA->normal.z) >= (f32)__fabs(triA->normal.x) &&
               (f32)__fabs(triA->normal.z) >= (f32)__fabs(triA->normal.y)) {
        hit = func_8020e194(triA, &hitPt, 1, 1, 0);
    }
    if (hit != 0) {
        if (triB->v[2].x == triB->v[0].x && triB->v[2].z == triB->v[0].z &&
            ((triB->v[2].y <= hitPt.y && hitPt.y <= triB->v[0].y) ||
             (triB->v[0].y <= hitPt.y && hitPt.y <= triB->v[2].y))) {
            outHit->x = triB->v[2].x;
            outHit->y = hitPt.y;
            outHit->z = triB->v[2].z;
            return 1;
        }
        if (segPlaneIntersect8020D744(&triB->v[2], &triB->v[0], triA, outHit) != 0) {
            return 1;
        }
        return 0;
    }

    return 0;
}

}
