/* ROM 0x040C8C: cutscene/screen transition task: wait 90 frames, unpack tilemaps via Kk_003FBE, fade via 0x040DAC, clear VRAM via Kk_001FC4, and kill task 3 via Kk_000B56. */
#include "kk_auto.h"

static int yield_frame(const f3mem_t *m, f3regs_t *r, uint16_t frames, uint32_t ret_pc)
{
    push_word(m, r, frames);
    push_long(m, r, ret_pc);
    r->pc = 0x000A86u;
    return 0;
}

/* 0x040DAC: first iteration of fade loop (yields via jsr $A86 at 0x040DD2). */
static int sub_040DAC_entry(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t d7 = 7u;                                              /* 0x040DAC moveq #$7, d7 */
    uint16_t d6 = rd16(m, a5 + 0x40DCu);                           /* 0x040DAE move.w $40dc(a5), d6 */
    uint16_t d0;

    d6 &= 0xF0F0u;                                                 /* 0x040DB2 andi.w #$f0f0, d6 */
    d0 = (uint16_t)(0x000Fu - (uint16_t)d7);                       /* 0x040DB6..0x040DB8 */
    d0 = (uint16_t)((d0 << 8) & 0x0F00u);                          /* 0x040DBA..0x040DBC */
    d6 |= d0;                                                      /* 0x040DC0 or.w d0, d6 */
    d0 = (uint16_t)((0x0007u + (uint16_t)d7) & 0x000Fu);           /* 0x040DC2..0x040DC6 */
    d6 |= d0;                                                      /* 0x040DCA or.w d0, d6 */
    wr16(m, a5 + 0x40DCu, d6);                                     /* 0x040DCC move.w d6, $40dc(a5) */

    r->d[0] = set_word(r->d[0], d0);
    r->d[6] = set_word(r->d[6], d6);
    r->d[7] = d7;
    return yield_frame(m, r, (uint16_t)r->d[5], 0x00040DD6u);      /* 0x040DD0..0x040DD2 */
}

int Kk_040C8C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];

    switch (r->pc) {
    case 0x040C8Cu: goto L_040C8C;
    case 0x040C94u: goto L_040C94;
    case 0x040CBCu: goto L_040CBC;
    case 0x040CDCu: goto L_040CDC;
    case 0x040CF6u: goto L_040CF6;
    default: return -1;
    }

L_040C8C:
    return yield_frame(m, r, 0x005Au, 0x00040C94u);                /* 0x040C8C..0x040C90 */

L_040C94:
    r->a[7] += 2u;                                                 /* 0x040C94 addq.l #$2, a7 */
    wr8(m, a5 + 0x45BAu, 0u);                                      /* 0x040C96 sf.b $45ba(a5) */
    push_word(m, r, 0xC474u);                                      /* 0x040C9A move.w #$c474, -(a7) */
    push_long(m, r, 0x00612750u);                                  /* 0x040C9E pea.l $612750.l */
    push_long(m, r, 0x0010A472u);                                  /* 0x040CA4 pea.l $10a472.l */
    push_long(m, r, 0x00040CAEu);                                  /* 0x040CAA jsr $3fbe.w */
    if (Kk_003FBE(m, r) < 0)
        return -1;
    r->a[7] += 10u;                                                /* 0x040CAE adda.l #$a, a7 */
    return yield_frame(m, r, 1u, 0x00040CBCu);                     /* 0x040CB4..0x040CB8 */

L_040CBC:
    r->a[7] += 2u;                                                 /* 0x040CBC addq.l #$2, a7 */
    r->d[5] = 2u;                                                  /* 0x040CBE moveq #$2, d5 */
    push_long(m, r, 0x00040CC4u);                                  /* 0x040CC0 jsr $40dac(pc) */
    return sub_040DAC_entry(m, r);

L_040CDC:
    r->a[7] += 2u;                                                 /* 0x040CDC addq.l #$2, a7 */
    r->a[0] = 0x00613000u;                                         /* 0x040CDE lea.l $613000.l, a0 */
    r->d[1] = 0x00001000u;                                         /* 0x040CE4 move.l #$1000, d1 */
    push_long(m, r, 0x00040CEEu);                                  /* 0x040CEA jsr $1fc4.w */
    if (Kk_001FC4(m, r) < 0)
        return -1;
    return yield_frame(m, r, 1u, 0x00040CF6u);                     /* 0x040CEE..0x040CF2 */

L_040CF6:
    r->a[7] += 2u;                                                 /* 0x040CF6 addq.l #$2, a7 */
    push_word(m, r, 0xC474u);                                      /* 0x040CF8 move.w #$c474, -(a7) */
    push_long(m, r, 0x00610750u);                                  /* 0x040CFC pea.l $610750.l */
    push_long(m, r, 0x0010A472u);                                  /* 0x040D02 pea.l $10a472.l */
    push_long(m, r, 0x00040D0Cu);                                  /* 0x040D08 jsr $3fbe.w */
    if (Kk_003FBE(m, r) < 0)
        return -1;
    r->a[7] += 10u;                                                /* 0x040D0C adda.l #$a, a7 */
    push_word(m, r, 3u);                                           /* 0x040D12 move.w #$3, -(a7) */
    push_long(m, r, 0x00040D1Au);                                  /* 0x040D16 jsr $b56.w */
    {
        int rc = Kk_000B56(m, r);
        if (rc < 0) {
            /* 0x000B8E..0x000B94: Kk_000B56 replaced stack arg with 1 and jumped to 0x000A86 */
            r->pc = 0x000A86u;
            return 0;
        }
    }
    r->pc = 0x00040D1Au;
    return 0;
}
