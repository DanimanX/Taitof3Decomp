/* ROM 0x03D13E: transform vertex list at A5+0x40FC by subtracting per-axis
 * offsets from A5+0x616A/0x616E, calling 0x3D630 for each point */
#include "kk_auto.h"

/* 0x03D630: helper called with D0=packed coords, D1=packed coords, D4=0x64 */
static void kk_3D630(const f3mem_t *m, f3regs_t *r)
{
    /* Unknown callee — no-op placeholder */
    (void)m; (void)r;
}

int Kk_03D13E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a1;
    int32_t  d7;
    uint16_t d2, d3;

    /* 0x03D13E  lea.l $40fc(a5), a1 */
    a1 = a5 + 0x40FCu;

    /* 0x03D142  bra.b $3d16c */
    goto check_header;

/* --- loop body --- */
loop_body:
    /* 0x03D144  lea.l $6(a1), a1 */
    a1 += 6;

    /* 0x03D148  move.w (a1)+, d7 */
    d7 = (int16_t)rd16(m, a1);
    a1 += 2;

    /* 0x03D14A  move.w $616a(a5), d2 */
    d2 = rd16(m, a5 + 0x616Au);

    /* 0x03D14E  move.w $616e(a5), d3 */
    d3 = rd16(m, a5 + 0x616Eu);

read_point:
    /* 0x03D152  move.l (a1)+, d0 */
    r->d[0] = rd32(m, a1);
    a1 += 4;

    /* 0x03D154  move.l (a1)+, d1 */
    r->d[1] = rd32(m, a1);
    a1 += 4;

    /* 0x03D156  swap d0 */
    r->d[0] = (r->d[0] << 16) | (r->d[0] >> 16);

    /* 0x03D158  swap d1 */
    r->d[1] = (r->d[1] << 16) | (r->d[1] >> 16);

    /* 0x03D15A  sub.w d2, d0 */
    r->d[0] = (uint16_t)(r->d[0] - d2);

    /* 0x03D15C  sub.w d3, d1 */
    r->d[1] = (uint16_t)(r->d[1] - d3);

    /* 0x03D15E  swap d0 */
    r->d[0] = (r->d[0] << 16) | (r->d[0] >> 16);

    /* 0x03D160  swap d1 */
    r->d[1] = (r->d[1] << 16) | (r->d[1] >> 16);

    /* 0x03D162  moveq #$64, d4 */
    r->d[4] = 0x64;

    /* 0x03D164  jsr $3d630(pc) */
    push_long(m, r, 0x03D168);
    kk_3D630(m, r);

    /* 0x03D168  dbra d7, $3d152 */
    d7--;
    if (d7 >= 0)
        goto read_point;

check_header:
    /* 0x03D16C  tst.w (a1) */
    /* 0x03D16E  bpl.b $3d144 */
    if ((int16_t)rd16(m, a1) >= 0)
        goto loop_body;

    /* 0x03D170  rts */
    r->a[7] += 4;
    r->a[1] = a1;
    return 0;
}
