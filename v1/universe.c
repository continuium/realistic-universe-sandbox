/* One universe, one rule set: periodic self-gravity, gas pressure with solid contact, heating,
 * fusion, collapse, explosion, black holes. emcc universe.c -O3 -sSINGLE_FILE=1 -o index.html */
#include <emscripten.h>
#include <stdint.h>
#include <string.h>
#include <math.h>

#define W 1024
#define H 512
#define N 120000U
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

typedef struct { float x, y, u, v, fuel, boom; uint8_t metal, dead; } p_t;
static p_t s_p[N];
static float s_re[NC], s_im[NC], s_gx[NC], s_gy[NC], s_acc[3][W * H];
static float s_rho[MN], s_mu[MN], s_mv[MN], s_t[MN], s_pr[MN], s_tmp[MN];
static float s_hx[NBH], s_hy[NBH], s_hu[NBH], s_hv[NBH], s_hm[NBH], s_z = 1.0f, s_cx = W / 2, s_cy = H / 2;
/* 0 black hole, 1 white hole, 2 and 3 wormhole mouths */
static float s_ox[4] = {300.0f, 720.0f, 180.0f, 850.0f}, s_oy[4] = {256.0f, 256.0f, 110.0f, 400.0f};
static uint32_t s_on[3], s_bank;
static uint32_t s_nh, s_tick, s_rng = 1U, s_pix[W * H], s_stat[5], s_done;

static uint32_t cell(float x, float y) { return ((uint32_t)(y * 0.5f) % MY) * MX + ((uint32_t)(x * 0.5f) % MX); }
static uint32_t at(uint32_t c, int dx, int dy) { return ((c / MX + (uint32_t)(dy + (int)MY)) % MY) * MX + (c % MX + (uint32_t)(dx + (int)MX)) % MX; }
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

static void gravity(void)
{
    memset(s_re, 0, sizeof s_re); memset(s_im, 0, sizeof s_im);
    for (uint32_t i = 0U; i < N; i++) { if (s_p[i].dead == 0U) { s_re[((uint32_t)s_p[i].y / 4U % GY) * GX + (uint32_t)s_p[i].x / 4U % GX] += 0.1f; } }
    for (uint32_t b = 0U; b < s_nh; b++) { s_re[((uint32_t)s_hy[b] / 4U % GY) * GX + (uint32_t)s_hx[b] / 4U % GX] += s_hm[b] * 0.1f; }
    for (uint32_t y = 0U; y < GY; y++) { fft(&s_re[y * GX], &s_im[y * GX], GX, 1U, -1.0f); }
    for (uint32_t x = 0U; x < GX; x++) { fft(&s_re[x], &s_im[x], GY, GX, -1.0f); }
    for (uint32_t y = 0U; y < GY; y++) {
        for (uint32_t x = 0U; x < GX; x++) {
            const float kx = 6.2831853f * (float)((x < GX / 2U) ? (int)x : (int)x - (int)GX) / (float)GX;
            const float ky = 6.2831853f * (float)((y < GY / 2U) ? (int)y : (int)y - (int)GY) / (float)GY;
            const float k2 = kx * kx + ky * ky, f = (k2 > 0.0f) ? -1.0f / ((k2 + 0.03f) * (float)NC) : 0.0f;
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
    for (uint32_t i = 0U; i < N; i++) {
        if ((s_p[i].dead != 0U) || ((i & 1U) != 0U)) { continue; }
        const uint32_t c = cell(s_p[i].x, s_p[i].y);
        s_rho[c] += 2.0f; s_mu[c] += 2.0f * s_p[i].u; s_mv[c] += 2.0f * s_p[i].v;
    }
    for (uint32_t c = 0U; c < MN; c++) {                  /* heat: squeezed warms, then radiates */
        s_t[c] = s_t[c] * 0.985f + 0.0004f * fminf(fmaxf(s_rho[c] - 3.0f, 0.0f), 20.0f);
        s_pr[c] = s_rho[c] * (0.012f + fminf(s_t[c], 0.8f) * 0.12f) + 0.0007f * s_rho[c] * s_rho[c];
    }
    for (uint32_t c = 0U; c < MN; c++) { s_tmp[c] = 0.4f * s_pr[c] + 0.15f * (s_pr[at(c, -1, 0)] + s_pr[at(c, 1, 0)] + s_pr[at(c, 0, -1)] + s_pr[at(c, 0, 1)]); }
}

static void black_holes(void)
{
    for (uint32_t b = 0U; b < s_nh; b++) {
        const float rh = 0.5f + 0.02f * sqrtf(s_hm[b]);      /* stays far smaller than a star */
        uint32_t ate = 0U;
        for (uint32_t i = 0U; i < N; i++) {
            p_t *a = &s_p[i];
            if (a->dead != 0U) { continue; }
            const float dx = nearest(s_hx[b] - a->x, W), dy = nearest(s_hy[b] - a->y, H), d2 = dx * dx + dy * dy;
            if (d2 > 1600.0f) { continue; }
            if ((d2 < rh * rh + 1.0f) && (ate < 2U)) {      /* a little at a time */
                s_hu[b] = (s_hu[b] * s_hm[b] + a->u) / (s_hm[b] + 1.0f);
                s_hv[b] = (s_hv[b] * s_hm[b] + a->v) / (s_hm[b] + 1.0f);
                s_hm[b] += 1.0f; a->dead = 1U; ate++;
                continue;
            }
            const float d = sqrtf(d2 + 9.0f), g = 0.00012f * s_hm[b] / (d * d);   /* tides stretch bodies */
            a->u += g * dx - 0.3f * g * dy; a->v += g * dy + 0.3f * g * dx;
            if (d2 < 100.0f) { a->u *= 0.99f; a->v *= 0.99f; s_t[cell(a->x, a->y)] += 0.002f; }
        }
        const uint32_t c = ((uint32_t)s_hy[b] / 4U % GY) * GX + (uint32_t)s_hx[b] / 4U % GX;
        s_hu[b] += 0.0012f * s_gx[c]; s_hv[b] += 0.0012f * s_gy[c];
        s_hx[b] = wrapf(s_hx[b] + s_hu[b], W); s_hy[b] = wrapf(s_hy[b] + s_hv[b], H);
    }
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
        if (((dx * dx + dy * dy) < 196.0f) && ((dx * a->u + dy * a->v) < 0.0f)) {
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
    for (uint32_t i = 0U; (i < N) && (out < 40U) && (s_bank > 0U); i++) {
        p_t *a = &s_p[i];
        if (a->dead != 2U) { continue; }
        const float side = (frand() < 0.5f) ? 0.0f : 3.14159f;
        const float th = side + 0.01f * (float)s_tick + 0.25f * (frand() - 0.5f);
        a->x = wrapf(s_ox[1] + 10.0f * cosf(th), W); a->y = wrapf(s_oy[1] + 10.0f * sinf(th), H);
        a->u = 1.2f * cosf(th); a->v = 1.2f * sinf(th); a->dead = 0U; a->boom = 0.6f; s_bank--; out++;
    }
}

static void step(void)
{
    s_tick++;
    fluid();
    if ((s_tick & 1U) != 0U) { gravity(); }
    black_holes();
    white_hole();
    const float ramp = fminf((float)s_tick / 200.0f, 1.0f);
    memset(s_stat, 0, sizeof s_stat);
    for (uint32_t i = 0U; i < N; i++) {
        p_t *a = &s_p[i];
        if ((a->dead != 0U) || (object_act(a) != 0)) { continue; }
        const uint32_t c = cell(a->x, a->y), g = ((uint32_t)a->y / 4U % GY) * GX + (uint32_t)a->x / 4U % GX;
        if ((i & 1U) != 0U) {                 /* dark matter: gravity and expansion drag only */
            a->u = 0.997f * (a->u + 0.0016f * ramp * s_gx[g]); a->v = 0.997f * (a->v + 0.0016f * ramp * s_gy[g]);
            a->x = wrapf(a->x + a->u, W); a->y = wrapf(a->y + a->v, H);
            s_stat[2]++; continue;
        }
        const float rho = s_rho[c], T = s_t[c];
        const float dx = s_tmp[at(c, 1, 0)] - s_tmp[at(c, -1, 0)], dy = s_tmp[at(c, 0, 1)] - s_tmp[at(c, 0, -1)];
        a->u += 0.0016f * ramp * s_gx[g] - dx / (rho + 2.0f); a->v += 0.0016f * ramp * s_gy[g] - dy / (rho + 2.0f);
        if ((rho > 1.0f) && (a->boom < 0.4f)) {           /* contact: match the neighbours' motion */
            const float k = fminf(rho * 0.02f, 0.3f);
            a->u += k * (s_mu[c] / rho - a->u); a->v += k * (s_mv[c] / rho - a->v);
        }
        if ((a->fuel > 0.0f) && (rho > 8.0f) && (T > 0.05f)) {      /* fusion */
            a->fuel -= 0.0016f; a->metal = 1U; s_t[c] += 0.0022f / (1.0f + rho * 0.1f); s_stat[0]++;
        }
        if ((a->fuel <= 0.0f) && (a->boom == 0.0f) && (rho > 5.0f) && (frand() < 0.02f)) {   /* core gives way */
            if ((rho > 25.0f) && (s_nh < NBH)) {
                uint32_t far = 1U;
                for (uint32_t b = 0U; b < s_nh; b++) { if (hypotf(nearest(s_hx[b] - a->x, W), nearest(s_hy[b] - a->y, H)) < 60.0f) { far = 0U; } }
                if (far != 0U) { s_hx[s_nh] = a->x; s_hy[s_nh] = a->y; s_hu[s_nh] = a->u; s_hv[s_nh] = a->v; s_hm[s_nh] = 1.0f; s_nh++; a->dead = 1U; continue; }
            }
            float ox = s_rho[at(c, -2, 0)] - s_rho[at(c, 2, 0)], oy = s_rho[at(c, 0, -2)] - s_rho[at(c, 0, 2)];
            const float th = 6.2831853f * frand();
            ox += 4.0f * cosf(th); oy += 4.0f * sinf(th);
            const float kick = (0.5f + 0.8f * frand()) / (hypotf(ox, oy) + 0.01f);   /* outward, down the slope */
            a->u += kick * ox; a->v += kick * oy; a->boom = 1.0f;
        }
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
    if ((X < 0.0f) || (Y < 0.0f) || (X >= (float)(W - 1)) || (Y >= (float)(H - 1))) { return; }
    const uint32_t x = (uint32_t)X, y = (uint32_t)Y;
    const float fx = X - (float)x, fy = Y - (float)y;
    const float w[4] = {(1.0f - fx) * (1.0f - fy), fx * (1.0f - fy), (1.0f - fx) * fy, fx * fy};
    for (uint32_t n = 0U; n < 4U; n++) {
        const uint32_t o = (y + (n >> 1U)) * W + x + (n & 1U);
        s_acc[0][o] += r * w[n]; s_acc[1][o] += g * w[n]; s_acc[2][o] += b * w[n];
    }
}

/* Starlight scattered by nearby gas: hot cells emit, light spreads over a coarse grid. */
#define LX 128
#define LY 64
static float s_light[LY][LX], s_web[W * H];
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
static uint32_t s_bg[W * H];
static void lens(float X, float Y, float E)
{
    const float R = fminf(4.0f * E, 220.0f), rs = 0.45f * E;
    if (E < 2.0f) { return; }
    memcpy(s_bg, s_pix, sizeof s_pix);
    for (int32_t y = (int32_t)fmaxf(Y - R, 0.0f); y <= (int32_t)fminf(Y + R, H - 1); y++) {
        for (int32_t x = (int32_t)fmaxf(X - R, 0.0f); x <= (int32_t)fminf(X + R, W - 1); x++) {
            const float dx = (float)x - X, dy = (float)y - Y, r = sqrtf(dx * dx + dy * dy) + 0.001f;
            if (r >= R) { continue; }
            if (r < rs) { s_pix[y * W + x] = 0xFF000000U; continue; }
            const float fade = 1.0f - r / R, m = 1.0f - fade * (E * E) / (r * r);
            const int32_t sx = (int32_t)fminf(fmaxf(X + dx * m, 0.0f), W - 1), sy = (int32_t)fminf(fmaxf(Y + dy * m, 0.0f), H - 1);
            uint32_t c = s_bg[sy * W + sx];
            const float ring = fmaxf(0.0f, 1.0f - fabsf(r - rs * 1.12f) / (0.14f * rs + 1.0f));
            if (ring > 0.0f) {                                  /* approaching side looks brighter */
                const float beam = ring * (0.65f - 0.35f * dx / r);
                const uint32_t cr = (uint32_t)fminf((float)(c & 255U) + 255.0f * beam, 255.0f);
                const uint32_t cg = (uint32_t)fminf((float)((c >> 8U) & 255U) + 190.0f * beam, 255.0f);
                const uint32_t cb = (uint32_t)fminf((float)((c >> 16U) & 255U) + 120.0f * beam, 255.0f);
                c = 0xFF000000U | (cb << 16U) | (cg << 8U) | cr;
            }
            s_pix[y * W + x] = c;
        }
    }
}

static void draw(void)
{
    memset(s_acc, 0, sizeof s_acc); memset(s_web, 0, sizeof s_web);
    light_field();
    for (uint32_t n = 0U; n < 1400U; n++) {             /* fixed backdrop stars, so bending is visible */
        const uint32_t q = (n * 2654435761U) ^ (n << 7U), o = (q % (W * H));
        const float v = 0.04f + (float)((q >> 24U) & 255U) / 900.0f;
        s_acc[0][o] += v; s_acc[1][o] += v; s_acc[2][o] += v * 1.2f;
    }
    const float grow = sqrtf(fminf(0.0004f + (float)s_tick / 350.0f, 1.0f)), sc = s_z * grow;  /* from a point */
    for (uint32_t i = 0U; i < N; i++) {
        const p_t *a = &s_p[i];
        if (a->dead != 0U) { continue; }
        const float X = W / 2 + (a->x - s_cx) * sc, Y = H / 2 + (a->y - s_cy) * sc;
        if ((i & 1U) != 0U) {                      /* counted here, coloured as the web below */
            if ((X >= 0.0f) && (Y >= 0.0f) && (X < (float)W) && (Y < (float)H)) { s_web[(uint32_t)Y * W + (uint32_t)X] += 1.0f; }
            continue;
        }
        const uint32_t c = cell(a->x, a->y);
        const float h = fminf(s_t[c] * 5.0f, 1.0f), dense = fminf(s_rho[c] / 20.0f, 1.0f);
        float r = 0.16f, g = 0.09f, b = 0.26f;
        if (a->metal != 0U) { r = 0.07f; g = 0.24f; b = 0.23f; }
        r += 0.3f * h; g += 0.16f * h * h; b += 0.2f * h * h * h - 0.08f * h;
        if (a->boom > 0.1f) { r += 0.7f * a->boom; g += 0.35f * a->boom; b += 0.2f * a->boom; }
        const float lit = fminf(s_light[(c / MX) / 4U][(c % MX) / 4U], 1.2f) * (1.0f - h);
        r += 0.45f * lit; g += 0.3f * lit; b += 0.22f * lit;
        const float k = 1.0f - 0.65f * dense;
        dot(X, Y, r * k, g * k, b * k);
        if ((dense > 0.6f) && (h > 0.4f) && ((i & 63U) == 0U)) {       /* soft halo round hot dense cores */
            for (int oy = -4; oy <= 4; oy += 2) { for (int ox = -4; ox <= 4; ox += 2) {
                const float f = 0.012f * fmaxf(0.0f, 1.0f - (float)(ox * ox + oy * oy) / 24.0f);
                dot(X + (float)ox, Y + (float)oy, f * 1.2f, f, f * 0.7f);
            } }
        }
    }
    for (uint32_t i = 0U; i < W * H; i++) {
        if (s_web[i] > 0.0f) {
            const float t = fminf(logf(1.0f + s_web[i] / 0.8f) / 2.6f, 1.0f);
            s_acc[0][i] += 0.9f * fminf(1.7f * t, 1.0f) * t; s_acc[1][i] += 0.7f * t * t * t;
            s_acc[2][i] += 0.8f * t * (1.0f - t) + 0.45f * t * t * t;
        }
        uint32_t c[3];
        for (uint32_t k = 0U; k < 3U; k++) { const float v = s_acc[k][i]; c[k] = (uint32_t)(255.0f * v / (0.45f + v)); }
        s_pix[i] = 0xFF000000U | (c[2] << 16U) | (c[1] << 8U) | c[0];
    }
    for (uint32_t b = 0U; b < s_nh; b++) {          /* black disc; its light comes from infalling matter */
        const float X = W / 2 + (s_hx[b] - s_cx) * sc, Y = H / 2 + (s_hy[b] - s_cy) * sc, r = (1.0f + 0.03f * sqrtf(s_hm[b])) * sc;
        for (int32_t y = (int32_t)(Y - r - 2); y <= (int32_t)(Y + r + 2); y++) {
            for (int32_t x = (int32_t)(X - r - 2); x <= (int32_t)(X + r + 2); x++) {
                const float d = hypotf((float)x - X, (float)y - Y);
                if ((x >= 0) && (x < W) && (y >= 0) && (y < H) && (d < r + 1.5f)) { s_pix[y * W + x] = (d < r) ? 0xFF000000U : 0xFF60B4FFU; }
            }
        }
    }
}

static void markers(float sc)
{
    static const uint32_t col[4] = {0xFF2090FFU, 0xFFFFF0E0U, 0xFFFF50C0U, 0xFF80FF50U};
    for (uint32_t k = 0U; k < 4U; k++) {
        if ((k == 0U) || (s_on[(k < 2U) ? k : 2U] == 0U)) { continue; }
        const float X = W / 2 + (s_ox[k] - s_cx) * sc, Y = H / 2 + (s_oy[k] - s_cy) * sc, r = 11.0f * sc;
        for (int32_t y = (int32_t)(Y - r - 3); y <= (int32_t)(Y + r + 3); y++) {
            for (int32_t x = (int32_t)(X - r - 3); x <= (int32_t)(X + r + 3); x++) {
                if ((x < 0) || (x >= W) || (y < 0) || (y >= H)) { continue; }
                const float d = hypotf((float)x - X, (float)y - Y);
                if (fabsf(d - r) < 2.0f) { s_pix[y * W + x] = col[k]; }
                else if (d < r) { s_pix[y * W + x] = (k == 1U) ? 0xFFFFFFFFU : 0xFF000000U; }
                else { /* outside */ }
            }
        }
    }
}

EMSCRIPTEN_KEEPALIVE void toggle(int k) { if ((k >= 0) && (k < 3)) { s_on[k] ^= 1U; } }
EMSCRIPTEN_KEEPALIVE int pick(float x, float y)
{
    for (int k = 0; k < 4; k++) {
        if ((s_on[(k < 2) ? k : 2] != 0U) && (hypotf(x - s_ox[k], y - s_oy[k]) < 30.0f)) { return k; }
    }
    return -1;
}
EMSCRIPTEN_KEEPALIVE void move(int k, float x, float y) { if ((k >= 0) && (k < 4)) { s_ox[k] = wrapf(x, W); s_oy[k] = wrapf(y, H); } }

EMSCRIPTEN_KEEPALIVE void reset(uint32_t seed)
{
    s_rng = (seed != 0U) ? seed : 1U; s_tick = 0U; s_nh = 0U; memset(s_t, 0, sizeof s_t); s_bank = 0U;
    float m[48][4];
    for (uint32_t k = 0U; k < 48U; k++) {
        const float wl = 40.0f * powf(9.0f, frand()), th = 6.2831853f * frand();   /* wavelength */
        m[k][0] = 6.2831853f * floorf(cosf(th) * W / wl + 0.5f) / W; m[k][1] = 6.2831853f * floorf(sinf(th) * H / wl + 0.5f) / H;
        m[k][2] = 6.2831853f * frand(); m[k][3] = 0.011f * wl;
    }
    for (uint32_t i = 0U; i < N; i++) {
        p_t *a = &s_p[i];
        const uint32_t q = i / 2U;
        *a = (p_t){ .x = 2.92f * (float)(q % 351U) + 2.0f * frand(), .y = 2.99f * (float)(q / 351U) + 2.0f * frand(), .fuel = 1.0f };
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
    draw();
    {
        const float sc = s_z * sqrtf(fminf(0.0004f + (float)s_tick / 350.0f, 1.0f));
        for (uint32_t b = 0U; b < s_nh; b++) {
            lens(W / 2 + (s_hx[b] - s_cx) * sc, H / 2 + (s_hy[b] - s_cy) * sc, fminf((5.0f + 0.08f * sqrtf(s_hm[b])) * sc, 40.0f));
        }
        if (s_on[0] != 0U) { lens(W / 2 + (s_ox[0] - s_cx) * sc, H / 2 + (s_oy[0] - s_cy) * sc, fminf(34.0f * sc, 70.0f)); }
    }
    markers(s_z * sqrtf(fminf(0.0004f + (float)s_tick / 350.0f, 1.0f)));
    return s_pix;
}
EMSCRIPTEN_KEEPALIVE int done(void) { return (int)s_done; }
EMSCRIPTEN_KEEPALIVE void camera(float z, float x, float y) { s_z = z; s_cx = x; s_cy = y; }
EMSCRIPTEN_KEEPALIVE int stat_of(int k) { return ((k >= 0) && (k < 5)) ? (int)s_stat[k] : 0; }
EMSCRIPTEN_KEEPALIVE int swallowed(void) { float m = 0.0f; for (uint32_t b = 0U; b < s_nh; b++) { m += s_hm[b]; } return (int)m + (int)s_bank; }

EM_JS(void, page, (void), {
    document.head.insertAdjacentHTML("beforeend", '<meta name="viewport" content="width=device-width,initial-scale=1">');
    document.body.innerHTML = '<style>body{margin:0;background:#000;color:#cbd;font:14px system-ui}canvas{display:block;width:100vw;height:calc(100dvh - 148px);object-fit:contain;touch-action:none}div{display:flex;gap:8px;padding:6px;justify-content:center}button{font:inherit;color:#fff;background:#18203a;border:1px solid #456;border-radius:8px;padding:10px 14px}p{margin:0;text-align:center;font-size:12px}</style><canvas width="1024" height="512"></canvas><div><button>Big Bang</button><button>Pause</button><button>Speed 1x</button><button>Reset view</button></div><div><button>Black hole</button><button>White hole</button><button>Wormhole</button></div><p></p>';
    const cv = document.querySelector("canvas"), ctx = cv.getContext("2d"), img = ctx.createImageData(1024, 512);
    const [bang, pause, speed, home, ...objs] = document.querySelectorAll("button"), info = document.querySelector("p");
    let z = 1, x = 512, y = 256, run = 1, rate = 1, seed = 1, n = 0;
    const pts = new Map();
    const k = () => { const r = cv.getBoundingClientRect(); return 1 / Math.min(r.width / 1024, r.height / 512); };
    const zoom = f => { z = Math.min(Math.max(z * f, 1), 40); Module._camera(z, x, y); };
    objs.forEach((b, i) => b.onclick = () => { Module._toggle(i); b.style.borderColor = b.style.borderColor ? "" : "#fc4"; });
    const held = new Map();
    const world = e => {
        const r = cv.getBoundingClientRect(), f = k();
        return [x + ((e.clientX - r.left - r.width / 2) * f) / z, y + ((e.clientY - r.top - r.height / 2) * f) / z];
    };
    cv.onpointerdown = e => { cv.setPointerCapture(e.pointerId); const h = Module._pick(...world(e)); if (h >= 0) { held.set(e.pointerId, h); return; } pts.set(e.pointerId, [e.clientX, e.clientY]); };
    cv.onpointerup = cv.onpointercancel = e => { pts.delete(e.pointerId); held.delete(e.pointerId); };
    cv.onpointermove = e => {
        if (held.has(e.pointerId)) { Module._move(held.get(e.pointerId), ...world(e)); return; }
        const o = pts.get(e.pointerId);
        if (!o) return;
        const other = [...pts].find(p => p[0] !== e.pointerId);
        if (other) zoom(Math.hypot(e.clientX - other[1][0], e.clientY - other[1][1]) / Math.max(Math.hypot(o[0] - other[1][0], o[1] - other[1][1]), 1));
        else { x -= (e.clientX - o[0]) * k() / z; y -= (e.clientY - o[1]) * k() / z; zoom(1); }
        pts.set(e.pointerId, [e.clientX, e.clientY]);
    };
    cv.addEventListener("wheel", e => { e.preventDefault(); zoom(Math.exp(-e.deltaY * 0.002)); }, { passive: false });
    bang.onclick = () => Module._reset(++seed);
    pause.onclick = () => { run ^= 1; pause.textContent = run ? "Pause" : "Resume"; };
    speed.onclick = () => { rate = rate === 32 ? 1 : rate * 2; speed.textContent = "Speed " + rate + "x"; };
    home.onclick = () => { z = 1; x = 512; y = 256; zoom(1); };
    const loop = () => {
        const p = Module._frame(run * rate);
        img.data.set(HEAPU8.subarray(p, p + img.data.length));
        ctx.putImageData(img, 0, 0);
        if (++n % 20 === 0) info.textContent = "fusing " + Module._stat_of(0) + " | exploding " + Module._stat_of(1) + " | black holes " + Module._stat_of(4) + " | matter " + (Module._stat_of(2) + Module._swallowed()) + " of 120000 | running " + Module._done() + "x";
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
