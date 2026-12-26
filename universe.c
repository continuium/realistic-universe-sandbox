/* One universe, one rule set: periodic self-gravity, gas pressure with solid contact, heating,
 * fusion, collapse, explosion, black holes. emcc universe.c -O3 -sSINGLE_FILE=1 -o index.html */
#include <emscripten.h>
#include <stdint.h>
#include <string.h>
#include <math.h>

#define W 1024
#define H 512
#define N 1600000U            /* capacity, including added matter */
#define PW 1600
#define PH 800
#define PK (1600.0f / 1024.0f)
#define MX 512U
#define MY 256U
#define MN (MX * MY)
#define GX 256U
#define GY 128U
#define NC (GX * GY)              /* gravity mesh, 4 units */
#define HX 160U
#define HY 80U
#define SH 6.4f                   /* neighbour cell */
#define NBH 24U

typedef struct { float x, y, u, v, fuel, boom; uint8_t metal, dead, host; } p_t;
static p_t s_p[N];
static uint32_t s_n, s_eaten, s_base = 300000U;
static float s_mass = 0.4f;            /* per parcel, so total mass is the same at any detail */
static float s_re[NC], s_im[NC], s_gx[NC], s_gy[NC], s_acc[3][PW * PH];
static float s_rho[MN], s_mu[MN], s_mv[MN], s_t[MN], s_pr[MN], s_tmp[MN];
static float s_hx[NBH], s_hy[NBH], s_hu[NBH], s_hv[NBH], s_hm[NBH], s_z = 1.0f, s_cx = W / 2, s_cy = H / 2;
/* 0 black hole, 1 white hole, 2 and 3 wormhole mouths */
static float s_ox[4] = {300.0f, 720.0f, 180.0f, 850.0f}, s_oy[4] = {256.0f, 256.0f, 110.0f, 400.0f};
static uint32_t s_on[3], s_bank;
static float s_ovx[4], s_ovy[4];
static uint32_t s_nh, s_tick, s_rng = 1U, s_pix[PW * PH], s_stat[5], s_done;

static void cic(float x, float y, uint32_t c[4], float w[4])
{
    const float u = x * 0.25f + (float)GX - 0.5f, v = y * 0.25f + (float)GY - 0.5f;
    const uint32_t i = (uint32_t)u, j = (uint32_t)v;
    const float fx = u - (float)i, fy = v - (float)j;
    for (uint32_t n = 0U; n < 4U; n++) {
        c[n] = ((j + (n >> 1U)) % GY) * GX + (i + (n & 1U)) % GX;
        w[n] = (((n & 1U) != 0U) ? fx : 1.0f - fx) * (((n >> 1U) != 0U) ? fy : 1.0f - fy);
    }
}
static void spread(float *m, float x, float y, float q) { uint32_t c[4]; float w[4]; cic(x, y, c, w); for (uint32_t n = 0U; n < 4U; n++) { m[c[n]] += q * w[n]; } }
static float gather(const float *m, float x, float y) { uint32_t c[4]; float w[4]; cic(x, y, c, w); return m[c[0]] * w[0] + m[c[1]] * w[1] + m[c[2]] * w[2] + m[c[3]] * w[3]; }
static uint32_t cell(float x, float y) { return ((uint32_t)(y * 0.5f) % MY) * MX + ((uint32_t)(x * 0.5f) % MX); }
static uint32_t at(uint32_t c, int dx, int dy) { return ((c / MX + (uint32_t)(dy + (int)MY)) % MY) * MX + (c % MX + (uint32_t)(dx + (int)MX)) % MX; }
EMSCRIPTEN_KEEPALIVE void reset(uint32_t seed);
static double scale_factor(void);
static float frand(void) { s_rng ^= s_rng << 13U; s_rng ^= s_rng >> 17U; s_rng ^= s_rng << 5U; return (float)(s_rng >> 8U) / 16777216.0f; }
static float wrapf(float v, float m) { v -= m * floorf(v / m); return (v < m) ? v : 0.0f; }
static float nearest(float d, float m) { return d - m * floorf(d / m + 0.5f); }

static void fft(float *re, float *im, uint32_t n, uint32_t st, float dir)
{
    for (uint32_t i = 1U, j = 0U; i < n; i++) {
        uint32_t b = n >> 1U;
        for (; (j & b) != 0U; b >>= 1U) { j ^= b; }
        j |= b;
        if (i < j) {
            float t = re[i * st]; re[i * st] = re[j * st]; re[j * st] = t;
            t = im[i * st]; im[i * st] = im[j * st]; im[j * st] = t;
        }
    }
    for (uint32_t len = 2U; len <= n; len <<= 1U) {
        const float a = dir * 6.2831853f / (float)len, wr = cosf(a), wi = sinf(a);
        for (uint32_t i = 0U; i < n; i += len) {
            float cr = 1.0f, ci = 0.0f;
            for (uint32_t k = 0U; k < len / 2U; k++) {
                const uint32_t p = (i + k) * st, q = (i + k + len / 2U) * st;
                const float tr = re[q] * cr - im[q] * ci, ti = re[q] * ci + im[q] * cr, nr = cr * wr - ci * wi;
                re[q] = re[p] - tr; im[q] = im[p] - ti; re[p] += tr; im[p] += ti;
                ci = cr * wi + ci * wr; cr = nr;
            }
        }
    }
}

static void bodies_step(float ramp);
static int gas_hook(p_t *a, float rho, uint32_t g);
static void add_body_mass(void);
static void gravity(void)
{
    memset(s_re, 0, sizeof s_re); memset(s_im, 0, sizeof s_im);
    for (uint32_t i = 0U; i < s_n; i++) { if (s_p[i].dead == 0U) { spread(s_re, s_p[i].x, s_p[i].y, 0.1f * s_mass); } }
    for (uint32_t b = 0U; b < s_nh; b++) { s_re[((uint32_t)s_hy[b] / 4U % GY) * GX + (uint32_t)s_hx[b] / 4U % GX] += s_hm[b] * 0.1f; }
    add_body_mass();
    for (uint32_t y = 0U; y < GY; y++) { fft(&s_re[y * GX], &s_im[y * GX], GX, 1U, -1.0f); }
    for (uint32_t x = 0U; x < GX; x++) { fft(&s_re[x], &s_im[x], GY, GX, -1.0f); }
    for (uint32_t y = 0U; y < GY; y++) {
        for (uint32_t x = 0U; x < GX; x++) {
            const float kx = 6.2831853f * (float)((x < GX / 2U) ? (int)x : (int)x - (int)GX) / (float)GX;
            const float ky = 6.2831853f * (float)((y < GY / 2U) ? (int)y : (int)y - (int)GY) / (float)GY;
            const float k2 = kx * kx + ky * ky, f = (k2 > 0.0f) ? -0.35f * ((s_tick < 260U) ? 1.0f : fmaxf(67600.0f / ((float)s_tick * (float)s_tick), 0.3f)) / ((k2 + 0.006f) * (float)NC) : 0.0f;
            s_re[y * GX + x] *= f; s_im[y * GX + x] *= f;
        }
    }
    for (uint32_t x = 0U; x < GX; x++) { fft(&s_re[x], &s_im[x], GY, GX, 1.0f); }
    for (uint32_t y = 0U; y < GY; y++) { fft(&s_re[y * GX], &s_im[y * GX], GX, 1U, 1.0f); }
    for (uint32_t y = 0U; y < GY; y++) {
        for (uint32_t x = 0U; x < GX; x++) {
            s_gx[y * GX + x] = -0.5f * (s_re[y * GX + (x + 1U) % GX] - s_re[y * GX + (x + GX - 1U) % GX]);
            s_gy[y * GX + x] = -0.5f * (s_re[((y + 1U) % GY) * GX + x] - s_re[((y + GY - 1U) % GY) * GX + x]);
        }
    }
}

/* Gas on a fine mesh: parcels sharing a cell share pressure and velocity, so streams cannot cross. */
static void fluid(void)
{
    memset(s_rho, 0, sizeof s_rho); memset(s_mu, 0, sizeof s_mu); memset(s_mv, 0, sizeof s_mv);
    for (uint32_t i = 0U; i < s_n; i++) {
        if ((s_p[i].dead != 0U) || ((i & 1U) != 0U)) { continue; }
        const uint32_t c = cell(wrapf(s_p[i].x + 2.0f * frand() - 1.0f, W), wrapf(s_p[i].y + 2.0f * frand() - 1.0f, H));
        s_rho[c] += 2.0f * s_mass; s_mu[c] += 2.0f * s_mass * s_p[i].u; s_mv[c] += 2.0f * s_mass * s_p[i].v;
    }
    for (uint32_t c = 0U; c < MN; c++) {                  /* heat: squeezed warms, then radiates */
        s_t[c] = s_t[c] * 0.985f + 0.0004f * fminf(fmaxf(s_rho[c] - 3.0f, 0.0f), 20.0f);
        s_pr[c] = s_rho[c] * (0.012f + fminf(s_t[c], 0.8f) * 0.12f) + 0.0007f * s_rho[c] * s_rho[c];
    }
    for (uint32_t c = 0U; c < MN; c++) { s_tmp[c] = 0.4f * s_pr[c] + 0.15f * (s_pr[at(c, -1, 0)] + s_pr[at(c, 1, 0)] + s_pr[at(c, 0, -1)] + s_pr[at(c, 0, 1)]); }
}

/* Objects act on the same parcels. Swallowed ones are banked and only the white hole returns them. */
static int object_act(p_t *a)
{
    for (uint32_t k = 0U; k < 2U; k++) {
        if (s_on[k] == 0U) { continue; }
        const float dx = nearest(s_ox[k] - a->x, W), dy = nearest(s_oy[k] - a->y, H), d = sqrtf(dx * dx + dy * dy) + 1.0f;
        const float g = ((k == 0U) ? 9.0f : -5.0f) / (d * d + 100.0f);
        a->u += g * dx / d * 2.0f - ((k == 0U) ? 0.6f * g * dy / d : 0.0f);
        a->v += g * dy / d * 2.0f + ((k == 0U) ? 0.6f * g * dx / d : 0.0f);
        if ((k == 0U) && (d < 9.0f)) { a->dead = 2U; s_bank++; return 1; }
    }
    for (uint32_t k = 2U; (s_on[2] != 0U) && (k < 4U); k++) {
        const float dx = nearest(a->x - s_ox[k], W), dy = nearest(a->y - s_oy[k], H);
        if (((dx * dx + dy * dy) < 484.0f) && ((dx * a->u + dy * a->v) < 0.0f)) {
            const uint32_t o = 5U - k;                        /* out of the other mouth, moving outward */
            a->x = wrapf(s_ox[o] - dx * 1.15f, W); a->y = wrapf(s_oy[o] - dy * 1.15f, H);
            break;
        }
    }
    return 0;
}

static void white_hole(void)
{
    if (s_on[1] == 0U) { return; }
    uint32_t out = 0U;
    for (uint32_t i = 0U; (i < s_n) && (out < 40U) && (s_bank > 0U); i++) {
        p_t *a = &s_p[i];
        if (a->dead != 2U) { continue; }
        const float side = (frand() < 0.5f) ? 0.0f : 3.14159f;
        const float th = side + 0.01f * (float)s_tick + 0.25f * (frand() - 0.5f);
        a->x = wrapf(s_ox[1] + 10.0f * cosf(th), W); a->y = wrapf(s_oy[1] + 10.0f * sinf(th), H);
        a->u = 1.2f * cosf(th); a->v = 1.2f * sinf(th); a->dead = 0U; a->boom = 0.6f; s_bank--; out++;
    }
}

/* ---- Bodies: matter that has collapsed. Mass is always whole parcels, so it is conserved. ---- */
#define NB 500U
#define SUN 20.0f                 /* mass units per solar mass */
#define GB 0.006f
enum { PROTO, STAR, GIANT, WDWARF, NSTAR, HOLE, PLANET, GONE };
typedef struct { float x, y, u, v, m, cap, age; uint8_t type, eat, kind; uint16_t sn; float dr, cr, cg, cb; uint16_t by; uint8_t tear, keep; uint16_t host; float orb, ph; uint8_t gal; } body_t;
#define TEAR 70U                 /* steps a disruption or merger takes */
#define SN_CORE 70U              /* steps of core collapse */
#define SN_END 150U              /* envelope has left by here */
static body_t s_b[NB];
static uint32_t s_nb, s_cur;
static uint16_t s_near[NC];       /* body index + 1 whose reach covers this cell */
static float s_lit[NC], s_fx[16], s_fy[16], s_fa[16], s_fu[16], s_fv[16], s_fs[16];
static uint32_t s_sn;              /* slots 12-15 are kept for supernovae */
static uint32_t s_fn;

static float radius(const body_t *b)
{
    if (b->type == HOLE) { return 1.0f + 0.04f * sqrtf(b->m); }
    if (b->type == PLANET) { return 0.5f; }
    if ((b->type == WDWARF) || (b->type == NSTAR)) { return 0.6f; }
    const float r = 0.9f + 0.45f * sqrtf(b->m / SUN);
    return (b->type == GIANT) ? 3.0f * r : r;
}
static void flash(float x, float y) { const uint32_t f = s_fn++ % 12U; s_fx[f] = x; s_fy[f] = y; s_fu[f] = 0.0f; s_fv[f] = 0.0f; s_fa[f] = 1.0f; s_fs[f] = 0.5f; }

/* Return mass to space as parcels flying outward in all directions. */
static float s_axis = -10.0f;   /* < -9 means isotropic */
static void eject(body_t *b, float mass, float speed, uint8_t metal)
{
    uint32_t want = (uint32_t)(fminf(mass, b->m) / s_mass + 0.5f);
    const float r0 = radius(b) + 1.5f;
    for (uint32_t k = 0U; (k < s_n) && (want > 0U); k++) {
        s_cur = (s_cur + 1U) % s_n;
        p_t *a = &s_p[s_cur];
        if (a->dead != 1U) { continue; }
        const float th = (s_axis < -9.0f) ? 6.2831853f * frand() : s_axis + ((frand() < 0.5f) ? 0.0f : 3.14159f) + 0.16f * (frand() - 0.5f), sp = speed * (0.45f + 0.55f * frand()) * (1.0f + 0.25f * sinf(5.0f * th + b->x) * sinf(3.0f * th + b->y));  /* clumpy, uneven shell */
        *a = (p_t){ .x = wrapf(b->x + r0 * cosf(th), W), .y = wrapf(b->y + r0 * sinf(th), H),
            .u = b->u + sp * cosf(th), .v = b->v + sp * sinf(th), .boom = (speed > 0.6f) ? 1.0f : 0.6f, .metal = metal };
        b->m -= s_mass; s_eaten--; want--;
    }
}
static body_t *new_body(float x, float y, float u, float v, uint8_t type)
{
    uint32_t i = 0U;
    while ((i < s_nb) && (s_b[i].type != GONE)) { i++; }
    if (i == NB) { return NULL; }
    if (i == s_nb) { s_nb++; }
    s_b[i] = (body_t){ .x = x, .y = y, .u = u, .v = v, .type = type };
    return &s_b[i];
}
static void absorb(body_t *a, body_t *b)
{
    const float m = a->m + b->m + 1.0e-6f;
    a->u = (a->u * a->m + b->u * b->m) / m; a->v = (a->v * a->m + b->v * b->m) / m;
    a->m += b->m; b->m = 0.0f; b->type = GONE;
}

/* b comes apart over TEAR steps. keep: 0 = all becomes debris, 1 = all flows into a, 2 = half each. */
static void begin_tear(body_t *b, const body_t *a, uint8_t keep) { b->tear = 1U; b->keep = keep; b->by = (uint16_t)(a - s_b); }
static void tear_step(body_t *b)
{
    body_t *a = &s_b[b->by];
    if (a->type == GONE) { b->tear = 0U; return; }
    const float q = b->m / (float)(TEAR - b->tear + 1U), in = q * ((b->keep == 2U) ? 0.5f : (float)b->keep);
    a->m += in; b->m -= in;
    if (b->keep != 1U) { s_axis = atan2f(nearest(a->y - b->y, H), nearest(a->x - b->x, W)); eject(b, q - in, (b->keep == 0U) ? 0.6f : 0.35f, 0U); s_axis = -10.0f; }
    b->u = a->u; b->v = a->v;   /* bound to the partner: cannot fly through it */
    b->x = wrapf(b->x + 0.035f * nearest(a->x - b->x, W), W); b->y = wrapf(b->y + 0.035f * nearest(a->y - b->y, H), H);
    if (++b->tear > TEAR) { a->m += b->m; b->m = 0.0f; b->type = GONE; }
}
/* Solid contact: push apart and reflect the closing speed (restitution 0.5), conserving momentum. */
static void bounce(body_t *a, body_t *b, float rr)
{
    float nx = nearest(b->x - a->x, W), ny = nearest(b->y - a->y, H);
    const float d = sqrtf(nx * nx + ny * ny), ia = 1.0f / (a->m + 1.0e-3f), ib = 1.0f / (b->m + 1.0e-3f);
    if (d > 1.0e-3f) { nx /= d; ny /= d; } else { nx = 1.0f; ny = 0.0f; }
    const float vn = (b->u - a->u) * nx + (b->v - a->v) * ny;
    if (vn < 0.0f) {
        const float j = -1.5f * vn / (ia + ib);
        a->u -= j * ia * nx; a->v -= j * ia * ny; b->u += j * ib * nx; b->v += j * ib * ny;
    }
    if (d < rr) {
        const float p = (rr - d) / (ia + ib);
        a->x = wrapf(a->x - p * ia * nx, W); a->y = wrapf(a->y - p * ia * ny, H);
        b->x = wrapf(b->x + p * ib * nx, W); b->y = wrapf(b->y + p * ib * ny, H);
    }
    a->host = 0U; b->host = 0U;
}
#define NSP 6000U
typedef struct { float x, y, u, v, life; } spark_t;
static spark_t s_sp[NSP];
static uint32_t s_spn;
static void burst(float x, float y, float u, float v, uint32_t n, float speed)
{
    for (uint32_t k = 0U; k < n; k++) {
        const float th = 6.2831853f * frand(), q = speed * frand();
        s_sp[s_spn++ % NSP] = (spark_t){ x, y, u + q * cosf(th), v + q * sinf(th), 0.5f + 0.5f * frand() };
    }
}
static void add_body_mass(void)
{
    for (uint32_t i = 0U; i < s_nb; i++) {
        if (s_b[i].type != GONE) { spread(s_re, s_b[i].x, s_b[i].y, 0.1f * s_b[i].m); }
    }
}
static void collide(body_t *a, body_t *b)
{
    if ((a->gal != 0U) && (b->gal != 0U)) { a->gal = 3U; b->gal = 3U; }   /* galaxy merger leaves an elliptical */
    if (b->m > a->m) { body_t *t = a; a = b; b = t; }
    if ((b->type == HOLE) && (a->type != HOLE)) { body_t *t = a; a = b; b = t; }
    /* Planets and grown stars deflect each other; only young clumps and compact objects still merge. */
    if ((a->type != HOLE) && ((a->type == PLANET) || (b->type == PLANET) || ((a->type != PROTO) && (b->type != PROTO) && !((a->type == NSTAR) && (b->type == NSTAR))))) {
        bounce(a, b, radius(a) + radius(b));
        return;
    }
    burst(b->x, b->y, b->u, b->v, 60U, 0.3f);
    if (a->type == HOLE) { begin_tear(b, a, ((b->type == HOLE) || (b->type == PLANET)) ? 1U : 2U); }
    else if ((a->type == NSTAR) && (b->type == NSTAR)) {              /* kilonova */
        absorb(a, b); eject(a, 0.05f * a->m, 1.3f, 1U); a->type = HOLE; flash(a->x, a->y);
    } else {
        const float du = a->u - b->u, dv = a->v - b->v, rr = radius(a) + radius(b);
        flash(0.5f * (a->x + b->x), 0.5f * (a->y + b->y));
        if ((du * du + dv * dv) > (2.0f * GB * (a->m + b->m) / rr)) {   /* faster than escape: rebound and chip */
            s_axis = atan2f(nearest(b->y - a->y, H), nearest(b->x - a->x, W)) + 1.5708f;
            eject(a, 0.04f * a->m, 0.4f, 0U); eject(b, 0.12f * b->m, 0.5f, 0U);
            s_axis = -10.0f;
            bounce(a, b, rr);
        } else {                                                        /* slow: stick and merge */
            const float m = a->m + b->m + 1.0e-6f;
            a->u = (a->u * a->m + b->u * b->m) / m; a->v = (a->v * a->m + b->v * b->m) / m;
            b->host = 0U; begin_tear(b, a, 1U);
        }
    }
}

/* Move gas parcels within reach into a body: mass is conserved. */
static void take_gas(body_t *b, float target, float reach)
{
    for (uint32_t i = 0U; (i < s_n) && (b->m < target); i += 2U) {
        p_t *a = &s_p[i];
        const float dx = nearest(a->x - b->x, W), dy = nearest(a->y - b->y, H);
        if ((a->dead == 0U) && ((dx * dx + dy * dy) < reach * reach)) { a->dead = 1U; b->m += s_mass; s_eaten++; }
    }
}
static void ignite(body_t *b)
{
    const float u = frand();
    if (u > 0.55f) { take_gas(b, SUN * ((u > 0.92f) ? 60.0f + 90.0f * frand() : ((u > 0.75f) ? 8.0f + 20.0f * frand() : 1.0f + 4.0f * frand())), 45.0f); }
    b->type = STAR; b->age = 0.0f;
    const uint32_t n = 1U + (uint32_t)(frand() * 4.0f);
    for (uint32_t k = 0U; (k < n) && (b->m > 4.0f * s_mass); k++) {   /* planets from the disk */
        const float r = 4.0f + 2.8f * (float)k + radius(b), th = 6.2831853f * frand();
        const float v = sqrtf(GB * b->m / r);
        body_t *p = new_body(b->x + r * cosf(th), b->y + r * sinf(th), b->u - v * sinf(th), b->v + v * cosf(th), PLANET);
        if (p == NULL) { break; }
        p->host = (uint16_t)((b - s_b) + 1); p->orb = r; p->ph = th; p->m = s_mass; p->kind = (uint8_t)k; b->m -= s_mass;
    }
}

/* Core collapse, then the envelope leaves in waves over many steps, then the remnant is left. */
static void supernova(body_t *b)
{
    const float rem = (b->m < 25.0f * SUN) ? 1.4f * SUN : 0.3f * b->m;
    b->sn++;
    if (b->sn == SN_CORE) { const uint32_t f = 12U + (s_sn++ % 4U); s_fx[f] = b->x; s_fy[f] = b->y; s_fu[f] = b->u; s_fv[f] = b->v; s_fa[f] = 1.0f; b->kind = (uint8_t)f; s_fs[f] = fminf(fmaxf(sqrtf(b->m / (15.0f * SUN)), 0.6f), 2.2f); }
    if (b->sn >= SN_CORE) { s_fx[b->kind] = b->x; s_fy[b->kind] = b->y; s_fu[b->kind] = b->u; s_fv[b->kind] = b->v; }
    if (b->sn > SN_CORE) { eject(b, fmaxf(b->m - rem, 0.0f) / (float)(SN_END - b->sn + 1U), fminf(0.8f + 0.015f * b->m / SUN, 1.35f), 1U); }
    if (b->sn >= SN_END) { b->type = (rem > 2.2f * SUN) ? HOLE : NSTAR; b->kind = (frand() < 0.35f) ? 1U : 0U; b->sn = 0U; b->age = 0.0f; }
}
static void evolve(body_t *b)
{
    const float ms = b->m / SUN, life = 1500.0f * powf(ms + 0.05f, -1.5f) + 1200.0f;
    b->age += 1.0f;
    if ((b->type == HOLE) && (frand() < 8.0f / (b->m * b->m + 1.0f))) {   /* rate ~ 1/M^2, time compressed */
        eject(b, s_mass, 1.3f, 0U);
        if (b->m <= s_mass) { flash(b->x, b->y); b->type = GONE; return; }
    }
    if (b->sn != 0U) { supernova(b); return; }
    if ((b->type == PROTO) && ((b->age > 220.0f) || (b->m >= b->cap))) { ignite(b); }
    else if ((b->type == STAR) && (b->age > life)) { b->type = GIANT; }
    else if ((b->type == GIANT) && (b->age > 1.25f * life)) {
        if (ms < 8.0f) { eject(b, b->m - fminf(0.55f * SUN, 0.6f * b->m), 0.25f, 0U); b->type = WDWARF; }
        else { b->sn = 1U; return; }
        b->age = 0.0f;
    } else if ((b->type == WDWARF) && (ms > 1.4f)) { eject(b, b->m, 1.3f, 1U); flash(b->x, b->y); b->type = GONE; }
    else if ((b->type == NSTAR) && (ms > 2.2f)) { b->type = HOLE; }
    else { /* stable */ }
}

#define NG 6U
static uint32_t s_ng, s_g[NG];
static void new_halo(void)
{
    float best = 4.0f, bx = -1.0f, by = 0.0f;
    for (uint32_t c = 0U; c < MN; c++) {
        const float x = 2.0f * (float)(c % MX), y = 2.0f * (float)(c / MX);
        if ((s_rho[c] <= best) || (hypotf(x - 512.0f, y - 256.0f) > 220.0f)) { continue; }
        int far = 1;
        for (uint32_t k = 0U; k < s_ng; k++) { if (hypotf(nearest(x - s_b[s_g[k]].x, W), nearest(y - s_b[s_g[k]].y, H)) < 80.0f) { far = 0; } }
        if (far != 0) { best = s_rho[c]; bx = x; by = y; }
    }
    if (bx < 0.0f) { return; }
    body_t *b = new_body(bx, by, 0.0f, 0.0f, HOLE);
    if (b == NULL) { return; }
    take_gas(b, SUN * 8.0f, 20.0f); b->gal = 1U; s_g[s_ng++] = (uint32_t)(b - s_b);
}
/* Gas near a galaxy centre cools into orbit. The spin direction is imposed (stands in for tidal torques). */
static void capture(p_t *a)
{
    for (uint32_t k = 0U; k < s_ng; k++) {
        const body_t *h = &s_b[s_g[k]];
        const float dx = nearest(a->x - h->x, W), dy = nearest(a->y - h->y, H);
        if ((h->type == HOLE) && ((dx * dx + dy * dy) < 900.0f) && (frand() < 0.008f)) { a->dead = 3U; a->host = (uint8_t)k; return; }
    }
}
static void orbit(p_t *a)
{
    const body_t *h = &s_b[s_g[a->host]];
    float au = 0.0f, av = 0.0f, near = 1.0e9f;
    uint32_t best = NG;
    for (uint32_t k = 0U; k < s_ng; k++) {
        const body_t *o = &s_b[s_g[k]];
        if ((o->type != HOLE) || (o->gal == 0U)) { continue; }
        const float ox = nearest(o->x - a->x, W), oy = nearest(o->y - a->y, H), d2 = ox * ox + oy * oy;
        if (d2 < near) { near = d2; best = k; }
        const float g = ((k == a->host) ? 0.1225f : 0.07f) / (d2 + 16.0f);
        au += g * ox; av += g * oy;
    }
    const float dx = nearest(a->x - h->x, W), dy = nearest(a->y - h->y, H), d = sqrtf(dx * dx + dy * dy) + 0.5f;
    if ((h->type != HOLE) || (h->gal == 0U) || (d > 70.0f)) {          /* stripped or merged: join the nearest, else drift free */
        if ((best < NG) && (near < 1600.0f)) { a->host = (uint8_t)best; } else { a->dead = 0U; }
        return;
    }
    const float vc = 0.35f * d / sqrtf(d * d + 16.0f), sp = ((a->host & 1U) != 0U) ? -vc : vc;
    a->u += au + 0.002f * (h->u - sp * dy / d - a->u); a->v += av + 0.002f * (h->v + sp * dx / d - a->v);
    a->x = wrapf(a->x + a->u, W); a->y = wrapf(a->y + a->v, H);
}
/* Stand-in for the angular momentum that keeps real neighbours apart: each body eases into a circular
   orbit round its strongest heavier neighbour, and is pushed outward if too close. Momentum conserved. */
static void settle(void)
{
    for (uint32_t i = 0U; i < s_nb; i++) {
        body_t *b = &s_b[i];
        if ((b->type == GONE) || (b->tear != 0U) || (b->host != 0U) || (b->gal != 0U)) { continue; }
        float best = 0.0f; uint32_t pick = NB;
        for (uint32_t j = 0U; j < s_nb; j++) {
            const body_t *a = &s_b[j];
            if ((j == i) || (a->type == GONE) || (a->type == PLANET) || (a->m < b->m) || ((a->m == b->m) && (j > i))) { continue; }
            const float dx = nearest(b->x - a->x, W), dy = nearest(b->y - a->y, H), d2 = dx * dx + dy * dy + 1.0f;
            if ((d2 < 3600.0f) && ((a->m / d2) > best)) { best = a->m / d2; pick = j; }
        }
        if (pick == NB) { continue; }
        body_t *a = &s_b[pick];
        const float dx = nearest(b->x - a->x, W), dy = nearest(b->y - a->y, H), d = sqrtf(dx * dx + dy * dy) + 0.01f;
        const float nx = dx / d, ny = dy / d, ru = b->u - a->u, rv = b->v - a->v, gap = 3.0f * (radius(a) + radius(b)) + ((a->type == HOLE) ? 16.0f : 3.0f);
        const float spin = ((nx * rv - ny * ru) < 0.0f) ? -1.0f : 1.0f, vc = fminf(sqrtf(GB * (a->m + b->m) / fmaxf(d, gap)), 0.6f);
        const float out = (d < gap) ? 0.25f * (gap - d) / gap : 0.0f;
        const float k = (a->type == HOLE) ? 0.2f : 0.08f, du = k * (-spin * vc * ny + out * nx - ru), dv = k * (spin * vc * nx + out * ny - rv);
        const float f = a->m / (a->m + b->m + 1.0e-6f);
        b->u += du * f; b->v += dv * f; a->u -= du * (1.0f - f); a->v -= dv * (1.0f - f);
    }
}
/* Galaxy centres carry unseen halos that pull on each other. */
static void halo_pull(body_t *b)
{
    for (uint32_t k = 0U; (b->gal != 0U) && (k < s_ng); k++) {
        const body_t *o = &s_b[s_g[k]];
        if ((o == b) || (o->type != HOLE) || (o->gal == 0U)) { continue; }
        const float dx = nearest(o->x - b->x, W), dy = nearest(o->y - b->y, H), g = 0.04f / (dx * dx + dy * dy + 400.0f);
        b->u += g * dx; b->v += g * dy;
    }
}
/* The drawn circle is smaller than the world: turn things back at its edge so they never drop out of view. */
static void keep_inside(float *x, float *y, float *u, float *v)
{
    const float dx = *x - 512.0f, dy = *y - 256.0f, d = sqrtf(dx * dx + dy * dy);
    if (d <= 232.0f) { return; }
    const float nx = dx / d, ny = dy / d, out = *u * nx + *v * ny;
    if (out > 0.0f) { *u -= 1.6f * out * nx; *v -= 1.6f * out * ny; }
    *x = 512.0f + 232.0f * nx; *y = 256.0f + 232.0f * ny;
}
static void bodies_step(float ramp)
{
    if ((s_tick >= 300U) && (s_tick % 50U == 0U) && (s_ng < NG)) { new_halo(); }
    memset(s_near, 0, sizeof s_near); memset(s_lit, 0, sizeof s_lit);
    for (uint32_t i = 0U; i < s_nb; i++) {
        body_t *a = &s_b[i];
        for (uint32_t j = i + 1U; (j < s_nb) && (a->type != GONE); j++) {
            body_t *b = &s_b[j];
            if (b->type == GONE) { continue; }
            const float dx = nearest(b->x - a->x, W), dy = nearest(b->y - a->y, H), d2 = dx * dx + dy * dy;
            const float rr = radius(a) + radius(b) + (((a->type == HOLE) != (b->type == HOLE)) ? 1.0f : 0.0f);
            if (((a->tear != 0U) && (a->by == j)) || ((b->tear != 0U) && (b->by == i))) { continue; }
            const float du = b->u - a->u, dv = b->v - a->v, vv = du * du + dv * dv;
            const float t = (vv > 1.0e-6f) ? fminf(fmaxf(-(dx * du + dy * dv) / vv, 0.0f), 1.0f) : 0.0f;
            const float qx = dx + du * t, qy = dy + dv * t;
            if ((qx * qx + qy * qy) < rr * rr) {
                if ((a->tear == 0U) && (b->tear == 0U)) { collide(a, b); } else { bounce(a, b, radius(a) + radius(b)); }
                continue;
            }
            const float f = GB / ((d2 + 2.0f) * sqrtf(d2 + 2.0f));
            a->u += f * b->m * dx; a->v += f * b->m * dy; b->u -= f * a->m * dx; b->v -= f * a->m * dy;
        }
    }
    settle();
    for (uint32_t i = 0U; i < s_nb; i++) {
        body_t *b = &s_b[i];
        if (b->type == GONE) { continue; }
        if (b->tear != 0U) { tear_step(b); } else { evolve(b); }
        if (b->type == GONE) { continue; }
        const uint32_t g = ((uint32_t)b->y / 4U % GY) * GX + (uint32_t)b->x / 4U % GX;
        const body_t *h = (b->host != 0U) ? &s_b[b->host - 1U] : NULL;
        if ((h != NULL) && (b->tear == 0U) && ((h->type == STAR) || (h->type == GIANT) || (h->type == WDWARF)) && (h->m > s_mass)) {
            const float w = sqrtf(GB * h->m / (b->orb * b->orb * b->orb));   /* Kepler rate */
            b->ph += w;
            const float nx = wrapf(h->x + b->orb * cosf(b->ph), W), ny = wrapf(h->y + b->orb * sinf(b->ph), H);
            b->u = h->u - w * b->orb * sinf(b->ph); b->v = h->v + w * b->orb * cosf(b->ph); b->x = nx; b->y = ny;
        } else {
            b->host = 0U;
            const float mg = 0.0016f;
            b->u += mg * ramp * s_gx[g]; b->v += mg * ramp * s_gy[g];
            b->u *= 0.999f; b->v *= 0.999f;   /* drag from surrounding gas */
            b->x = wrapf(b->x + b->u, W); b->y = wrapf(b->y + b->v, H);
        }
        halo_pull(b); keep_inside(&b->x, &b->y, &b->u, &b->v);
        b->eat = (b->type == HOLE) ? 2U : ((b->type == PROTO) ? (uint8_t)(3U + (uint32_t)(b->cap / 150.0f)) : 0U);
        const int hot = (((b->type == STAR) || (b->type == GIANT)) && (b->m > 6.0f * SUN)) ? 1 : 0;
        const int R = (hot != 0) ? 7 : ((b->type == HOLE) ? 2 : ((b->eat > 0U) ? 1 : 0));
        for (int oy = -R; (b->type != PLANET) && (oy <= R); oy++) {
            for (int ox = -R; ox <= R; ox++) {
                const uint32_t c = ((g / GX + (uint32_t)(oy + (int)GY)) % GY) * GX + (g % GX + (uint32_t)(ox + (int)GX)) % GX;
                s_near[c] = (uint16_t)(i + 1U);
                if (hot != 0) { s_lit[c] = fmaxf(s_lit[c], 1.0f - (float)(ox * ox + oy * oy) / 50.0f); }
            }
        }
    }
}

/* One gas parcel: feed a body, feel starlight pressure, or start a new protostar. 1 = consumed. */
static int gas_hook(p_t *a, float rho, uint32_t g)
{
    if (s_near[g] != 0U) {
        body_t *b = &s_b[s_near[g] - 1U];
        const float dx = nearest(a->x - b->x, W), dy = nearest(a->y - b->y, H), d2 = dx * dx + dy * dy + 0.5f;
        if ((b->eat > 0U) && (d2 < 30.0f) && ((b->type == HOLE) || (b->m < b->cap))) {
            b->u = (b->u * b->m + a->u * s_mass) / (b->m + s_mass); b->v = (b->v * b->m + a->v * s_mass) / (b->m + s_mass);
            b->m += s_mass; b->eat--; a->dead = 1U; s_eaten++; return 1;
        }
        if (s_lit[g] > 0.0f) { const float k = 0.3f * s_lit[g] / d2; a->u += k * dx; a->v += k * dy; }
    } else if ((rho > 5.0f) && (hypotf(a->x - 512.0f, a->y - 256.0f) < 215.0f) && (a->boom < 0.2f) && (s_tick > 150U) && (frand() < 0.0004f)) {
        body_t *b = new_body(a->x, a->y, a->u, a->v, PROTO);
        if (b != NULL) {
            b->m = s_mass; b->cap = fminf(SUN * 0.4f * powf(frand() + 1.0e-4f, -0.74f), 3000.0f);
            s_near[g] = (uint16_t)((b - s_b) + 1); a->dead = 1U; s_eaten++; return 1;
        }
    } else { /* free gas */ }
    return 0;
}

static void px(float x, float y, uint32_t r, uint32_t g, uint32_t b)   /* additive pixel */
{
    if ((x < 0.0f) || (y < 0.0f) || (x >= (float)PW) || (y >= (float)PH)) { return; }
    uint32_t *o = &s_pix[(uint32_t)y * PW + (uint32_t)x];
    const uint32_t nr = (*o & 255U) + r, ng = ((*o >> 8U) & 255U) + g, nb = ((*o >> 16U) & 255U) + b;
    *o = 0xFF000000U | ((nb > 255U ? 255U : nb) << 16U) | ((ng > 255U ? 255U : ng) << 8U) | (nr > 255U ? 255U : nr);
}
/* Disc with limb darkening plus halo; (lx,ly) lights one side of a planet. */
static void orb(float X, float Y, float r, float halo, float cr, float cg, float cb, float lx, float ly)
{
    for (float y = -halo; y <= halo; y += 1.0f) {
        for (float x = -halo; x <= halo; x += 1.0f) {
            const float d = sqrtf(x * x + y * y);
            if (d > halo) { continue; }
            float k = (d <= r) ? 1.0f - 0.35f * (d * d) / (r * r) : 0.18f * (1.0f - d / halo) * (1.0f - d / halo);
            if ((lx != 0.0f) || (ly != 0.0f)) { k *= fmaxf(0.08f, (x * lx + y * ly) / (d + 0.5f)); }
            px(X + x, Y + y, (uint32_t)(cr * k), (uint32_t)(cg * k), (uint32_t)(cb * k));
        }
    }
}

static void disk(float X, float Y, float r, float w, uint32_t n, uint32_t i, float hot)
{
    for (uint32_t k = 0U; k < n; k++) {
        const uint32_t h = (k + 7U) * 2654435761U ^ (i * 97U);
        const float f = 1.4f + 2.6f * (float)(h & 1023U) / 1023.0f, th = (float)(h >> 10U) * 0.001f + (float)s_tick * w / (f * sqrtf(f));
        const float c = cosf(th), v = (200.0f - 40.0f * f) * (1.0f - 0.5f * c);      /* approaching side brighter */
        px(X + r * f * c, Y + 0.35f * r * f * sinf(th), (uint32_t)v, (uint32_t)(v * (0.45f + 0.3f * hot)), (uint32_t)(v * (0.2f + 0.7f * hot)));
    }
}
static void bodies_draw(float sc)
{
    for (uint32_t k = 0U; k < NSP; k++) {
        spark_t *p = &s_sp[k];
        if (p->life <= 0.0f) { continue; }
        p->x = wrapf(p->x + p->u, W); p->y = wrapf(p->y + p->v, H); p->u *= 0.97f; p->v *= 0.97f; p->life -= 0.012f;
        const float v = 230.0f * p->life;
        const float X = PW / 2 + nearest(p->x - s_cx, W) * sc, Y = PH / 2 + nearest(p->y - s_cy, H) * sc;
        px(X, Y, (uint32_t)v, (uint32_t)(v * p->life), (uint32_t)(v * p->life * p->life));
        px(X + 1.0f, Y, (uint32_t)v, (uint32_t)(v * p->life), 0U);
    }
    for (uint32_t i = 0U; i < s_nb; i++) {
        const body_t *b = &s_b[i];
        if (b->type == GONE) { continue; }
        const float X = PW / 2 + nearest(b->x - s_cx, W) * sc, Y = PH / 2 + nearest(b->y - s_cy, H) * sc, r = fmaxf(radius(b) * sc, 2.0f);
        if (b->type == HOLE) {
            disk(X, Y, (b->gal != 0U) ? 0.6f * r : r * 1.3f, 0.12f, (b->gal != 0U) ? 150U : 700U, i, 0.3f);
            for (float t = 2.0f * r; (b->gal == 9U) && (t < 14.0f * r); t += 1.0f) {   /* quasar jets */
                const uint32_t v = (uint32_t)(190.0f * (1.0f - t / (14.0f * r)));
                px(X + 0.3f * t, Y - t, v / 2U, v / 2U, v); px(X - 0.3f * t, Y + t, v / 2U, v / 2U, v);
            }
            const float hk = fminf(300.0f / (b->m + 1.0f), 1.0f);         /* Hawking glow, grossly exaggerated */
            for (uint32_t k = 0U; k < 60U; k++) {
                const float th = 6.2831853f * frand(), q = r * (1.2f + 3.0f * frand());
                px(X + q * cosf(th), Y + q * sinf(th), (uint32_t)(90.0f * hk), (uint32_t)(150.0f * hk), (uint32_t)(220.0f * hk));
            }
        } else if (b->type == PROTO) { disk(X, Y, r, 0.08f, 250U, i, 0.0f); }
        else if ((b->type == NSTAR) && (b->kind == 1U)) {                  /* magnetar field loops */
            for (uint32_t k = 0U; k < 600U; k++) {
                const float th = 6.2831853f * (float)(k % 100U) / 100.0f, L = (4.0f + 3.0f * (float)(k / 100U)) * sc, q = L * sinf(th) * sinf(th), a = th + 0.03f * (float)s_tick;
                px(X + q * cosf(a), Y + q * sinf(a), 150U, 60U, 210U);
            }
        } else { /* drawn below */ }
    }
    static const float pc[4][3] = {{190, 140, 110}, {90, 150, 230}, {220, 180, 130}, {140, 210, 230}};
    for (uint32_t i = 0U; i < s_nb; i++) {
        body_t *b = &s_b[i];
        if ((b->type == GONE) || (b->type == HOLE)) { continue; }
        const float X = PW / 2 + nearest(b->x - s_cx, W) * sc, Y = PH / 2 + nearest(b->y - s_cy, H) * sc;
        const float ms = b->m / SUN;
        float tr = radius(b), tc[3] = {255, 120, 70};
        if (b->type == PROTO) { tc[0] = 200; tc[1] = 90; tc[2] = 40; }
        else if ((b->type == WDWARF) || (b->type == NSTAR)) { tc[0] = 210; tc[1] = 230; }
        else if (b->type == STAR) {
            const float h = fminf(fmaxf((log2f(ms + 0.01f) + 2.0f) / 6.0f, 0.0f), 1.0f), jit = (float)((i * 37U) % 21U) - 10.0f;
            tc[0] = 255.0f - 105.0f * h * h; tc[1] = 100.0f + 180.0f * h * (2.0f - h) - 20.0f * h * h + jit; tc[2] = 60.0f + 195.0f * h;
            tc[1] = fminf(tc[1], 0.5f * (tc[0] + tc[2]) + 12.0f);             /* no green stars */
        }
        if (b->type == NSTAR || b->type == WDWARF) { tc[2] = 255; }
        if (b->sn != 0U) {                     /* core shrinks and heats, then fades as the shell leaves */
            const float t = fminf((float)b->sn / (float)SN_CORE, 1.0f);
            tr *= 1.0f - 0.8f * t; tc[0] = 255.0f - 80.0f * t; tc[1] = 120.0f + 100.0f * t; tc[2] = 70.0f + 185.0f * t;
        }
        b->dr += 0.04f * (tr - b->dr); b->cr += 0.04f * (tc[0] - b->cr); b->cg += 0.04f * (tc[1] - b->cg); b->cb += 0.04f * (tc[2] - b->cb);
        const float r = fminf(fmaxf(b->dr * sc, 1.0f), 40.0f);
        if (b->tear != 0U) {
            const body_t *a = &s_b[b->by];
            const float t = (float)b->tear / (float)TEAR, dx = nearest(a->x - b->x, W) * sc, dy = nearest(a->y - b->y, H) * sc;
            const float len = sqrtf(dx * dx + dy * dy) + 1.0f;
            orb(X, Y, fmaxf(r * (1.0f - t), 1.0f), 1.6f * r * (1.0f - 0.6f * t) + 1.0f, b->cr, b->cg, b->cb, 0, 0);
            for (uint32_t k = 0U; (a->type == HOLE) && (k < 500U); k++) {
                uint32_t h = (k + 1U) * 2654435761U ^ (i * 40503U); h ^= h >> 15U; h *= 2246822519U; h ^= h >> 13U;
                const float f = (float)(h & 1023U) / 1023.0f * fminf(1.6f * t, 1.0f), w = ((float)((h >> 10U) & 1023U) - (float)((h >> 20U) & 1023U)) / 1023.0f;
                const float side = 0.10f * len * sinf(3.14159f * f) * t + 0.35f * r * w * (1.0f - 0.8f * f);
                const float qx = X + dx * f - dy / len * side, qy = Y + dy * f + dx / len * side;
                const uint32_t v = (uint32_t)(150.0f * (1.0f - t * t) * (1.0f - 0.5f * f));
                px(qx, qy, v, v * (uint32_t)(200.0f - 130.0f * f) / 255U, v * (uint32_t)(150.0f - 110.0f * f) / 255U);
            }
        } else if (b->type == PLANET) {
            float lx = 0.0f, ly = 0.0f, best = 900.0f;
            for (uint32_t j = 0U; j < s_nb; j++) {
                if ((s_b[j].type != STAR) && (s_b[j].type != GIANT)) { continue; }
                const float dx = nearest(s_b[j].x - b->x, W), dy = nearest(s_b[j].y - b->y, H), d2 = dx * dx + dy * dy;
                if (d2 < best) { best = d2; lx = dx / sqrtf(d2 + 0.01f); ly = dy / sqrtf(d2 + 0.01f); }
            }
            const float *c = pc[b->kind & 3U];
            orb(X, Y, r, r, c[0], c[1], c[2], lx, ly);
        } else if (b->type == NSTAR) {
            const float th = 0.25f * (float)s_tick + (float)i;
            for (float t = 2.0f; t < 14.0f * sc; t += 1.0f) {
                const uint32_t k = (uint32_t)(200.0f * (1.0f - t / (14.0f * sc)));
                px(X + t * cosf(th), Y + t * sinf(th), k / 2U, k, k); px(X - t * cosf(th), Y - t * sinf(th), k / 2U, k, k);
            }
            orb(X, Y, 1.5f, 4.0f, 200, 230, 255, 0, 0);
        } else {
            orb(X, Y, r, r * (2.0f + 0.5f * fminf(ms, 10.0f)), b->cr, b->cg, b->cb, 0, 0);     /* heavier = wider glow */
            for (float t = r; (ms > 4.0f) && (t < 6.0f * r); t += 1.0f) {     /* diffraction spikes */
                const uint32_t k = (uint32_t)(110.0f * (1.0f - t / (6.0f * r)));
                px(X + t, Y, k, k, k); px(X - t, Y, k, k, k); px(X, Y + t, k, k, k); px(X, Y - t, k, k, k);
            }
        }
    }
    for (uint32_t f = 0U; f < 16U; f++) {
        if (s_fa[f] <= 0.0f) { continue; }
        s_fx[f] = wrapf(s_fx[f] + s_fu[f], W); s_fy[f] = wrapf(s_fy[f] + s_fv[f], H);
        const float X = PW / 2 + nearest(s_fx[f] - s_cx, W) * sc, Y = PH / 2 + nearest(s_fy[f] - s_cy, H) * sc;
        const float t = 1.0f - s_fa[f], L = (t < 0.08f) ? t / 0.08f : s_fa[f] * s_fa[f];   /* fast rise, slow fade */
        orb(X, Y, 2.0f * sc * L * s_fs[f] + 1.0f, fminf((6.0f + 30.0f * L) * sc * s_fs[f], 260.0f), 255.0f * L, 240.0f * L, 235.0f * L * s_fa[f], 0, 0);
        s_fa[f] -= (f < 12U) ? 0.04f : 0.006f;
    }
}

static void step(void)
{
    s_tick++;
    fluid();
    if ((s_tick & 1U) != 0U) { gravity(); }
    white_hole();
    for (uint32_t k = 0U; k < 4U; k++) {                 /* objects fall slowly through the matter's gravity */
        if (s_on[(k < 2U) ? k : 2U] == 0U) { continue; }
        const uint32_t g = ((uint32_t)s_oy[k] / 4U % GY) * GX + (uint32_t)s_ox[k] / 4U % GX;
        s_ovx[k] = 0.995f * s_ovx[k] + 0.0006f * s_gx[g]; s_ovy[k] = 0.995f * s_ovy[k] + 0.0006f * s_gy[g];
        s_ox[k] = wrapf(s_ox[k] + s_ovx[k], W); s_oy[k] = wrapf(s_oy[k] + s_ovy[k], H);
        keep_inside(&s_ox[k], &s_oy[k], &s_ovx[k], &s_ovy[k]);
    }
    const float ramp = fminf((float)s_tick / 200.0f, 1.0f);
    bodies_step(ramp);
    memset(s_stat, 0, sizeof s_stat);
    for (uint32_t i = 0U; i < s_n; i++) {
        p_t *a = &s_p[i];
        if (a->dead == 3U) { orbit(a); continue; }
        if ((a->dead != 0U) || (object_act(a) != 0)) { continue; }
        if ((s_ng != 0U) && ((i & 1U) == 0U)) { capture(a); }
        const uint32_t c = cell(wrapf(a->x + 2.0f * frand() - 1.0f, W), wrapf(a->y + 2.0f * frand() - 1.0f, H)), g = ((uint32_t)a->y / 4U % GY) * GX + (uint32_t)a->x / 4U % GX;
        if ((i & 1U) != 0U) {                 /* dark matter: gravity and expansion drag only */
            a->u = 0.9995f * (a->u + 0.0016f * ramp * gather(s_gx, a->x, a->y)); a->v = 0.9995f * (a->v + 0.0016f * ramp * gather(s_gy, a->x, a->y));
            a->x = wrapf(a->x + a->u, W); a->y = wrapf(a->y + a->v, H);
            s_stat[2]++; continue;
        }
        const float rho = s_rho[c], T = s_t[c];
        const float dx = s_tmp[at(c, 1, 0)] - s_tmp[at(c, -1, 0)], dy = s_tmp[at(c, 0, 1)] - s_tmp[at(c, 0, -1)];
        a->u += 0.0016f * ramp * gather(s_gx, a->x, a->y) - dx / (rho + 2.0f); a->v += 0.0016f * ramp * gather(s_gy, a->x, a->y) - dy / (rho + 2.0f);
        if ((rho > 1.0f) && (a->boom < 0.4f)) {           /* contact: match the neighbours' motion */
            const float k = fminf(rho * 0.02f, 0.3f);
            a->u += k * (s_mu[c] / rho - a->u); a->v += k * (s_mv[c] / rho - a->v);
        }
        if (gas_hook(a, rho, g) != 0) { continue; }
        if (a->boom > 0.0f) { a->boom = fmaxf(a->boom - 0.008f, 0.001f); s_stat[1] += (a->boom > 0.1f) ? 1U : 0U; }
        const float sp = hypotf(a->u, a->v);
        if (sp > 1.4f) { a->u *= 1.4f / sp; a->v *= 1.4f / sp; }
        a->x = wrapf(a->x + a->u, W); a->y = wrapf(a->y + a->v, H);
        s_stat[2]++;
    }
    s_stat[4] = s_nh;
}

/* Each parcel is a point of light shared between four pixels. */
static void dot(float X, float Y, float r, float g, float b)
{
    if ((X < 0.0f) || (Y < 0.0f) || (X >= (float)(PW - 1)) || (Y >= (float)(PH - 1))) { return; }
    const uint32_t x = (uint32_t)X, y = (uint32_t)Y;
    const float fx = X - (float)x, fy = Y - (float)y;
    const float w[4] = {(1.0f - fx) * (1.0f - fy), fx * (1.0f - fy), (1.0f - fx) * fy, fx * fy};
    for (uint32_t n = 0U; n < 4U; n++) {
        const uint32_t o = (y + (n >> 1U)) * PW + x + (n & 1U);
        s_acc[0][o] += r * w[n]; s_acc[1][o] += g * w[n]; s_acc[2][o] += b * w[n];
    }
}

/* Starlight scattered by nearby gas: hot cells emit, light spreads over a coarse grid. */
#define LX 128
#define LY 64
static float s_light[LY][LX], s_web[PW * PH];
static void light_field(void)
{
    memset(s_light, 0, sizeof s_light);
    for (uint32_t c = 0U; c < MN; c++) {
        if ((s_t[c] > 0.08f) && (s_rho[c] > 6.0f)) { s_light[c / MX / 4U][(c % MX) / 4U] += s_rho[c] * s_t[c] * 0.02f; }
    }
    for (int pass = 0; pass < 10; pass++) {
        for (int y = 0; y < LY; y++) {
            for (int x = 0; x < LX; x++) {
                s_light[y][x] = 0.4f * s_light[y][x] + 0.15f * (s_light[y][(x + 1) % LX] + s_light[y][(x + LX - 1) % LX]
                    + s_light[(y + 1) % LY][x] + s_light[(y + LY - 1) % LY][x]);
            }
        }
    }
}

/* Point-mass lens: a pixel at radius r shows the sky at r - E*E/r. Shadow and photon ring inside. */
static uint32_t s_bg[PW * PH];
static void lens(float X, float Y, float E)
{
    const float R = fminf(4.0f * E, 220.0f), rs = 0.45f * E;
    if (E < 2.0f) { return; }
    for (int32_t y = (int32_t)fmaxf(Y - R - 2.0f, 0.0f); y <= (int32_t)fminf(Y + R + 2.0f, PH - 1); y++) { memcpy(&s_bg[y * PW], &s_pix[y * PW], PW * 4U); }
    for (int32_t y = (int32_t)fmaxf(Y - R, 0.0f); y <= (int32_t)fminf(Y + R, PH - 1); y++) {
        for (int32_t x = (int32_t)fmaxf(X - R, 0.0f); x <= (int32_t)fminf(X + R, PW - 1); x++) {
            const float dx = (float)x - X, dy = (float)y - Y, r = sqrtf(dx * dx + dy * dy) + 0.001f;
            if (r >= R) { continue; }
            if (r < rs) { s_pix[y * PW + x] = 0xFF000000U; continue; }
            const float fade = 1.0f - r / R, m = 1.0f - fade * (E * E) / (r * r);
            const int32_t sx = (int32_t)fminf(fmaxf(X + dx * m, 0.0f), PW - 1), sy = (int32_t)fminf(fmaxf(Y + dy * m, 0.0f), PH - 1);
            uint32_t c = s_bg[sy * PW + sx];
            const float ring = fmaxf(0.0f, 1.0f - fabsf(r - rs * 1.12f) / (0.14f * rs + 1.0f));
            if (ring > 0.0f) {                                  /* approaching side looks brighter */
                const float beam = ring * (0.65f - 0.35f * dx / r);
                const uint32_t cr = (uint32_t)fminf((float)(c & 255U) + 255.0f * beam, 255.0f);
                const uint32_t cg = (uint32_t)fminf((float)((c >> 8U) & 255U) + 190.0f * beam, 255.0f);
                const uint32_t cb = (uint32_t)fminf((float)((c >> 16U) & 255U) + 120.0f * beam, 255.0f);
                c = 0xFF000000U | (cb << 16U) | (cg << 8U) | cr;
            }
            s_pix[y * PW + x] = c;
        }
    }
}

static float s_fold = 1.0f;
static uint32_t s_seed_now = 1U;
static float grow_now(void) { return s_fold * sqrtf(fminf(0.0004f + (float)s_tick / 350.0f, 1.0f)); }
EMSCRIPTEN_KEEPALIVE void crunch(void) { if (s_fold >= 1.0f) { s_fold = 0.999f; } }

/* Wrap the finished flat picture onto a globe, with limb darkening and a thin glowing rim. */
static void globe(float R)
{
    static float mp[1025], sh[1025];
    for (uint32_t i = 0U; i <= 1024U; i++) {
        const float q = sqrtf((float)i / 1024.0f);
        mp[i] = 1.0f;
        sh[i] = (q < 0.9f) ? 1.0f : 1.0f - 4.0f * (q - 0.9f);
    }
    memcpy(s_bg, s_pix, sizeof s_pix);
    for (int y = 0; y < PH; y++) {
        for (int x = 0; x < PW; x++) {
            const float dx = (float)(x - PW / 2), dy = (float)(y - PH / 2), t = (dx * dx + dy * dy) / (R * R + 1.0f);
            uint32_t c = 0xFF000000U;
            if (t < 1.0f) {
                const uint32_t i = (uint32_t)(t * 1024.0f);
                const int sx = PW / 2 + (int)(dx * mp[i]), sy = PH / 2 + (int)(dy * mp[i]);
                if ((sx >= 0) && (sx < PW) && (sy >= 0) && (sy < PH)) { c = s_bg[sy * PW + sx]; }
                c = 0xFF000000U | ((uint32_t)((float)((c >> 16U) & 255U) * sh[i]) << 16U)
                    | ((uint32_t)((float)((c >> 8U) & 255U) * sh[i]) << 8U) | (uint32_t)((float)(c & 255U) * sh[i]);
            } else if (t < 1.2f) {
                const float k = (1.2f - t) * 5.0f;
                c = 0xFF000000U | ((uint32_t)(70.0f * k * k) << 16U) | ((uint32_t)(20.0f * k * k) << 8U) | (uint32_t)(45.0f * k * k);
            }
            s_pix[y * PW + x] = c;
        }
    }
}

static void draw(void)
{
    memset(s_acc, 0, sizeof s_acc); memset(s_web, 0, sizeof s_web);
    light_field();
    for (uint32_t n = 0U; n < 1400U; n++) {             /* fixed backdrop stars, so bending is visible */
        const uint32_t q = (n * 2654435761U) ^ (n << 7U), o = (q % (PW * PH));
        const float v = 0.04f + (float)((q >> 24U) & 255U) / 900.0f;
        s_acc[0][o] += v; s_acc[1][o] += v; s_acc[2][o] += v * 1.2f;
    }
    const float grow = grow_now(), sc = s_z * grow * PK;  /* from a point */
    for (uint32_t i = 0U; i < s_n; i++) {
        const p_t *a = &s_p[i];
        if (a->dead == 3U) {                      /* disk stars: warm old centre, blue young outskirts */
            const body_t *h = &s_b[s_g[a->host]];
            const int core = (hypotf(nearest(a->x - h->x, W), nearest(a->y - h->y, H)) < 8.0f) ? 1 : 0;
            const float px0 = PW / 2 + nearest(a->x - s_cx, W) * sc, py0 = PH / 2 + nearest(a->y - s_cy, H) * sc;
            if ((i & 62U) == 0U) { dot(px0, py0, 1.8f, 0.5f, 0.8f); }
            else if (core != 0) { dot(px0, py0, 0.45f, 0.3f, 0.12f); }
            else { dot(px0, py0, 0.25f, 0.4f, 0.85f); }
            continue;
        }
        if (a->dead != 0U) { continue; }
        float X = nearest(a->x - s_cx, W) * sc, Y = nearest(a->y - s_cy, H) * sc;
        const float sw = 0.0f, cs = cosf(sw), sn = sinf(sw), rx = X;
        X = PW / 2 + rx * cs - Y * sn; Y = PH / 2 + rx * sn + Y * cs;
        if ((i & 1U) != 0U) {                      /* counted here, coloured as the web below */
            if ((X >= 0.0f) && (Y >= 0.0f) && (X < (float)PW) && (Y < (float)PH)) { s_web[(uint32_t)Y * PW + (uint32_t)X] += s_mass * 2.0f; }
            continue;
        }
        const uint32_t c = cell(a->x, a->y);
        const float h = fminf(s_t[c] * 5.0f, 1.0f), dense = fminf(s_rho[c] / 20.0f, 1.0f);
        const float patch = 0.5f + 0.25f * (sinf(a->x * 0.031f) + sinf(a->y * 0.043f + a->x * 0.012f));
        float r = 0.06f + 0.36f * dense * patch, g = 0.10f + 0.22f * dense * (1.0f - patch), b = 0.30f - 0.14f * dense * patch;
        const float hue = sinf(a->x * 0.017f + 2.0f * sinf(a->y * 0.023f));
        if (hue > 0.35f) { r += 0.30f * dense; b -= 0.08f * dense; } else if (hue < -0.35f) { g += 0.22f * dense; b += 0.12f * dense; } else { /* violet */ }
        if (a->metal != 0U) { r = 0.30f; g = 0.19f; b = 0.05f; }
        const float ion = s_lit[((uint32_t)a->y / 4U % GY) * GX + (uint32_t)a->x / 4U % GX];
        r += 0.55f * ion; g += 0.08f * ion; b += 0.18f * ion;   /* H-alpha glow */
        r += 0.3f * h; g += 0.16f * h * h; b += 0.2f * h * h * h - 0.08f * h;
        const float q = a->boom * a->boom;                 /* ejecta cool: white-blue, orange, deep red */
        if (a->boom > 0.1f) { r += 1.3f * a->boom; g += 1.1f * q; b += 1.3f * q * q; }
        const float lit = fminf(s_light[(c / MX) / 4U][(c % MX) / 4U], 1.2f) * (1.0f - h);
        r += 0.45f * lit; g += 0.3f * lit; b += 0.22f * lit;
        const float k = (1.0f - 0.65f * dense) * fminf(s_mass * 1.6f, 1.0f) * (1.0f + 3.0f * q);
        dot(X, Y, r * k, g * k, b * k);
        if ((dense > 0.6f) && (h > 0.4f) && ((i & 63U) == 0U)) {       /* soft halo round hot dense cores */
            for (int oy = -4; oy <= 4; oy += 2) { for (int ox = -4; ox <= 4; ox += 2) {
                const float f = 0.012f * fmaxf(0.0f, 1.0f - (float)(ox * ox + oy * oy) / 24.0f);
                dot(X + (float)ox, Y + (float)oy, f * 1.2f, f, f * 0.7f);
            } }
        }
    }
    for (uint32_t i = 0U; i < PW * PH; i++) {
        if (s_web[i] > 0.0f) {
            const float t = fminf(logf(1.0f + s_web[i] / 0.8f) / 2.6f, 1.0f);
            s_acc[0][i] += 0.1f * t + 0.95f * t * t * t + 1.8f * t * t * (1.0f - t); s_acc[1][i] += 0.22f * t + 0.6f * t * t * t;
            s_acc[2][i] += 0.9f * t * (1.0f - t) + 0.3f * t;
        }
        uint32_t c[3];
        for (uint32_t k = 0U; k < 3U; k++) { const float v = s_acc[k][i]; c[k] = (uint32_t)(255.0f * v / (0.45f + v)); }
        s_pix[i] = 0xFF000000U | (c[2] << 16U) | (c[1] << 8U) | c[0];
    }
    for (uint32_t b = 0U; b < s_nh; b++) {          /* black disc; its light comes from infalling matter */
        const float X = PW / 2 + nearest(s_hx[b] - s_cx, W) * sc, Y = PH / 2 + nearest(s_hy[b] - s_cy, H) * sc, r = (1.0f + 0.03f * sqrtf(s_hm[b])) * sc;
        for (int32_t y = (int32_t)(Y - r - 2); y <= (int32_t)(Y + r + 2); y++) {
            for (int32_t x = (int32_t)(X - r - 2); x <= (int32_t)(X + r + 2); x++) {
                const float d = hypotf((float)x - X, (float)y - Y);
                if ((x >= 0) && (x < PW) && (y >= 0) && (y < PH) && (d < r + 1.5f)) { s_pix[y * PW + x] = (d < r) ? 0xFF000000U : 0xFF60B4FFU; }
            }
        }
    }
}

static void bodies_draw(float sc);
static double scale_factor(void);
static void px(float x, float y, uint32_t r, uint32_t g, uint32_t b);
static void cmb_glow(void)          /* opaque plasma until recombination, z = 1090 */
{
    const double x = scale_factor() * 1090.8;
    const float k = (float)(1.0 / (1.0 + x * x * x * x));
    if (k < 0.01f) { return; }
    const float t = (float)fmin((double)s_tick / 115.0, 1.0), R = 60.0f + 900.0f * t;
    for (uint32_t i = 0U; i < PW * PH; i++) {
        const float dx = (float)(i % PW) - PW / 2, dy = (float)(i / PW) - PH / 2, d = sqrtf(dx * dx + dy * dy);
        const float w = k * fmaxf(0.0f, 1.0f - d / R);
        if (w <= 0.0f) { continue; }
        const float hot = fmaxf(0.0f, 1.0f - t * 1.6f);       /* blue-white, then orange, then dark red */
        px((float)(i % PW), (float)(i / PW), (uint32_t)(w * 330.0f), (uint32_t)(w * (90.0f + 220.0f * hot)), (uint32_t)(w * (30.0f + 300.0f * hot)));
    }
}

static void orb(float X, float Y, float r, float halo, float cr, float cg, float cb, float lx, float ly);
static void markers(float sc)
{
    static const uint32_t col[4] = {0xFF2090FFU, 0xFFFFF0E0U, 0xFFFF50C0U, 0xFF80FF50U};
    for (uint32_t k = 0U; k < 4U; k++) {
        if ((k == 0U) || (s_on[(k < 2U) ? k : 2U] == 0U)) { continue; }
        const float X = PW / 2 + nearest(s_ox[k] - s_cx, W) * sc, Y = PH / 2 + nearest(s_oy[k] - s_cy, H) * sc, r = ((k == 1U) ? 12.0f : 14.0f) * sc;
        if (k == 1U) { orb(X, Y, 0.25f * r, 3.0f * r, 190.0f, 215.0f, 255.0f, 0.0f, 0.0f); orb(X, Y, 0.12f * r + 1.0f, r, 255.0f, 255.0f, 255.0f, 0.0f, 0.0f); continue; }
        for (int32_t y = (int32_t)(Y - r - 3); y <= (int32_t)(Y + r + 3); y++) {
            for (int32_t x = (int32_t)(X - r - 3); x <= (int32_t)(X + r + 3); x++) {
                if ((x < 0) || (x >= PW) || (y < 0) || (y >= PH)) { continue; }
                const float d = hypotf((float)x - X, (float)y - Y);
                if (fabsf(d - r) < 2.0f) { s_pix[y * PW + x] = col[k]; }
                else if (d < r) {
                    uint32_t c = (k == 1U) ? 0xFFFFFFFFU : 0xFF000000U;
                    if (k >= 2U) {
                        const float th = atan2f((float)y - Y, (float)x - X) + 2.5f * (1.0f - d / r), q = 6.0f * r * d / (r + 2.0f * d);
                        const float ox = PW / 2 + nearest(s_ox[5U - k] - s_cx, W) * sc + q * cosf(th), oy = PH / 2 + nearest(s_oy[5U - k] - s_cy, H) * sc + q * sinf(th);
                        if ((ox >= 0.0f) && (ox < (float)PW) && (oy >= 0.0f) && (oy < (float)PH)) { c = s_bg[(uint32_t)oy * PW + (uint32_t)ox]; }
                    }
                    s_pix[y * PW + x] = c;
                }
                else { /* outside */ }
            }
        }
    }
}

EMSCRIPTEN_KEEPALIVE void toggle(int k)
{
    if ((k < 0) || (k >= 3)) { return; }
    s_on[k] ^= 1U;
    const int first = (k < 2) ? k : 2, last = (k < 2) ? k : 3;
    for (int m = first; (s_on[k] != 0U) && (m <= last); m++) {          /* always appear where you are looking */
        s_ox[m] = wrapf(s_cx + (((m & 1) != 0) ? 90.0f : -90.0f) / s_z, W); s_oy[m] = wrapf(s_cy + ((m < 2) ? -50.0f : 70.0f) / s_z, H);
        s_ovx[m] = 0.0f; s_ovy[m] = 0.0f;
    }
}
EMSCRIPTEN_KEEPALIVE int pick(float x, float y)
{
    for (int k = 0; k < 4; k++) {
        if ((s_on[(k < 2) ? k : 2] != 0U) && (hypotf(x - s_ox[k], y - s_oy[k]) < 45.0f)) { return k; }
    }
    return -1;
}
EMSCRIPTEN_KEEPALIVE void move(int k, float x, float y) { if ((k >= 0) && (k < 4)) { s_ox[k] = wrapf(x, W); s_oy[k] = wrapf(y, H); } }

EMSCRIPTEN_KEEPALIVE void reset(uint32_t seed)
{
    s_seed_now = seed; s_rng = (seed != 0U) ? seed : 1U; s_tick = 0U; s_nh = 0U; s_ng = 0U; memset(s_t, 0, sizeof s_t); s_bank = 0U; s_eaten = 0U; s_nb = 0U; memset(s_fa, 0, sizeof s_fa); memset(s_near, 0, sizeof s_near); s_n = s_base; s_mass = 120000.0f / (float)s_base;
    const uint32_t cols = (uint32_t)sqrtf((float)s_base) + 1U, rows = (s_base / 2U + cols - 1U) / cols;
    float m[48][4];
    for (uint32_t k = 0U; k < 48U; k++) {
        const float wl = 40.0f * powf(9.0f, frand()), th = 6.2831853f * frand();   /* wavelength */
        m[k][0] = 6.2831853f * floorf(cosf(th) * W / wl + 0.5f) / W; m[k][1] = 6.2831853f * floorf(sinf(th) * H / wl + 0.5f) / H;
        m[k][2] = 6.2831853f * frand(); m[k][3] = 0.011f * wl;
    }
    for (uint32_t i = 0U; i < s_n; i++) {
        p_t *a = &s_p[i];
        const uint32_t q = i / 2U;
        *a = (p_t){ .x = (float)W / (float)cols * ((float)(q % cols) + frand()), .y = (float)H / (float)rows * ((float)(q / cols) + frand()), .fuel = 1.0f };
        float sx = 0.0f, sy = 0.0f;
        for (uint32_t k = 0U; k < 48U; k++) {
            const float kl = hypotf(m[k][0], m[k][1]) + 1.0e-6f, w = m[k][3] * sinf(m[k][0] * a->x + m[k][1] * a->y + m[k][2]);
            sx += w * m[k][0] / kl; sy += w * m[k][1] / kl;
        }
        a->x = wrapf(a->x + sx, W); a->y = wrapf(a->y + sy, H); a->u = 0.006f * sx; a->v = 0.006f * sy;
    }
}

EMSCRIPTEN_KEEPALIVE uint32_t *frame(int steps)
{
    const double t0 = emscripten_get_now();
    for (s_done = 0U; ((int)s_done < steps) && (s_done < 32U) && ((s_done == 0U) || (emscripten_get_now() - t0 < 30.0)); s_done++) { step(); }
    if (s_fold < 1.0f) { s_fold *= 0.95f; if (s_fold < 0.003f) { reset(s_seed_now + 1U); s_fold = 1.0f; } }
    draw();
    {
        const float sc = s_z * PK * grow_now();
        for (uint32_t b = 0U; b < s_nh; b++) {
            lens(PW / 2 + nearest(s_hx[b] - s_cx, W) * sc, PH / 2 + nearest(s_hy[b] - s_cy, H) * sc, fminf((5.0f + 0.08f * sqrtf(s_hm[b])) * sc, 40.0f));
        }
        if (s_on[0] != 0U) { lens(PW / 2 + nearest(s_ox[0] - s_cx, W) * sc, PH / 2 + nearest(s_oy[0] - s_cy, H) * sc, fminf(30.0f * sc, 70.0f)); }
    }
    {
        const float sc = s_z * PK * grow_now();
        uint32_t lensed = 0U;
        bodies_draw(sc);
        for (uint32_t i = 0U; (i < s_nb) && (lensed < 40U); i++) {
            if (s_b[i].type != HOLE) { continue; }
            lens(PW / 2 + nearest(s_b[i].x - s_cx, W) * sc, PH / 2 + nearest(s_b[i].y - s_cy, H) * sc,
                 fminf((3.0f + 0.1f * sqrtf(s_b[i].m)) * sc, 22.0f));
            lensed++;
        }
    }
    cmb_glow();
    memcpy(s_bg, s_pix, sizeof s_pix);
    markers(s_z * PK * grow_now());
    globe(384.0f * s_z * grow_now());
    if (s_fold < 0.25f) { orb(PW / 2, PH / 2, 3.0f, 30.0f, 255.0f, 240.0f, 220.0f, 0.0f, 0.0f); }
    return s_pix;
}
EMSCRIPTEN_KEEPALIVE int done(void) { return (int)s_done; }
/* New matter: half gas, half dark, placed around a point; it obeys the same rules. */
EMSCRIPTEN_KEEPALIVE void add_matter(float x, float y, float u, float v)
{
    for (uint32_t k = 0U; (k < s_base / 1500U) && (s_n < N); k++) {
        const float r = 5.0f * sqrtf(frand()), th = 6.2831853f * frand();
        s_p[s_n++] = (p_t){ .x = wrapf(x + r * cosf(th), W), .y = wrapf(y + r * sinf(th), H), .u = u, .v = v, .fuel = 1.0f };
    }
}
EMSCRIPTEN_KEEPALIVE void set_amount(int n) { if ((n >= 100000) && (n <= 1200000)) { s_base = (uint32_t)n; reset(1U); } }
EMSCRIPTEN_KEEPALIVE int total(void) { return (int)s_n; }

/* Flat LambdaCDM (Planck 2018): a runs 1/3000 -> 1 over the first COSMIC steps. */
#define COSMIC 900U
static double scale_factor(void) { return (s_tick >= COSMIC) ? 1.0 : pow(3000.0, (double)s_tick / COSMIC - 1.0); }
static double age_gyr(double a)        /* integral da / (a H), Simpson in x = sqrt(a) */
{
    const double dx = sqrt(a) / 200.0;
    double sum = 0.0;
    for (int i = 1; i <= 200; i++) {
        const double x = i * dx, q = x * x;
        const double f = 2.0 * x * q / sqrt(9.2e-5 + 0.315 * q + 0.684908 * q * q * q * q);
        sum += f * ((i == 200) ? 1.0 : ((i & 1) ? 4.0 : 2.0));
    }
    return sum * dx / 3.0 / (67.4 / 977.8);
}
/* 0 age Gyr, 1 redshift, 2 CMB temperature K */
EMSCRIPTEN_KEEPALIVE double readout(int k)
{
    const double a = scale_factor();
    return (k == 0) ? age_gyr(a) : ((k == 1) ? 1.0 / a - 1.0 : 2.7255 / a);
}
EMSCRIPTEN_KEEPALIVE void camera(float z, float x, float y) { s_z = z; s_cx = x; s_cy = y; }
EMSCRIPTEN_KEEPALIVE int stat_of(int k) { return ((k >= 0) && (k < 5)) ? (int)s_stat[k] : 0; }
EMSCRIPTEN_KEEPALIVE int swallowed(void) { float m = 0.0f; for (uint32_t b = 0U; b < s_nh; b++) { m += s_hm[b]; } (void)m; return (int)(s_eaten + s_bank); }

EM_JS(void, page, (void), {
    document.head.insertAdjacentHTML("beforeend", '<meta name="viewport" content="width=device-width,initial-scale=1">');
    document.body.innerHTML = '<style>body{margin:0;background:#000;color:#cbd;font:14px system-ui}canvas{display:block;width:100vw;height:100dvh;object-fit:cover;touch-action:none}nav{position:fixed;bottom:0;left:0;right:0;opacity:.7}div{display:flex;gap:6px;padding:4px 8px;overflow-x:auto;justify-content:safe center}nav.off div{display:none}#m{position:fixed;right:8px;top:8px;opacity:.6}select,button{font:12px system-ui;flex:none;min-height:40px;color:#dde;background:#0006;border:1px solid #ffffff26;border-radius:20px;padding:0 14px}p{display:none;margin:0;text-align:center;font-size:12px}</style><canvas width="1600" height="800"></canvas><nav><div><button>Big Bang</button><button>Pause</button><button>Speed 1x</button><button>Reset view</button></div><div><button>Black hole</button><button>White hole</button><button>Wormhole</button></div><div><button id=add>Particle ejector</button><select id=amt><option value=120000>120k parcels</option><option value=300000 selected>300k parcels</option><option value=600000>600k (slow)</option><option value=1200000>1.2M (very slow)</option></select></div><p></p></nav><button id=m aria-label="Show or hide controls">&#9776;</button>';
    document.getElementById("m").onclick = () => document.querySelector("nav").classList.toggle("off");
    const cv = document.querySelector("canvas"), ctx = cv.getContext("2d"), img = ctx.createImageData(1600, 800);
    const [bang, pause, speed, home, ...objs] = document.querySelectorAll("button"), info = document.querySelector("p");
    let z = 1, x = 512, y = 256, run = 1, rate = 1, seed = (Date.now() % 1000000) + 1, n = 0;
    Module._reset(seed);
    const pts = new Map();
    const k = () => { const r = cv.getBoundingClientRect(); return 1 / Math.max(r.width / 1024, r.height / 512); };
    const zoom = f => { z = Math.min(Math.max(z * f, 1), 40); Module._camera(z, x, y); };
    objs.forEach((b, i) => b.onclick = () => { Module._toggle(i); b.style.borderColor = b.style.borderColor ? "" : "#fc4"; });
    const held = new Map(), painting = new Map();
    const add = document.getElementById("add");
    let paint = false;
    add.onclick = () => { paint = !paint; add.style.borderColor = paint ? "#fc4" : ""; };
    document.getElementById("amt").onchange = e => Module._set_amount(Number(e.target.value));
    const world = e => {
        const r = cv.getBoundingClientRect(), f = k();
        const d = [x + ((e.clientX - r.left - r.width / 2) * f) / z, y + ((e.clientY - r.top - r.height / 2) * f) / z];
        return d;
    };
    cv.onpointerdown = e => { cv.setPointerCapture(e.pointerId); if (paint) { const w = world(e); painting.set(e.pointerId, [w, w]); return; } const h = Module._pick(...world(e)); if (h >= 0) { held.set(e.pointerId, h); return; } pts.set(e.pointerId, [e.clientX, e.clientY]); };
    cv.onpointerup = cv.onpointercancel = e => { pts.delete(e.pointerId); held.delete(e.pointerId); painting.delete(e.pointerId); };
    cv.onpointermove = e => {
        if (painting.has(e.pointerId)) { painting.get(e.pointerId)[1] = world(e); return; }
        if (held.has(e.pointerId)) { Module._move(held.get(e.pointerId), ...world(e)); return; }
        const o = pts.get(e.pointerId);
        if (!o) return;
        const other = [...pts].find(p => p[0] !== e.pointerId);
        if (other) zoom(Math.hypot(e.clientX - other[1][0], e.clientY - other[1][1]) / Math.max(Math.hypot(o[0] - other[1][0], o[1] - other[1][1]), 1));
        else { x -= (e.clientX - o[0]) * k() / z; y -= (e.clientY - o[1]) * k() / z; zoom(1); }
        pts.set(e.pointerId, [e.clientX, e.clientY]);
    };
    cv.addEventListener("wheel", e => { e.preventDefault(); zoom(Math.exp(-e.deltaY * 0.002)); }, { passive: false });
    bang.onclick = () => Module._crunch();
    pause.onclick = () => { run ^= 1; pause.textContent = run ? "Pause" : "Resume"; };
    speed.onclick = () => { rate = rate === 32 ? 1 : rate * 2; speed.textContent = "Speed " + rate + "x"; };
    home.onclick = () => { z = 1; x = 512; y = 256; zoom(1); };
    const loop = () => {
        for (const s of painting.values()) Module._add_matter(s[0][0], s[0][1], (s[1][0] - s[0][0]) * 0.02, (s[1][1] - s[0][1]) * 0.02);
        const p = Module._frame(run * rate);
        img.data.set(HEAPU8.subarray(p, p + img.data.length));
        ctx.putImageData(img, 0, 0);
        if (++n % 20 === 0) info.textContent = "fusing " + Module._stat_of(0) + " | exploding " + Module._stat_of(1) + " | black holes " + Module._stat_of(4) + " | matter " + (Module._stat_of(2) + Module._swallowed()) + " of " + Module._total() + " | running " + Module._done() + "x";
        if (n % 20 === 0) {
            const age = Module._readout(0);
            info.textContent += " | age " + (age < 0.1 ? (age * 1e6).toFixed(0) + " thousand years" : age.toFixed(2) + " billion years")
                + " | redshift " + Module._readout(1).toFixed(0) + " | CMB " + Module._readout(2).toFixed(1) + " K";
        }
        requestAnimationFrame(loop);
    };
    loop();
});

int main(void)
{
    reset(1U);
#ifndef HEADLESS
    page();
#endif
    return 0;
}
