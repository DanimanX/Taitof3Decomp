/* ROM 0x05C078: object helper: when the frame word at (A0) matches $34(a4) and
 * $36(a4) is clear, bump the byte counter $37(a4); on odd counts return, on
 * even counts hand the object over to framescan 0x2941E with A0 = 0x5C0D2.
 * Otherwise install the continuation 0x5C0BC in $4(a4), mark $36(a4) and scan
 * the 0x24 slots at $60(a4) for the first non-zero byte, re-entering the same
 * counter bump (0x5C08C); if none is found the object is killed (clr.w (a4)). */
#include "gl_auto.h"

int Gl_05C078(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a4 = r->a[4];
    uint32_t a0;
    uint16_t w;

    r->a[0] = rd32(m, a4 + 0x3Cu);                 /* 0x05C078 movea.l $3c(a4),a0 */
    w = rd16(m, a4 + 0x34u);                       /* 0x05C07C move.w $34(a4),d0 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint32_t)w;
    if (rd16(m, r->a[0]) != w) goto install;       /* 0x05C080 cmp.w (a0),d0 ; 0x05C082 bne.w $5c0b0 */
    if (rd8(m, a4 + 0x36u) != 0u) goto install;    /* 0x05C086 tst.b $36(a4) ; 0x05C08A bne.b $5c0b0 */

again:
    w = (uint16_t)((uint16_t)rd8(m, a4 + 0x37u) + 1u); /* 0x05C08C addq.b #1,$37(a4) */
    wr8(m, a4 + 0x37u, (uint8_t)w);
    if ((w & 1u) != 0u) {                          /* 0x05C090 btst.b #0,$37(a4) ; 0x05C096 bne.w $5c0ae */
        r->a[7] += 4u;                             /* 0x05C0AE rts */
        return 0;
    }
    r->d[0] = rd32(m, a4 + 0x10u);                 /* 0x05C09A move.l $10(a4),d0 */
    r->d[0] = (uint32_t)((int32_t)r->d[0] >> 8);   /* 0x05C09E asr.l #8,d0 */
    w = (uint16_t)((uint16_t)r->d[0] + 0x0100u);   /* 0x05C0A0 addi.w #$100,d0 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint32_t)w;
    r->a[0] = 0x05C0D2u;                           /* 0x05C0A4 lea.l $5c0d2(pc),a0 */
    return Gl_02941E(m, r);                        /* 0x05C0A8 jmp $2941e.l (tail jump) */

install:
    wr32(m, a4 + 4u, 0x05C0BCu);                   /* 0x05C0B0 move.l #$5c0bc,$4(a4) */
    wr8(m, a4 + 0x36u, 0xFFu);                     /* 0x05C0B8 st.b $36(a4) */
    /* 0x05C0BC: first free 8-byte slot at $60(a4) (0x24 of them) */
    a0 = a4 + 0x60u;
    r->d[1] = (r->d[1] & 0xFFFF0000u) | 0x0023u;   /* 0x05C0C0 moveq #$23,d1 */
    for (;;) {
        if (rd8(m, a0) != 0u) {                    /* 0x05C0C2 tst.b (a0) */
            r->a[0] = a0;                          /* 0x05C0C4 bne.b $5c08c */
            goto again;
        }
        a0 += 8u;                                  /* 0x05C0C6 lea.l $8(a0),a0 */
        r->d[1] = (r->d[1] & 0xFFFF0000u)
                | (uint32_t)(uint16_t)((uint16_t)r->d[1] - 1u); /* 0x05C0CA dbra d1,$5c0c2 */
        if ((uint16_t)r->d[1] != 0xFFFFu) continue;
        break;
    }
    r->a[0] = a0;
    wr16(m, a4, 0u);                               /* 0x05C0CE clr.w (a4) */
    r->a[7] += 4u;                                 /* 0x05C0D0 rts */
    return 0;
}
