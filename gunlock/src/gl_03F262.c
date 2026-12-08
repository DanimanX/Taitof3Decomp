/* ROM 0x03F262: integrate the object's X/Y velocity for one frame from its
 * heading byte A4+0x38 and speed long A4+0x64:
 *
 *   03F262  d2 = A4+0x64 ; d6 = zero-extended byte A4+0x38
 *   03F26E  d0 = sign-extended word of table 0x9F76[(d6 & 0xFF)]   (cos)
 *   03F274  d0 = ((cos << 6) swapped) * low word of d2 ; >> 5 signed
 *   03F27C  A4+0x18 += (d0 - A4+0x18) >> 5
 *   03F286  same with table 0x9EF6 (sin) into A4+0x1C
 *   03F2A0  A4+0x08 += A4+0x18 ; A4+0x0C += A4+0x1C ; rts
 *
 * 0x009E5E / 0x009E4E are the ROM's 16-bit table lookups (not translated):
 * andi.w #$ff,d0 ; move.w (a0,d0.w*2),d0 ; ext.l d0. */
#include "gl_auto.h"

static uint32_t s_tbl_cos(const f3mem_t *m, uint32_t v)
{
    uint16_t w = rd16(m, 0x009F76u + (uint32_t)(v & 0xFFu) * 2u);
    return (uint32_t)(int32_t)(int16_t)w;
}

static uint32_t s_tbl_sin(const f3mem_t *m, uint32_t v)
{
    uint16_t w = rd16(m, 0x009EF6u + (uint32_t)(v & 0xFFu) * 2u);
    return (uint32_t)(int32_t)(int16_t)w;
}

int Gl_03F262(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a0, d0, d2, d6;

    d2 = rd32(m, a4 + 0x64u);                   /* 0x03F262 move.l $64(a4),d2 */
    d6 = rd8(m, a4 + 0x38u);                    /* 0x03F266/68 moveq #0,d6 ; move.b $38(a4),d6 */

    /* ---- X velocity from cos ---- */
    push_long(m, r, 0x03F274u);                 /* 0x03F26E jsr $9E5E */
    d0 = s_tbl_cos(m, d6);                      /* 0x03F26E..0x03F272 */
    r->a[7] += 4u;                              /* helper's rts */
    a0 = 0x009F76u;                             /* helper's lea.l $9f76(pc),a0 */
    d0 = d0 << 6;                               /* 0x03F274 asl.l #6,d0 */
    d0 = (d0 << 16) | (d0 >> 16);               /* 0x03F276 swap d0 */
    d0 = (uint32_t)((int32_t)(int16_t)(d0 & 0xFFFFu) *
                    (int32_t)(int16_t)(d2 & 0xFFFFu)); /* 0x03F278 muls.w d2,d0 */
    d0 = (uint32_t)((int32_t)d0 >> 5);          /* 0x03F27A asr.l #5,d0 */
    d0 = d0 - rd32(m, a4 + 0x18u);              /* 0x03F27C sub.l $18(a4),d0 */
    d0 = (uint32_t)((int32_t)d0 >> 5);          /* 0x03F280 asr.l #5,d0 */
    wr32(m, a4 + 0x18u, rd32(m, a4 + 0x18u) + d0); /* 0x03F282 add.l d0,$18(a4) */

    /* ---- Y velocity from sin ---- */
    push_long(m, r, 0x03F28Eu);                 /* 0x03F286 move.w d6,d0 ; 0x03F288 jsr $9E4E */
    d0 = s_tbl_sin(m, d6);                      /* 0x03F288..0x03F28C */
    r->a[7] += 4u;
    a0 = 0x009EF6u;                             /* helper's lea.l $9ef6(pc),a0 */
    d0 = d0 << 6;                               /* 0x03F28E asl.l #6,d0 */
    d0 = (d0 << 16) | (d0 >> 16);               /* 0x03F290 swap d0 */
    d0 = (uint32_t)((int32_t)(int16_t)(d0 & 0xFFFFu) *
                    (int32_t)(int16_t)(d2 & 0xFFFFu)); /* 0x03F292 muls.w d2,d0 */
    d0 = (uint32_t)((int32_t)d0 >> 5);          /* 0x03F294 asr.l #5,d0 */
    d0 = d0 - rd32(m, a4 + 0x1Cu);              /* 0x03F296 sub.l $1c(a4),d0 */
    d0 = (uint32_t)((int32_t)d0 >> 5);          /* 0x03F29A asr.l #5,d0 */
    wr32(m, a4 + 0x1Cu, rd32(m, a4 + 0x1Cu) + d0); /* 0x03F29C add.l d0,$1c(a4) */

    /* ---- shared tail at 0x3F2A0 ---- */
    d0 = rd32(m, a4 + 0x18u);                   /* 0x03F2A0 move.l $18(a4),d0 */
    wr32(m, a4 + 0x08u, rd32(m, a4 + 0x08u) + d0); /* 0x03F2A4 add.l d0,$8(a4) */
    d0 = rd32(m, a4 + 0x1Cu);                   /* 0x03F2A8 move.l $1c(a4),d0 */
    wr32(m, a4 + 0x0Cu, rd32(m, a4 + 0x0Cu) + d0); /* 0x03F2AC add.l d0,$c(a4) */

    r->a[0] = a0;
    r->d[0] = d0;
    r->d[1] = r->d[1];                          /* untouched */
    r->d[2] = d2;
    r->d[6] = d6;
    r->a[7] += 4u;                              /* 0x03F2B0 rts */
    return 0;
}
