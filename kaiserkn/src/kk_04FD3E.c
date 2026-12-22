/* ROM 0x04FD3E: clear 48 longs at A5+0x6096 and fill them with pointers expanded from the PC-relative table at 0x04FD06 indexed by A5+0x45AC. */
#include "kk_auto.h"

int Kk_04FD3E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t d1 = r->a[2];                                      /* 0x04FD3E move.l a2,d1 */
    uint32_t a1 = a5 + 0x6096u;                                 /* 0x04FD40 lea.l $6096(a5),a1 */
    uint32_t d0 = 0x2Fu;                                        /* 0x04FD44 moveq #$2f,d0 */
    uint32_t a0, a2;
    uint16_t cnt;

    do {
        wr32(m, a1, 0u);                                        /* 0x04FD46 clr.l (a1)+ */
        a1 += 4u;
        cnt = (uint16_t)((d0 & 0xFFFFu) - 1u);                  /* 0x04FD48 dbra d0,$4fd46 */
        d0 = (d0 & 0xFFFF0000u) | cnt;
    } while (cnt != 0xFFFFu);

    a1 = a5 + 0x6096u;                                          /* 0x04FD4C lea.l $6096(a5),a1 */
    d0 = (d0 & 0xFFFF0000u) | rd16(m, a5 + 0x45ACu);            /* 0x04FD50 move.w $45ac(a5),d0 */
    a0 = 0x0004FD06u + (uint32_t)((int32_t)(int16_t)(d0 & 0xFFFFu) * 2); /* 0x04FD54 lea.l $4fd06(pc,d0.w*2),a0 */
    a0 += (uint32_t)(int32_t)(int16_t)rd16(m, a0);              /* 0x04FD58 adda.w (a0),a0 ; 0x04FD5A bra.b $4fd66 */

    for (;;) {
        uint16_t w = rd16(m, a0);                               /* 0x04FD66 move.w (a0)+,d0 */
        a0 += 2u;
        d0 = (d0 & 0xFFFF0000u) | w;
        if ((int16_t)w < 0) {                                   /* 0x04FD68 bpl.b $4fd5c */
            break;
        }
        a2 = a0 + (uint32_t)(int32_t)(int16_t)rd16(m, a0);      /* 0x04FD5C..0x04FD5E movea.l a0,a2 ; adda.w (a0)+,a2 */
        a0 += 2u;
        cnt = w;
        do {
            wr32(m, a1, a2);                                    /* 0x04FD60 move.l a2,(a1)+ */
            a1 += 4u;
            cnt = (uint16_t)(cnt - 1u);                         /* 0x04FD62 dbra d0,$4fd60 */
        } while (cnt != 0xFFFFu);
        d0 = (d0 & 0xFFFF0000u) | 0xFFFFu;
    }

    r->d[0] = d0;
    r->d[1] = d1;
    r->a[0] = a0;
    r->a[1] = a1;
    r->a[2] = d1;                                               /* 0x04FD6A movea.l d1,a2 */
    r->a[7] += 4u;                                              /* 0x04FD6C rts */
    return 0;
}
