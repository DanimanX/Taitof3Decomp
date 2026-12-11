/* ROM 0x003600: update coin-lockout bits in -$5D87(A5) for P1 (-$5D9C(A5)) and P2 (-$5D98(A5)) credit counts. */
#include "gl_auto.h"

/* ROM 0x003914: set bits 0 and 1 of -$5D87(A5) if *(uint16_t*)A2 < 9, else clear them. */
static int sGl_003914(const f3mem_t *m, f3regs_t *r)
{
    uint32_t addr = r->a[5] - 0x5D87u;

    if (rd16(m, r->a[2]) < 9u) {                /* 0x003914 cmpi.w #$9, (a2) ; 0x003918 bcs.b $3928 */
        /* 0x003928 (no capture reaches it yet, not counted) */
        wr8(m, addr, (uint8_t)(rd8(m, addr) | 0x01u)); /* bset.b #$0, -$5d87(a5) */
        wr8(m, addr, (uint8_t)(rd8(m, addr) | 0x02u)); /* bset.b #$1, -$5d87(a5) */
    } else {
        wr8(m, addr, (uint8_t)(rd8(m, addr) & ~0x01u)); /* 0x00391A bclr.b #$0, -$5d87(a5) */
        wr8(m, addr, (uint8_t)(rd8(m, addr) & ~0x02u)); /* 0x003920 bclr.b #$1, -$5d87(a5) */
    }

    r->a[7] += 4u;                              /* 0x003926 / 0x003934 rts */
    return 0;
}

/* ROM 0x003936: set bits 2 and 3 of -$5D87(A5) if *(uint16_t*)A2 < 9, else clear them. */
static int sGl_003936(const f3mem_t *m, f3regs_t *r)
{
    uint32_t addr = r->a[5] - 0x5D87u;

    if (rd16(m, r->a[2]) < 9u) {                /* 0x003936 cmpi.w #$9, (a2) ; 0x00393A bcs.b $394a */
        wr8(m, addr, (uint8_t)(rd8(m, addr) | 0x04u)); /* 0x00394A bset.b #$2, -$5d87(a5) */
        wr8(m, addr, (uint8_t)(rd8(m, addr) | 0x08u)); /* 0x003950 bset.b #$3, -$5d87(a5) */
    } else {
        /* 0x00393C (no capture reaches it yet, not counted) */
        wr8(m, addr, (uint8_t)(rd8(m, addr) & ~0x04u)); /* bclr.b #$2, -$5d87(a5) */
        wr8(m, addr, (uint8_t)(rd8(m, addr) & ~0x08u)); /* bclr.b #$3, -$5d87(a5) */
    }

    r->a[7] += 4u;                              /* 0x003948 / 0x003956 rts */
    return 0;
}

int Gl_003600(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];

    r->a[2] = a5 - 0x5D9Cu;                     /* 0x003600 lea.l -$5d9c(a5), a2 */
    push_long(m, r, 0x00003608u);               /* 0x003604 jsr $3914(pc) */
    sGl_003914(m, r);

    r->a[2] = a5 - 0x5D98u;                     /* 0x003608 lea.l -$5d98(a5), a2 */
    push_long(m, r, 0x00003610u);               /* 0x00360C jsr $3936(pc) */
    sGl_003936(m, r);

    r->a[7] += 4u;                              /* 0x003610 rts */
    return 0;
}
