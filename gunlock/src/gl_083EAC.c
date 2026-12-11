/* ROM 0x083EAC: Ease projectile velocity toward its heading and update position. */
#include "gl_auto.h"

/* ROM 0x009E5E: Look up the cosine for the angle byte in D0. */
static void cosine(const f3mem_t *m, f3regs_t *r)
{
    r->a[0] = 0x9F76u;                                  /* 0x009E5E lea */
    r->d[0] = (uint32_t)(int32_t)(int16_t)rd16(
        m, r->a[0] + 2u * (uint8_t)r->d[0]);             /* 0x009E62 andi, 0x009E66 move, 0x009E6A ext */
    r->a[7] += 4u;                                       /* 0x009E6C rts */
}

/* ROM 0x009E4E: Look up the sine for the angle byte in D0. */
static void sine(const f3mem_t *m, f3regs_t *r)
{
    r->a[0] = 0x9EF6u;                                  /* 0x009E4E lea */
    r->d[0] = (uint32_t)(int32_t)(int16_t)rd16(
        m, r->a[0] + 2u * (uint8_t)r->d[0]);             /* 0x009E52 andi, 0x009E56 move, 0x009E5A ext */
    r->a[7] += 4u;                                       /* 0x009E5C rts */
}

int Gl_083EAC(const f3mem_t *m, f3regs_t *r)
{    r->d[2] = rd32(m, r->a[4] + 0x30u);  /* 0x083EAC move.l $30(a4), d2 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | rd8(m, r->a[4] + 0x38u);  /* 0x083EB0 move.b $38(a4), d0 */
    r->d[6] = (r->d[6] & 0xFFFFFF00u) | (uint8_t)r->d[0];  /* 0x083EB4 move.b d0, d6 */
    /* 0x083EB6 jsr $9e5e.l */
    push_long(m, r, 0x83EBCu);
    cosine(m, r);
    r->d[0] = r->d[0] << 6;  /* 0x083EBC asl.l #$6, d0 */
    r->d[0] = (r->d[0] << 16) | (r->d[0] >> 16);  /* 0x083EBE swap d0 */
    r->d[0] = (uint32_t)((int16_t)r->d[2] * (int32_t)(int16_t)r->d[0]);  /* 0x083EC0 muls.w d2, d0 */
    r->d[0] = (int32_t)(r->d[0]) >> 4;  /* 0x083EC2 asr.l #$4, d0 */
    r->d[0] = r->d[0] - rd32(m, r->a[4] + 0x18u);  /* 0x083EC4 sub.l $18(a4), d0 */
    r->d[0] = (int32_t)(r->d[0]) >> 6;  /* 0x083EC8 asr.l #$6, d0 */
    wr32(m, r->a[4] + 0x18u, rd32(m, r->a[4] + 0x18u) + r->d[0]);  /* 0x083ECA add.l d0, $18(a4) */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)r->d[6];  /* 0x083ECE move.b d6, d0 */
    /* 0x083ED0 jsr $9e4e.l */
    push_long(m, r, 0x83ED6u);
    sine(m, r);
    r->d[0] = r->d[0] << 6;  /* 0x083ED6 asl.l #$6, d0 */
    r->d[0] = (r->d[0] << 16) | (r->d[0] >> 16);  /* 0x083ED8 swap d0 */
    r->d[0] = (uint32_t)((int16_t)r->d[2] * (int32_t)(int16_t)r->d[0]);  /* 0x083EDA muls.w d2, d0 */
    r->d[0] = (int32_t)(r->d[0]) >> 4;  /* 0x083EDC asr.l #$4, d0 */
    r->d[0] = r->d[0] - rd32(m, r->a[4] + 0x1Cu);  /* 0x083EDE sub.l $1c(a4), d0 */
    r->d[0] = (int32_t)(r->d[0]) >> 6;  /* 0x083EE2 asr.l #$6, d0 */
    wr32(m, r->a[4] + 0x1Cu, rd32(m, r->a[4] + 0x1Cu) + r->d[0]);  /* 0x083EE4 add.l d0, $1c(a4) */
    r->d[0] = rd32(m, r->a[4] + 0x18u);  /* 0x083EE8 move.l $18(a4), d0 */
    r->d[1] = rd32(m, r->a[4] + 0x1Cu);  /* 0x083EEC move.l $1c(a4), d1 */
    wr32(m, r->a[4] + 0x8u, rd32(m, r->a[4] + 0x8u) + r->d[0]);  /* 0x083EF0 add.l d0, $8(a4) */
    wr32(m, r->a[4] + 0xCu, rd32(m, r->a[4] + 0xCu) + r->d[1]);  /* 0x083EF4 add.l d1, $c(a4) */
    /* 0x083EF8 rts */
    r->a[7] += 4u;
    return 0;
}
