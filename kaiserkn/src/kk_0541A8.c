/* ROM 0x0541A8: reset A5+0x13C9/0x13CA to 0xFF and dispatch serial command handler from table 0x0541CE by A5+0x631B. */
#include "kk_auto.h"

static int sKk_0541EA(const f3mem_t *m, f3regs_t *r)
{
    r->a[7] -= 2u;                                                 /* 0x0541EA move.b #$0,-(a7) */
    wr8(m, r->a[7], 0x00u);
    push_long(m, r, 0x000541F4u);                                  /* 0x0541EE jsr $9752a.l */
    if (Kk_09752A(m, r) < 0) {
        return -1;
    }
    r->a[7] += 2u;                                                 /* 0x0541F4 addq.l #$2,a7 */
    r->a[7] += 4u;                                                 /* 0x0541F6 rts */
    return 0;
}

static int sKk_0541F8(const f3mem_t *m, f3regs_t *r)
{
    r->a[7] -= 2u;                                                 /* 0x0541F8 move.b #$1,-(a7) */
    wr8(m, r->a[7], 0x01u);
    push_long(m, r, 0x00054202u);                                  /* 0x0541FC jsr $9752a.l */
    if (Kk_09752A(m, r) < 0) {
        return -1;
    }
    r->a[7] += 2u;                                                 /* 0x054202 addq.l #$2,a7 */
    r->a[7] += 4u;                                                 /* 0x054204 rts */
    return 0;
}

static int sKk_054206(const f3mem_t *m, f3regs_t *r)
{
    r->a[7] -= 2u;                                                 /* 0x054206 move.b #$0,-(a7) */
    wr8(m, r->a[7], 0x00u);
    push_long(m, r, 0x00054210u);                                  /* 0x05420A jsr $9752a.l */
    if (Kk_09752A(m, r) < 0) {
        return -1;
    }
    r->a[7] += 2u;                                                 /* 0x054210 addq.l #$2,a7 */
    r->a[7] -= 2u;                                                 /* 0x054212 move.b #$1,-(a7) */
    wr8(m, r->a[7], 0x01u);
    push_long(m, r, 0x0005421Cu);                                  /* 0x054216 jsr $9752a.l */
    if (Kk_09752A(m, r) < 0) {
        return -1;
    }
    r->a[7] += 2u;                                                 /* 0x05421C addq.l #$2,a7 */
    r->a[7] += 4u;                                                 /* 0x05421E rts */
    return 0;
}

int Kk_0541A8(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t sp = r->a[7] - 12u;                                   /* 0x0541A8 movem.l a0-a2,-(a7) */
    uint32_t idx;
    uint32_t handler;

    r->a[7] = sp;
    wr32(m, sp + 0u, r->a[0]);
    wr32(m, sp + 4u, r->a[1]);
    wr32(m, sp + 8u, r->a[2]);

    wr8(m, a5 + 0x13C9u, 0xFFu);                                   /* 0x0541AC move.b #$ff,$13c9(a5) */
    wr8(m, a5 + 0x13CAu, 0xFFu);                                   /* 0x0541B2 move.b #$ff,$13ca(a5) */
    idx = (uint32_t)rd8(m, a5 + 0x631Bu) << 2;                     /* 0x0541B8..0x0541BE moveq #0,d0 ; move.b $631b(a5),d0 ; lsl.w #2,d0 */
    r->d[0] = idx;
    handler = rd32(m, 0x000541CEu + idx);                          /* 0x0541C0 movea.l $541ce(pc,d0.w),a0 */
    r->a[0] = handler;
    if (idx != 0u) {                                               /* 0x0541C4 beq.b $541c8 (Z from lsl.w #2,d0) */
        push_long(m, r, 0x000541C8u);                              /* 0x0541C6 jsr (a0) */
        if (handler == 0x000541EAu) {
            if (sKk_0541EA(m, r) < 0) return -1;
        } else if (handler == 0x000541F8u) {
            if (sKk_0541F8(m, r) < 0) return -1;
        } else if (handler == 0x00054206u) {
            if (sKk_054206(m, r) < 0) return -1;
        } else {
            return -1; /* not counted: impossible, the results that get here have one of these handlers */
        }
    }

    sp = r->a[7];                                                  /* 0x0541C8 movem.l (a7)+,a0-a2 */
    r->a[0] = rd32(m, sp + 0u);
    r->a[1] = rd32(m, sp + 4u);
    r->a[2] = rd32(m, sp + 8u);
    r->a[7] = sp + 12u;
    r->a[7] += 4u;                                                 /* 0x0541CC rts */
    return 0;
}
