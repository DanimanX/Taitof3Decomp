/* ROM 0x001006: TRAP #1 handler; allocate task slot (arg1: 0=lowest free, >=16=highest free, 1..15=specific), build initial context frame on stack from 0x0014F2[slot], return slot in D0 (0 on failure). */
#include "pb_auto.h"

int Pb_001006(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t sp = r->a[7];
    uint32_t save_sp = sp - 16u;
    uint32_t a1 = a5 - 0x29B8u;                     /* 0x00100E lea.l -$29b8(a5),a1 */
    uint32_t d6 = rd32(m, a1);                      /* 0x001012 move.l (a1),d6 */
    uint32_t d0 = rd32(m, save_sp + 0x1Cu);         /* 0x001014 move.l $1c(a7),d0 */
    uint16_t d7w;
    uint32_t bit;
    int found = 0;

    r->sr |= 0x0700u;                               /* 0x001006 ori.w #$700,sr */

    r->a[7] = save_sp;                              /* 0x00100A movem.l d6-d7/a0-a1,-(a7) */
    wr32(m, save_sp + 0u, r->d[6]);
    wr32(m, save_sp + 4u, r->d[7]);
    wr32(m, save_sp + 8u, r->a[0]);
    wr32(m, save_sp + 12u, r->a[1]);

    if (d0 == 0u) {                                 /* 0x001018 bne.b $102a */
        for (;;) {                                  /* 0x00101A..0x001024 */
            if ((d6 & (1u << (d0 & 31u))) == 0u) {
                found = 1;
                break;
            }
            d0 = set_word(d0, (uint16_t)(d0 + 1u));
            if ((uint16_t)d0 >= 0x0010u) {
                d0 = 0u;                            /* 0x001026 moveq #$0,d0 */
                break;
            }
        }
    } else if ((uint16_t)d0 >= 0x0010u) {           /* 0x00102A..0x00102E */
        d0 = 0x000Fu;                               /* 0x001030 moveq #$f,d0 */
        for (;;) {                                  /* 0x001032..0x001036 */
            if ((d6 & (1u << (d0 & 31u))) == 0u) {
                found = 1;
                break;
            }
            {
                uint16_t cnt = (uint16_t)(d0 - 1u);
                d0 = set_word(d0, cnt);
                if (cnt == 0xFFFFu) {
                    d0 = 0u;                        /* 0x00103A moveq #$0,d0 */
                    break;
                }
            }
        }
    } else {
        found = 1;
    }

    if (found) {
        d7w = (uint16_t)d0;                         /* 0x00103E move.w d0,d7 */
        bit = 1u << (d7w & 31u);
        if ((d6 & bit) != 0u) {                     /* 0x001040..0x001042 bset d7,d6 ; beq.b $1048 */
            d0 = 0u;                                /* 0x001044 moveq #$0,d0 */
        } else {
            uint32_t a0;
            uint32_t task_sp;
            uint32_t p[5];
            int i;

            d6 |= bit;
            wr32(m, a1, d6);                        /* 0x001048 move.l d6,(a1) */
            a0 = a5 - 0x292Cu;                      /* 0x00104A lea.l -$292c(a5),a0 */
            d7w = (uint16_t)(d7w + d7w);            /* 0x00104E add.w d7,d7 */
            if (d7w < 0x0020u) {                    /* 0x001050..0x001054 */
                wr16(m, a0 + (uint32_t)(int32_t)(int16_t)d7w, 0xFFFFu); /* 0x001056 */
            }
            d7w = (uint16_t)(d7w + d7w);            /* 0x00105C add.w d7,d7 */
            d6 = ((uint32_t)rd16(m, a5 - 0x29BAu) << 16); /* 0x00105E..0x001064 */
            wr32(m, a1 + 0x0Cu + (uint32_t)(int32_t)(int16_t)d7w, d6); /* 0x001066 */

            task_sp = rd32(m, 0x000014F2u + (uint32_t)(int32_t)(int16_t)d7w); /* 0x00106A..0x00106E */
            task_sp -= 4u; wr32(m, task_sp, rd32(m, save_sp + 0x20u)); /* 0x001072 */
            task_sp -= 4u; wr32(m, task_sp, 0x00000FD8u); /* 0x001076 */
            task_sp -= 2u; wr16(m, task_sp, 0u);          /* 0x00107C */
            task_sp -= 4u; wr32(m, task_sp, rd32(m, save_sp + 0x18u)); /* 0x00107E */
            task_sp -= 2u; wr16(m, task_sp, 0x2000u);     /* 0x001082 */

            /* 0x001086 movem.l a2-a6,-(a1) */
            p[0] = r->a[2]; p[1] = r->a[3]; p[2] = r->a[4]; p[3] = r->a[5]; p[4] = r->a[6];
            for (i = 4; i >= 0; i--) {
                task_sp -= 4u;
                wr32(m, task_sp, p[i]);
            }
            task_sp -= 4u; wr32(m, task_sp, rd32(m, save_sp + 0x0Cu)); /* 0x00108A saved A1 */
            task_sp -= 4u; wr32(m, task_sp, rd32(m, save_sp + 0x08u)); /* 0x00108E saved A0 */
            task_sp -= 4u; wr32(m, task_sp, rd32(m, save_sp + 0x04u)); /* 0x001092 saved D7 */
            task_sp -= 4u; wr32(m, task_sp, rd32(m, save_sp + 0x00u)); /* 0x001096 saved D6 */
            /* 0x001098 movem.l d0-d5,-(a1) */
            task_sp -= 4u; wr32(m, task_sp, r->d[5]);
            task_sp -= 4u; wr32(m, task_sp, r->d[4]);
            task_sp -= 4u; wr32(m, task_sp, r->d[3]);
            task_sp -= 4u; wr32(m, task_sp, r->d[2]);
            task_sp -= 4u; wr32(m, task_sp, r->d[1]);
            task_sp -= 4u; wr32(m, task_sp, d0);

            a0 = a5 - 0x29FCu;                      /* 0x00109C lea.l -$29fc(a5),a0 */
            wr32(m, a0 + (uint32_t)(int32_t)(int16_t)d7w, task_sp); /* 0x0010A0 */
        }
    }

    r->d[0] = d0;
    r->d[6] = rd32(m, save_sp + 0u);                /* 0x0010A4 movem.l (a7)+,d6-d7/a0-a1 */
    r->d[7] = rd32(m, save_sp + 4u);
    r->a[0] = rd32(m, save_sp + 8u);
    r->a[1] = rd32(m, save_sp + 12u);
    r->sr = rd16(m, sp);                            /* 0x0010A8 rte */
    r->pc = rd32(m, sp + 2u);
    r->a[7] = sp + 8u;
    return 0;
}
